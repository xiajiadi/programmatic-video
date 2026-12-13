import subprocess as sp,sys,hashlib,json
from pathlib import Path
src=Path(sys.argv[1])
dst=Path('VeriLecture_第七章_流畅版.mp4')
intervals=[(37.5,52.5),(62.5,72.5),(92.5,110),(130,135),(157.5,170)]
def times(f):
    d=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','packet=pts,dts,stream_index,duration,size,pos:stream=codec_name,time_base,duration,nb_frames','-of','json',f]))
    print(d['streams'])
    assert d['streams'][0]['time_base']=='1/12288'
    v=sorted(p['pts'] for p in d['packets'] if p['stream_index']==0)
    a=[p for p in d['packets'] if p['stream_index']==1]
    h=hashlib.sha256()
    with f.open('rb') as stream:
        for p in a:
            h.update(str(p['pts']).encode())
            stream.seek(int(p['pos']))
            h.update(stream.read(int(p['size'])))
    return v,h.hexdigest()
x1,a1=times(src);x2,a2=times(dst)
assert a1==a2 and len(x1)==4320
print("AAC payload and timing match",a1)
pts=[]
for i in range(4320):
    pts.append(512*i)
    if any(a<=i/24<b for a,b in intervals): pts.append(512*i+256)
assert pts==x2 and len(pts)==5760
def checksums(f):
    return sp.Popen(['ffmpeg','-v','error','-xerror','-i',f,'-map','0:v:0','-fps_mode','passthrough','-f','framehash','-hash','adler32','-'],stdout=sp.PIPE)
def results(p):
    d=[s.strip().split(b',')[-1] for s in p.stdout if not s.startswith(b'#')]
    assert p.wait()==0
    return d
p,q=checksums(src),checksums(dst)
orig,final=results(p),results(q)
assert len(orig)==4320 and len(final)==5760
n=0;bad=[]
for i in range(4320):
    if not any(a<=i/24<b for a,b in intervals):
        n+=1
        if orig[i]!=final[pts.index(512*i)]:bad.append(i)
print('unaltered frames',n,'mismatches',len(bad),bad[:10])
assert not bad
