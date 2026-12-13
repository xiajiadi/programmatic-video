import os
os.makedirs("test",exist_ok=True)
import sys,subprocess
from PIL import Image
a=sys.argv[1:]
subprocess.run(['./film','800','still']+a,check=True)
out=Image.new('RGB',(1200,225*((len(a)+2)//3)))
for i,f in enumerate(a):
 im=Image.open('test/'+f+'.png');out.paste(im.resize((400,225)),(i%3*400,i//3*225))
out.save('preview.png')
