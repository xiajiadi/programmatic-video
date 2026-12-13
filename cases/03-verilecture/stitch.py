"""Preserve the original H.264 picture data and AAC packets outside the UI cuts.
The UI and the original are closed GOPs in the same 12288 Hz media timebase.
Rebuild the video sample tables before interleaving the original audio."""
from pathlib import Path
from struct import pack,unpack
from itertools import groupby
import subprocess as sp
import sys,json
orig=Path(sys.argv[1])
dest=Path('VeriLecture_第七章_流畅版.mp4')
if dest.resolve()==orig.resolve(): raise RuntimeError('Choose the original 24 fps master')
ranges=[(37.5,52.5),(62.5,72.5),(92.5,110),(130,135),(157.5,170)]
def packets(path):
    data=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=pts,dts,size,pos,flags:stream=time_base','-of','json',path]))
    assert data['streams'][0]['time_base']=='1/12288'
    return data['packets']
def ints(*args):return pack('>'+len(args)*'I',*args)
def box(tag,body):return ints(len(body)+8)+tag+body
def boxes(data):
    while data:
        n,tag=unpack('>I4s',data[:8])
        assert 8<=n<=len(data)
        yield tag,data[8:n]
        data=data[n:]
def array(xs):return ints(0,len(xs),*xs)
def runs(xs):
    values=[(len(list(g)),k) for k,g in groupby(xs)]
    return ints(0,len(values))+b''.join(ints(*v) for v in values)
def set32(buf,i,x):return buf[:i]+ints(x)+buf[i+4:]
def all_headers(data):
    out=[]
    for tag,d in boxes(data):
        if tag in (b'moov',b'trak',b'mdia',b'minf',b'edts',b'stbl'):d=all_headers(d)
        elif tag in (b'mvhd',b'tkhd'):d=set32(d,16 if tag==b'mvhd' else 20,180000)
        elif tag==b'elst':d=set32(set32(d,8,180000),12,1024)
        elif tag==b'mdhd':d=set32(d,16,180*12288)
        elif tag==b'stts':d=runs(durations)
        elif tag==b'ctts':d=runs(offsets)
        elif tag==b'stss':d=array(keys)
        elif tag==b'stco':d=array([start])
        elif tag==b'stsc':d=ints(0,1,1,len(sizes),1)
        elif tag==b'stsz':d=ints(0,0,len(sizes),*sizes)
        elif tag==b'udta':continue
        yield_box=box(tag,d)
        out.append(yield_box)
    return b''.join(out)
template=dict(boxes(Path('ui37.5.mp4').read_bytes()))
head=template[b'moov']
avc=head[head.index(b'avcC')+4:]
length=int.from_bytes(avc[6:8],'big')
sps=avc[8:8+length]
pps=avc[11+length:11+length+int.from_bytes(avc[9+length:11+length],'big')]
def keep_picture(block):
    result=[]
    while block:
        size=int.from_bytes(block[:4],'big')
        assert size and size<=len(block)-4
        nal=block[4:size+4];block=block[size+4:]
        if nal[0]&31==7:
            assert len(sps)==len(nal) and nal[:3]==sps[:3] and nal[4:22]==sps[4:22]
            nal=sps
        if nal[0]&31==8:assert nal==pps
        result.extend((ints(len(nal)),nal))
    return b''.join(result)
durations=[];offsets=[];sizes=[];keys=[]
master=packets(orig)
assert len(master)==4320
sections=[]
prev=0
for a,b in ranges:
    p=Path('ui'+str(a)+'.mp4')
    ps=packets(p)
    assert len(ps)==round((b-a)*48)
    sections.extend([(orig,master[prev:int(a*24)],0,512),(p,ps,int(a*12288),256)])
    prev=int(b*24)
sections.append((orig,master[prev:],0,512))
output=Path('cut.mp4')
with output.open('wb') as dst:
    dst.write(box(b'ftyp',template[b'ftyp']))
    dst.write(box(b'mdat',b''))
    start=dst.tell()
    current=0
    for path,frames,base,step in sections:
        # The export cut follows two standalone transition pictures.
        assert 'K' in frames[0]['flags'] or base==0
        assert sorted(int(x['pts'])+base for x in frames)==list(range(current,current+len(frames)*step,step))
        with path.open('rb') as f:
            for p in frames:
                f.seek(int(p['pos']))
                data=f.read(int(p['size']))
                if 'K' in p['flags']:
                    keys.append(len(sizes)+1)
                    data=keep_picture(data)
                dst.write(data)
                durations.append(step)
                offsets.append(int(p['pts'])+base-current+1024)
                sizes.append(len(data))
                current+=step
    assert min(offsets)>=0 and current==180*12288
    end=dst.tell()
    dst.seek(start-8);dst.write(ints(end-start+8))
    dst.seek(end);dst.write(box(b'moov',all_headers(head)))
sp.run(['ffmpeg','-v','error','-y','-i',output,'-i',orig,'-map','0:v:0','-map','1:a:0','-c','copy','-bsf:v',"setts=pts=PTS:dts=DTS:duration='if(eq(N,5759),512,DURATION)'",'-movflags','+faststart',dest],check=True)
print('Frames',len(sizes),'duration',sum(durations)/12288)
