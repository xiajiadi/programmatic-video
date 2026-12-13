"""VeriLecture • Chapter Seven. 72 bars at 96 BPM. Stereo procedural instruments and foley."""
import numpy as np
from scipy.signal import butter, sosfilt, oaconvolve
from scipy.io.wavfile import write
from functools import lru_cache
sr=48000
rng=np.random.default_rng(46012)
tau=np.pi*2
mix=np.zeros((180*sr,2),np.float32)
send=np.zeros_like(mix)
def time(d):
    return np.arange(int(sr*d),dtype=np.float32)/sr
def freq(key):
    return 440*2.**((key-69)/12)
def add(start,y,gain,pan=0,wet=.26):
    p=round(sr*start)
    if p>=len(mix):return
    y=y[:len(mix)-p]
    for j,v in enumerate([1-pan,1+pan]):
        a=y*(gain*v**.5)
        mix[p:p+len(y),j]+=a
        if wet:send[p:p+len(y),j]+=wet*a
def env(x,attack,release):
    return np.minimum(1,x/attack)*np.clip((x[-1]-x)/release,0,1)
def noise(x,lo,hi):
    y=sosfilt(butter(2,[lo,hi],btype='bandpass',fs=sr,output='sos'),rng.standard_normal(len(x))).astype(np.float32)
    return y/y.std()
@lru_cache(512)
def tone(n,kind,d):
    x=time(d)
    ph=tau*freq(n)*x
    if kind=='key':
        v=(np.sin(ph)+.38*np.sin(ph*2.002)*np.exp(-2*x)+.13*np.sin(ph*3.006)*np.exp(-3*x)+.055*np.cos(ph*5.018)*np.exp(-9*x)+.22*np.sin(ph*1.003))
        return v*np.exp(-1.51*x)*env(x,.006,.21)
    if kind=='bell':
        v=np.sin(ph)+.46*np.sin(ph*2.001)*np.exp(-2.9*x)+.17*np.sin(3.01*ph)*np.exp(-4*x)+.086*np.sin(ph*4.19)*np.exp(-6*x)
        return v*np.exp(-1.94*x)*env(x,.003,.15)
    if kind=='bass':
        return (np.sin(ph)+.31*np.sin(2*ph)+.095*np.sin(3*ph))*env(x,.016,min(.21,d*.34))*np.exp(-.57*x)
    if kind=='pluck':
        return (np.sin(ph+1.9*np.sin(ph*2)*np.exp(-x*40))+.27*np.sin(ph*2.001))*env(x,.004,.08)*np.exp(-8*x)
    if kind in ('bow','pad'):
        vibr=.071*np.sin((4.8+n*.007)*tau*x)
        v=np.zeros_like(x)
        for detune in [-.0028,.0032,0]:
            theta=(1+detune)*ph+vibr+.14*np.sin(x*2.67+detune*367)
            for k in range(1,8 if kind=='bow' else 4):
                v+=(k**-1.48)*np.sin(theta*k+detune*464)
        return v*.47*env(x,.095 if kind=='bow' else .62,min(d*.49,.87))*(.9-.1*np.cos(tau*2*x))
def note(s,n,amp=.11,k='key',p=0,d=2.4,wet=.37):
    add(s,tone(n,k,d),amp,p,wet)
def bell(s,n,amp=.14,p=0):
    note(s,n,amp,'bell',p,2.6,.49)
    note(s,n-12,amp*.39,'key',p*.6,1.7,.32)
    note(s+.375,n,amp*.155,'bell',-p,1.6,.4)
def beat(s,a=1):
    x=time(.43)
    add(s,(np.sin(tau*(47*x+2.9*(1-np.exp(-x*36))))*np.exp(-10*x)+.12*noise(x,1200,3990)*np.exp(-175*x))*env(x,.001,.05),.38*a,0,.056)
def snare(s,a=1):
    x=time(.28)
    add(s,(noise(x,800,7600)*.52*np.exp(-19*x)+np.sin(tau*x*179)*np.exp(-24*x))*env(x,.001,.05),.17*a,.12,.36)
def tick(s,a=1):
    x=time(.116)
    add(s,noise(x,6170,13500)*np.exp(-48*x)*env(x,.001,.015),.037*a,rng.uniform(-.38,.38),.12)
def click(s,a=1):
    x=time(.14);f=rng.uniform(360,680)
    add(s,(.52*noise(x,1400,7134)*np.exp(-128*x)+np.sin(tau*x*f)*np.exp(-60*x)+.52*np.sin(tau*x*f*2.6)*np.exp(-95*x))*env(x,.0006,.03),.099*a,rng.uniform(-.36,.36),.17)
