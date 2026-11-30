#!/usr/bin/env python3
"""Interface local do Pipo com ponte HTTP para o ESP32, ou --simulate."""
import argparse
import json
import importlib.util
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.error import HTTPError, URLError
from urllib.request import ProxyHandler, Request, build_opener

ROOT = Path(__file__).resolve().parents[1]


class Preview(SimpleHTTPRequestHandler):
    board_url = 'http://192.168.4.1'
    simulate = False
    usb = None

    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(ROOT), **kwargs)

    def do_GET(self):
        if self.path in ('/api/status', '/api/sensor'):
            return self.proxy()
        if self.path.split('?')[0] in ('/', '/pipo-entrega-gelada-final.html'):
            page = (ROOT / 'pipo-entrega-gelada-final.html').read_text()
            if not self.simulate:
                transport = 'USB' if self.usb else 'Wi-Fi'
                page = page.replace('<head>', f'<head><meta name="neo-mova-bridge" content="{transport}">', 1)
            return self.respond(200, page.encode(), 'text/html; charset=utf-8')
        elif self.path == '/audio.ogg':
            self.path = '/data/audio.ogg'
        super().do_GET()

    def respond(self, status, body, content_type='application/json'):
        self.send_response(status)
        self.send_header('Content-Type', content_type)
        self.send_header('Content-Length', str(len(body)))
        self.send_header('Cache-Control', 'no-store')
        self.end_headers()
        try:
            self.wfile.write(body)
        except (BrokenPipeError, ConnectionResetError):
            pass

    def do_POST(self):
        if self.path != '/api/led':
            return self.respond(404, b'{"error":"Rota inexistente"}')
        # Somente a interface local pode enviar comandos; nunca uma origem externa.
        origin = self.headers.get('Origin')
        allowed = {f'http://127.0.0.1:{self.server.server_port}', f'http://localhost:{self.server.server_port}'}
        if origin and origin not in allowed:
            return self.respond(403, b'{"error":"Origem nao permitida"}')
        try:
            size = int(self.headers.get('Content-Length', '0'))
            if not 0 < size <= 128:
                return self.respond(413, b'{"error":"Limite 128 bytes"}')
            if self.headers.get_content_type() != 'application/json':
                return self.respond(415, b'{"error":"Use application/json"}')
            body = self.rfile.read(size)
            command = json.loads(body)
            if not isinstance(command, dict) or command.get('modo') not in ('ligar', 'desligar', 'automatico'):
                raise ValueError('Comando invalido')
        except (ValueError, UnicodeError):
            return self.respond(400, b'{"error":"Comando invalido"}')
        return self.proxy(body)

    def proxy(self, body=None):
        if self.simulate:
            return self.respond(503, b'{"error":"Previa simulada; placa desabilitada"}')
        if self.usb:
            try:
                result = self.usb.request(json.loads(body)['modo'] if body else None)
                if self.path == '/api/sensor':
                    result = result['sensor']
                return self.respond(200, json.dumps(result).encode())
            except (OSError, ValueError, KeyError):
                return self.respond(503, b'{"error":"ESP32 USB indisponivel. Confira o cabo."}')
        request = Request(self.board_url + self.path, data=body,
                          headers={'Content-Type': 'application/json'})
        try:
            with build_opener(ProxyHandler({})).open(request, timeout=1.5) as response:
                return self.respond(response.status, response.read())
        except HTTPError as error:
            return self.respond(error.code, error.read())
        except (URLError, TimeoutError, OSError):
            return self.respond(503, b'{"error":"ESP32 indisponivel. Conecte ao Wi-Fi NEO-MOVA."}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--simulate', action='store_true', help='Desabilita a ponte e usa entrada simulada')
    parser.add_argument('--usb', metavar='PORTA', help='Usa o cabo USB e preserva o Wi-Fi do computador')
    args = parser.parse_args()
    if args.simulate and args.usb:
        parser.error('--simulate e --usb são exclusivos')
    Preview.simulate = args.simulate
    if args.usb:
        spec = importlib.util.spec_from_file_location('ponte_usb', ROOT / 'scripts/ponte-usb.py')
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        Preview.usb = module.UsbBridge(args.usb)
    mode = 'simulada' if Preview.simulate else ('com ESP32 real via USB' if args.usb else 'com ESP32 real via Wi-Fi NEO-MOVA')
    print(f'Interface {mode}: http://127.0.0.1:8766/', flush=True)
    ThreadingHTTPServer(('127.0.0.1', 8766), Preview).serve_forever()
