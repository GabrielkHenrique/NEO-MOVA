import os,termios,fcntl,struct,time,select,pathlib
fd=os.open('/dev/ttyUSB0',os.O_RDWR|os.O_NOCTTY|os.O_NONBLOCK)
a=termios.tcgetattr(fd); a[0]=0; a[1]=0; a[2]=termios.CS8|termios.CREAD|termios.CLOCAL; a[3]=0; a[4]=a[5]=termios.B115200; a[6][termios.VMIN]=0; a[6][termios.VTIME]=0
termios.tcsetattr(fd,termios.TCSANOW,a)
fcntl.ioctl(fd,termios.TIOCMBIC,struct.pack('I',termios.TIOCM_DTR))
fcntl.ioctl(fd,termios.TIOCMBIS,struct.pack('I',termios.TIOCM_RTS));time.sleep(.15)
fcntl.ioctl(fd,termios.TIOCMBIC,struct.pack('I',termios.TIOCM_RTS))
data=b''; end=time.monotonic()+12
while time.monotonic()<end:
 if select.select([fd],[],[],.2)[0]:
  try: data+=os.read(fd,65536)
  except BlockingIOError: pass
os.close(fd)
pathlib.Path('/home/gabrielhenri/projects/NEO-MOVA/docs/evidencias/2026-11-18/boot-serial.log').write_bytes(data)
print(data.decode(errors='replace'))