def wind(s,d,gain,lo=145,hi=1650,p=0):
    x=time(d)
    add(s,noise(x,lo,hi)*np.sin(np.pi*x/d)**2,gain,p,.28)
def whoosh(s,d=1,a=1):
    wind(s-d*.64,d,.045*a,110,1360,-.42)
    wind(s-d*.46,d*.79,.023*a,750,5600,.43)
    x=time(d);add(s-d*.5,np.sin(2*np.pi*(123*x-44*x*x/d))*np.sin(np.pi*x/d)**4,.046*a,0,.32)
def boom(s,a):
    x=time(2.7)
    add(s,(np.sin(tau*(45*x+.75*(1-np.exp(-18*x))))+.43*noise(x,49,174))*np.exp(-2.6*x)*env(x,.005,.3),.24*a,0,.21)
# Felt keys, bass, Rhodes, muted wire and a ping-pong tape delay
dt=.625
def ep(s,n,amp=.1,pan=0,d=1.9,wet=.33):
    x=time(d);p=x*tau*freq(n)
    tone=(np.sin(p+.83*np.exp(-x*4.2)*np.sin(2.005*p))+.30*np.sin(p*1.004+.17*np.sin(x*11))+.06*np.sin(3*p)*np.exp(-x*9))
    add(s,tone*env(x,.008,d*.27)*np.exp(-1.26*x)*(.93+.07*np.cos(25*x)),amp,pan,wet)
def string(s,n,vol,pan,d=.8):
    x=time(d);p=x*freq(n)*tau
    y=np.sin(p+.28*np.sin(p*2.002)*np.exp(-5*x))
    y+=.32*np.sin(2.003*p)*np.exp(-4.2*x)+.31*np.sin(3.005*p)*np.exp(-6*x)+.1*np.sin(5.01*p)*np.exp(-12*x)
    add(s,y*env(x,.002,.13)*np.exp(-3.8*x),vol,pan,.35)
def drop(s,n,a=.113,p=.32):
    ep(s,n,a,p);string(s,n+12,a*.56,-p)
    ep(s+dt*.75,n,a*.25,-p,1.2)
    ep(s+dt*1.5,n,a*.12,p,1.1)
def hi(s,a=1):
    x=time(.242)
    add(s,noise(x,5500,12600)*np.exp(-23*x)*env(x,.014,.041),a*.038,-.49,.25)
def rim(s,a=1):
    x=time(.17)
    y=.48*noise(x,1340,6380)*np.exp(-73*x)+np.sin(1257*x*tau)*np.exp(-76*x)+.72*np.sin(435*x*tau)*np.exp(-40*x)
    add(s,y*env(x,.0007,.04),a*.125,.23,.29)
def clack(s,a=1):
    click(s,a*.89);click(s+.051,a*.61)
    x=time(.21);add(s,(noise(x,240,752)*.4+np.sin(173*x*tau))*np.exp(-37*x)*env(x,.001,.04),.133*a,0,.11)
def whir(s,d,a=1):
    x=time(d)
    rate=47+66*np.sin(np.pi*x/d)
    phase=np.cumsum(rate*tau/sr)
    y=noise(x,571,2378)*.32+np.sin(phase*3.04)*.26+np.sin(phase*7)*.16
    add(s,y*(.63+.37*np.cos(phase*.16))*np.sin(np.pi*x/d)**.78,a*.076,0,.1)
    wind(s,d,.019*a,2340,5960,.24)
def msg(s,me=False):
    n=73 if not me else 81
    ep(s,n,.106,.22,.46);ep(s+.093,n+(-4 if me else 4),.109,.09,.73)
    click(s,.48)
def sweep(s,d,a):
    whoosh(s,d,a)
    x=time(d)
    y=np.sin(tau*(276*x-109*x*x/d)+1.3*np.sin(tau*39*x))
    add(s-.54*d,y*np.sin(np.pi*x/d)**6,a*.025,-.25,.38)
