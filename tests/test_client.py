import socket

msg = bytes([0x01,0x03,0x00,0x00,0x00,0x02,0xC4,0x0B])

s = socket.socket()
s.connect(("127.0.0.1",1502))

s.send(msg)

resp = s.recv(256)

print("Response:",resp)