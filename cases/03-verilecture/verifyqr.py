import ctypes as ct
from PIL import Image
import sys
lib=ct.CDLL("libzbar.so.0")
P=ct.c_void_p
I=ct.c_int
U=ct.c_uint
def f(name,output,*inputs):
    fn=getattr(lib,"zbar_"+name)
    fn.restype=output
    fn.argtypes=inputs
    return fn
src=Image.open(sys.argv[1]).convert('L')
scanner=f('image_scanner_create',P)()
im=f('image_create',P)()
f('image_set_size',None,P,U,U)(im,*src.size)
f('image_set_format',None,P,ct.c_ulong)(im,int.from_bytes(b'Y800','little'))
data=src.tobytes()
f('image_set_data',None,P,ct.c_char_p,ct.c_ulong,P)(im,data,len(data),None)
count=f('scan_image',I,P,P)(scanner,im)
assert count==1,count
sym=f('image_first_symbol',P,P)(im)
text=f('symbol_get_data',ct.c_char_p,P)(sym).decode()
print(text)
assert text=='https://github.com/xiajiadi/verilecture-v3'
