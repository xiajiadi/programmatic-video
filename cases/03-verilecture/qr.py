from ctypes import *
lib=CDLL('libqrencode.so.4')
class QR(Structure):
    _fields_=[('v',c_int),('n',c_int),('bits',POINTER(c_ubyte))]
lib.QRcode_encodeString8bit.restype=POINTER(QR)
qr=lib.QRcode_encodeString8bit(b'https://github.com/xiajiadi/verilecture-v3',0,1).contents
open('qr.h','w').write('const int qrn='+str(qr.n)+';\nconst char* qrdata="' + ''.join(str(v&1) for v in qr.bits[:qr.n**2]) +'";\n')