chords={
'F':[30,49,56,57,61,64], # F#m9
'D':[38,50,54,57,61,64],
'A':[33,49,52,56,59,64],
'E':[40,47,54,56,61,64],
'B':[35,50,54,57,61,66],
'C':[37,49,52,56,59,64],
'G':[31,47,54,57,59,62],
'X':[32,47,52,56,59,64]}
def bar(s,c,vol=1,drive=1,phase=0):
    root,*h=chords[c]
    for i,n in enumerate(h):
        pan=.55*np.sin(i*4+phase)
        note(s+i*.025,n,.026*vol,'pad',pan,3.32,.57)
        if drive!=0 or i%2:
            ep(s+i*.022,n,.049*vol,pan,2.16)
    note(s,root,.15*vol,'bass',0,2.19 if drive<2 else .81,.093)
    if drive>=1:
        if drive>=2:
            for k,m,d in [(1.45,12,.42),(2,0,.64),(3.53,7,.26)]:
                note(s+dt*k,root+m,.135*vol,'bass',0,d,.097)
        pat=[[0,2,3,1,4,3,2,1],[1,4,3,2,1,4,2,3],[0,1,2,4,3,1,2,1],[0,3,4,2,1,2,4,3]][phase%4]
        for j,index in enumerate(pat):
            at=s+j*dt/2+.017*(j%2)
            if drive>1 or j%3==0:
                string(at,h[index]+(12 if j%3==2 else 0),vol*(.048 if j%2 else .068),-.45+.124*j)
        if phase%2==0:
            for j in [1.5,3.5]:
                for i in [2,3,4]:ep(s+dt*j+i*.01,h[i],vol*.042,-.27,.51)
    if drive>=2:
        for j in ([0,1.53,2.76] if phase%2 else [0,1.77,2.52,3.56]):
            beat(s+dt*j,vol*(.91 if j==0 else .7))
        for j in [1,3]:
            rim(s+dt*j,.85*vol)
            snare(s+dt*j+.01,(.61 if drive>2 else .32)*vol)
        for j in range(8):
            tick(s+dt*.5*j+.016*(j%2),vol*(.79 if j%2 else .37))
            if j%2:hi(s+dt*j/2+.009,vol*.4)
        if phase%4==3:
            for j in [3.25,3.76]:rim(s+j*dt,.34*vol)
    if drive>=3:
        for i in [1,2,3]:
            note(s+i*.032,h[i]+12,.024*vol,'bow',i*.54-1.1,2.64,.47)
        for j in range(16):
            if j%4!=0:tick(s+dt*j/4,.34*vol)
def passage(s,seq,vol,drive):
    for i,c in enumerate(seq):bar(s+i*2.5,c,vol,drive,i)
# Seven-note motif. Repeat, invert, then resolve the final interval.
def theme(s,v=.121,second=False,strings=False):
    beats=[0,1.5,2,3.5,4,6,7,8,9.5,10,11,12,14,15]
    notes=([73,76,78,80,81,76,73,71,73,76,73,69,68,66] if not second else [76,73,71,69,68,71,73,76,80,83,81,80,76,73])
    for j,(q,n) in enumerate(zip(beats,notes)):
        tm=s+dt*q
        a=v*(.84+.14*np.cos(j*1.65))
        drop(tm,n,a,.28*np.cos(j))
        if strings:note(tm,n-12,.071,'bow',-.21,1.06,.42)
# Room and transport
for i in range(6):wind(30*i,30,.0026,240,3470,(-1)**i*.53)
clack(.04,1.15);whir(.02,4.93,.78);boom(.23,.64)
for i in range(8):rim(i*dt,.55 if i%2 else .89)
passage(0,'FF',.71,0)
sweep(2.48,1.09,.85)
sweep(4.97,.88,.67)
passage(5,'FDBE',.64,1)
for s in [5.62,8.12,10.65,12.5,140.48,142.58,145.64]:msg(s,s in [12.5,140.48,142.58])
for j in range(10):click(11.29+j*.11,.48)
passage(15,'DCF',.81,1)
for j,n in enumerate([69,73,76,73,68,66]):drop(15+j*1.25,n,.105)
wind(17.37,1.09,.034,1560,5620);clack(18.5,.72)
for i in range(12):tick(18.75+i*.3125,.87)
# Scrub and rewind, cut to the logo
passage(22.5,'FBE',.97,2)
whir(22.52,7.39,1.35)
for j in [22.5,25,26.25,27.5,29.72]:
    clack(j);sweep(j,.57,.8)
