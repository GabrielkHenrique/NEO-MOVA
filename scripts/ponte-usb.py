"""Transporte serial Linux para a API do NEO MOVA, sem dependências externas."""
import json
import os
import select
import termios
import threading
import time


class UsbBridge:
    def __init__(self, port):
        self.port = port
        self.fd = None
        self.lock = threading.Lock()
        self.sequence = 0

    def close(self):
        if self.fd is not None:
            os.close(self.fd)
            self.fd = None

    def request(self, mode=None):
        with self.lock:
            try:
                if self.fd is None:
                    self.fd = os.open(self.port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
                    attrs = termios.tcgetattr(self.fd)
                    attrs[0] = attrs[1] = attrs[3] = 0
                    attrs[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
                    attrs[4] = attrs[5] = termios.B115200
                    attrs[6][termios.VMIN] = attrs[6][termios.VTIME] = 0
                    termios.tcsetattr(self.fd, termios.TCSANOW, attrs)
                termios.tcflush(self.fd, termios.TCIFLUSH)
                self.sequence += 1
                command = {'id': self.sequence, 'op': 'led' if mode else 'status'}
                if mode:
                    command['modo'] = mode
                payload = json.dumps(command).encode() + b'\n'
                if os.write(self.fd, payload) != len(payload):
                    raise OSError('Escrita USB incompleta')
                pending = b''
                deadline = time.monotonic() + 1.2
                while time.monotonic() < deadline:
                    if not select.select([self.fd], [], [], .1)[0]:
                        continue
                    chunk = os.read(self.fd, 4096)
                    if not chunk:
                        raise OSError('USB desconectado')
                    pending += chunk
                    if len(pending) > 16384:
                        raise OSError('Resposta USB muito longa')
                    while b'\n' in pending:
                        line, pending = pending.split(b'\n', 1)
                        try:
                            result = json.loads(line)
                        except (ValueError, UnicodeError):
                            continue  # Mensagens de boot não são telemetria.
                        if isinstance(result, dict) and result.get('usb_id') == self.sequence and result.get('origem') == 'ESP32':
                            return result
                raise TimeoutError('ESP32 sem resposta USB')
            except (OSError, termios.error) as error:
                self.close()
                raise OSError(str(error)) from error
