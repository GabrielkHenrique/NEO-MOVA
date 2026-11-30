import importlib.util
import json
import os
from pathlib import Path
import pty
import select
import threading
import unittest
from http.server import ThreadingHTTPServer
from urllib.error import HTTPError
from urllib.request import Request, urlopen

ROOT = Path(__file__).resolve().parents[1]
def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, ROOT / 'scripts' / filename)
    value = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(value)
    return value

usb = module('usb', 'ponte-usb.py')
preview = module('preview', 'preview-interface.py')

class BridgeTests(unittest.TestCase):
    def test_missing_usb_returns_unavailable_without_simulation(self):
        bridge = usb.UsbBridge('/dev/neo-mova-test-missing')
        with self.assertRaises(OSError):
            bridge.request()
        self.assertIsNone(bridge.fd)

    def test_serial_correlates_response_and_ignores_boot(self):
        master, slave = pty.openpty()
        bridge = usb.UsbBridge(os.ttyname(slave))
        captured = []
        def device():
            pending = b''
            while b'\n' not in pending:
                if not select.select([master], [], [], 2)[0]:
                    return
                pending += os.read(master, 1024)
            command = json.loads(pending)
            captured.append(command)
            os.write(master, b'boot log\n{"origem":"ESP32","usb_id":-1}\n')
            os.write(master, json.dumps({'origem':'ESP32', 'usb_id':command['id'], 'led':{'modo':command['modo']}}).encode()+b'\n')
        worker = threading.Thread(target=device)
        worker.start()
        try:
            result = bridge.request('ligar')
            self.assertEqual(result['led']['modo'], 'ligar')
            self.assertEqual(captured[0]['op'], 'led')
        finally:
            worker.join(3)
            bridge.close()
            os.close(master)
            os.close(slave)

    def test_local_api_uses_usb_and_rejects_external_commands(self):
        class FakeUsb:
            def __init__(self): self.commands=[]
            def request(self, mode=None):
                self.commands.append(mode)
                return {'origem':'ESP32','sensor':{'valido':True,'distancia_cm':22},'led':{'modo':mode or 'automatico'}}
        device = FakeUsb()
        class Handler(preview.Preview):
            usb = device
            def log_message(self, *args): pass
        server = ThreadingHTTPServer(('127.0.0.1',0), Handler)
        worker=threading.Thread(target=server.serve_forever,daemon=True)
        worker.start()
        base=f'http://127.0.0.1:{server.server_port}'
        try:
            with urlopen(base+'/') as response:
                self.assertIn(b'name="neo-mova-bridge" content="USB"', response.read())
            with urlopen(base+'/api/sensor') as response:
                self.assertEqual(json.load(response)['distancia_cm'],22)
            for origin, expected in [('https://example.org',403),(base,200)]:
                req=Request(base+'/api/led',data=b'{"modo":"ligar"}',headers={'Content-Type':'application/json','Origin':origin})
                try:
                    with urlopen(req) as response: self.assertEqual(response.status,expected)
                except HTTPError as error:
                    self.assertEqual(error.code,expected)
                    error.close()
            self.assertEqual(device.commands,[None,'ligar'])
        finally:
            server.shutdown();server.server_close();worker.join()

if __name__ == '__main__': unittest.main()