sweep(30,1.65,.92);boom(30,.85)
passage(30,'DAE',.79,0)
for j,n in enumerate([69,73,76,78,76]):drop(31.23+j*.3125,n,.134)
for j,n in enumerate([50,57,61,66]):note(33.37+j*.045,n,.05,'bow',-.43+.21*j,2.66)
sweep(37.35,1.44,.75)
# Glass and copper
passage(37.5,'FDAEFC',.84,2);theme(37.5,.093)
for s in [42.18,44.36,50,108.75,132.5]:clack(s,.85)
ep(44.51,78,.106);ep(50.17,73,.116)
sweep(52.43,1.2,.92);boom(52.5,.63)
passage(52.5,'FDAE',.98,3);theme(52.5,.102,True)
for i in range(12):
    note(54+i*.46875,[66,69,73,76][i%4],.042,'pluck',.72*np.cos(i),.4)
sweep(62.47,1.76,.91)
passage(62.5,'DBAE',.71,1)
for j in range(8):ep(62.5+j*1.25,[73,69,66,64,68,73,71,68][j],.096,-.24)
for j in range(6):click(65+j*.3125,.62)
passage(72.5,'FDBC',.83,2)
sweep(72.5,.83,.68);clack(76.94,1.27);drop(77.13,81,.112)
for i in range(10):string(77.38+i*.46875,[73,69,71,76,80][i%5],.076,np.sin(i)*.66)
# Moving paper and the moment of doubt
passage(82.5,'FDAE',.94,3);theme(82.5,.11)
whir(82.53,4.57,.61)
for j in range(7):
    wind(82.52+j*.625,.47,.026,540,3660,.44-j*.11)
    click(82.72+j*.625,.76)
sweep(89.75,1.45,.64)
passage(92.5,'FDBC',.87,2);theme(92.5,.099,True)
sweep(96.56,.85,.55);wind(98,1.75,.023,1120,5400)
passage(102.5,'FE',.68,0)
for j in range(10):
    rim(102.5+j*.625,.62);tick(102.5+j*.625+.307,.71)
sweep(106.27,1.4,.74)
# The source
whir(110,7.01,1.29);sweep(110,.9,.91)
passage(110,'FBC',.75,1)
for j in range(24):
    at=110+j*.271
    click(at,.48);string(at,83-j,.067,.38*np.cos(j))
clack(116.8,1.41)
wind(117.5,12.5,.008,520,4200)
passage(117.5,'DBAEX',.77,0)
for j,n in enumerate([62,66,69,73,71,69,66,64,61,64]):
    drop(117.5+j*1.25,n,.114)
for j,n in enumerate([69,71,73,76]):
    note(122.5+j*.3125,n,.067,'bow',.31,1.4)
wind(122.35,1.09,.023,870,5300)
sweep(129.91,1.73,.98)
# Resolution and return
passage(130,'DAEB',.88,2);theme(130,.107,False)
sweep(135,1.14,.79);wind(135.24,2.21,.035,490,2810,.38)
wind(137.32,1.59,.025,2090,4520)
passage(140,'DAEB',.72,1)
for j in range(9):click(141.55+j*.11,.47)
for j in range(6):ep(141+j*1.25,[61,64,66,68,71,73][j],.085)
passage(150,'DAEBDAEA',.94,3)
theme(150,.11,True,True);theme(160,.116,False,True)
for j in [151.38,152.52,153.62]:wind(j,.49,.031,1320,5270)
clack(154.27,.83);sweep(157.45,1.67,.91);boom(157.54,.73)
sweep(169.85,1.61,.82)
passage(170,'DEA',.72,0)
for j,n in enumerate([69,73,76,78,76]):drop(170.62+j*.3125,n,.126)
for i,n in enumerate([45,52,57,61,64,71,76,81]):
    ep(175+i*.126,n,.086,-.5+i*.14,3.72,.65)
    note(175+i*.126,n,.034,'pad',.3-.08*i,3.56,.53)
# Decorrelated stereo room response, generated from scratch
for c in range(2):
    x=time(3.9)
    ir=noise(x,145,6340)*np.exp(-x*2.17)*env(x,.038,.12)
    ir[:1900]=0
    ir*=.78/(np.sqrt(ir@ir))
    for sec,amt in zip([.054,.119,.244,.375],[.16,.19,.12,.15]):
        ir[int(sr*sec)+c*374]+=amt
    tail=oaconvolve(send[:,c]*.67+send[:,1-c]*.33,ir)[:len(mix)]
    mix[:,c]+=tail
mix[:sr//3]*=np.linspace(0,1,sr//3)[:,None]
mix[-2*sr:]*=np.linspace(1,0,2*sr)[:,None]
mix=.92*np.tanh(1.57*mix)
print('10s RMS dB',np.round(10*np.log10(np.mean(mix.reshape(18,-1)**2,axis=1)),1))
write('score.wav',sr,(mix*32767).astype(np.int16))
