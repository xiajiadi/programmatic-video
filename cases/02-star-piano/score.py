"""Star Piano, original 90-bar score and sound design, 120 bpm."""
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
# D major. Bass and open strings under a six-note music-box theme.
chords={'D':[38,50,57,62,66,69],'G':[31,50,55,59,62,69],'B':[35,47,54,57,62,66],'A':[33,52,57,61,64,69],
 'E':[40,52,55,59,64,66],'F':[30,49,54,57,61,69],'C':[37,49,57,61,64,69]}
def arrange(at,sequence,level=1,pattern=0):
    for i,ch in enumerate(sequence):
        pos=at+i*2
        bass,*harm=chords[ch]
        for j,n in enumerate(harm):
            note(pos+.021*j,n,.036*level,'pad',(-1)**j*.54,2.83,.57)
        note(pos,bass,.135*level,'bass',0,2.1,.11)
        if pattern>=1:
            for j,idx in enumerate([0,2,1,3,2,4,3,2]):
                note(pos+j*.25,harm[idx]+(12 if j%4==3 else 0),level*(.043 if j%2 else .062),'pluck',.42*np.cos(j*1.57),.69,.46)
        if pattern>=2:
            beat(pos,.81*level);beat(pos+1,.74*level)
            if i%2:beat(pos+1.75,.41*level)
            for j in [.5,1.5]:snare(pos+j,.66*level)
            for j in range(8):tick(pos+.25*j,(.43+.46*(j%2))*level)
        if pattern>=3:
            for j in [0,.75,1.5]:
                note(pos+j,bass+12,.11*level,'bass',.1,.39,.15)
            for j in [0,1,2]:
                note(pos+.05*j,harm[j+1]+12,.028*level,'bow',.54-j*.54,2.28,.56)
def theme(at,amp=.11,style='key'):
    tune=[(0,74,.68),(.75,76,.29),(1,78,.79),(2,81,1.3),(3.5,78,.5),(4,76,.69),(4.75,74,.39),(5,71,.84),(6,69,1.74)]
    for i,(s,n,d) in enumerate(tune):
        note(at+s,n,amp*(.92+.12*np.cos(i)),style,.17*np.sin(i),d+.45,.48)
# Night train, balcony, question
wind(0,7.9,.027,40,455)
wind(0,12,.008,985,5060,.48)
for j in range(18):
    click(1.1+j*.318,.25)
arrange(0,'DGBA',.6)
theme(.5,.092)
whoosh(1.49,1.7,.48);whoosh(7.63,1.02,.89)
arrange(8,'GBDAEG',.54)
for s,n in [(9,66),(10.5,69),(11.75,74),(12.5,81),(14,78),(15.5,74),(16.5,71),(18,69)]:
    bell(s,n,.098,-.25*np.cos(s))
whoosh(12.04,1.22,.4);whoosh(19.93,1.81,1.17)
# First exchange
arrange(20,'DBGA',.82,1);arrange(28,'BEGA',.62,1)
theme(20,.094)
for a,b,n in [(26.48,30.82,17),(54,57.4,32),(80.48,82.55,10),(96,98,16),(98,101.6,32)]:
    for s in np.linspace(a,b,n):click(s+rng.uniform(-.026,.026),.79 if a!=96 else 1.43)
for s in [31.5,83]:
    click(s,1.26);note(s,62,.12,'pluck');note(s+.11,69,.1,'pluck')
for s in [32.3,83.5,175.3]:
    for j,n in enumerate([74,81,78]):bell(s+j*.16,n,.093)
bell(33.87,86,.067)
whoosh(25.96,1.17,.9);whoosh(37.76,2.27,1.05)
for n in [50,57,62,66]:note(36,n,.035,'pad',0,3.9)
# Star taps and rising scale
for s in [40,42,44]:
    click(s-.03,.43);bell(s,74,.175);wind(s-.05,.7,.012,2300,9870)
for i,n in enumerate([62,64,66,67,69,71,73,74]):
    bell(46+i,n,.164,-.61+i*.17)
arrange(46,'DGBA',.46)
arrange(54,'BGA',.87,2)
whoosh(59.94,2.5,1.08)
arrange(60,'BGADGA',.97,2)
theme(60,.096)
boom(66,1.06)
for i in range(40):
    s=70+6*(i/40)**.72
    bell(s,int(rng.choice([62,66,69,71,73,74,76,78,81,83,85,86])),.072,rng.uniform(-.81,.81))
arrange(72,'BA',1.03,3)
for i in range(16):snare(74+i*.125,.15+i*.037)
whoosh(75.96,2.32,1.42)
for track in [mix,send]:
    track[int(sr*75.93):sr*76]*=np.linspace(1,0,sr*76-int(sr*75.93))[:,None]
    track[sr*76:]=0
# A tiny synthesized cat chirp in the sudden silence
click(76,.79)
x=time(.52);phi=np.cumsum(tau/sr*(515+211*np.sin(x*7.3)-126*x))
add(77.56,(np.sin(phi)+.51*np.sin(2*phi)+.24*np.sin(3*phi))*env(x,.066,.22),.057,.38,.23)
wind(76,7,.003,190,950)
for n in [50,57,62,66]:note(83.26,n,.024,'pad',.23,4.96)
whoosh(87.77,1.43,.52)
for i,n in enumerate([69,74,78,74,66,76,79,71,76]):bell(89+i*.75,n,.157,-.56+.14*i)
arrange(88,'DGBE',.49)
arrange(96,'BGA',.86,2);arrange(102,'DGBA',.97,2)
for i,n in enumerate([71,66,66,69,76,78,76,71,66,66,71,78,79]):bell(102.5+.25*i,n,.117,-.51+i*.085)
whoosh(105.85,1.52,.88);whoosh(110,1.21,.83)
arrange(110,'GADB',.74,1);theme(110,.1)
whoosh(113.8,.89,.61);bell(114,81,.12)
for n in [45,52,57]:note(118,n,.036,'pad',0,2.58)
# The finger plays the first phrase, then the line draws the rest
for i,n in enumerate([62,66,69,74,76,74,71]):bell(121+i,n,.165,-.5+.15*i)
arrange(120,'DGBA',.49)
for i,n in enumerate([69,66,64,66,69,71,74,78,76,78,81,85]):
    bell(128+(i+1)*5.5/12,n,.128,.51-i*.085)
arrange(128,'EGA',.84,1)
for j in range(12):tick(131+j*.25,.46+.054*j)
whoosh(133.89,3,1.09);boom(134,1.1)
# Flight. The little tune is now doubled by bowed voices.
arrange(134,'DGBABGADDGBA',1.12,3)
for start in (134,150):
    theme(start,.114,'bell');theme(start,.077,'bow')
for s,n,d in [(0,78,.9),(1,81,.9),(2,83,1.35),(3.5,81,.4),(4,78,.88),(5,76,.89),(6,74,1.7)]:
    note(142+s,n,.096,'bow',.23,d+.34,.5);bell(142+s,n,.12,-.24)
for s in [134,138,142,146,150,154]:
    wind(s,3.58,.014,1150,6120,.47*np.cos(s))
    for j in range(4):note(s+j*.125,[74,78,81,86][j],.036,'bell',-.5+.3*j,1.9)
whoosh(139.93,1.4,.8);whoosh(147.88,1.7,.83);whoosh(157.92,2.04,1.02)
# Encore and sign-off
arrange(158,'DGBA',.47)
for j,n in enumerate([74,76,78,81,78]):bell(159+j*.75,n,.103)
arrange(166,'DGBA',.76,1);theme(166,.108)
for j,n in enumerate([50,57,62,66,69,74]):
    note(174+.063*j,n,.09,'key',-.42+.13*j,4.5,.56)
    note(174+.063*j,n,.033,'pad',.4-.15*j,5.2,.5)
bell(176.05,86,.099)
# Decorrelated stereo room response, generated from scratch
for c in range(2):
    x=time(3.9)
    ir=noise(x,145,6340)*np.exp(-x*2.17)*env(x,.038,.12)
    ir[:1900]=0
    ir*=.78/(np.sqrt(ir@ir))
    for sec,amt in zip([.054,.119,.244,.375],[.16,.19,.12,.15]):
        ir[int(sr*sec)+c*374]+=amt
    tail=oaconvolve(send[:,c]*.67+send[:,1-c]*.33,ir)[:len(mix)]
    tail[round(sr*75.94):round(sr*76.06)]*=np.linspace(1,0,round(sr*76.06)-round(sr*75.94))
    tail[round(sr*76.06):round(sr*77.55)]=0
    mix[:,c]+=tail
mix[:sr//3]*=np.linspace(0,1,sr//3)[:,None]
mix[-2*sr:]*=np.linspace(1,0,2*sr)[:,None]
mix=.92*np.tanh(1.57*mix)
print('10s RMS dB',np.round(10*np.log10(np.mean(mix.reshape(18,-1)**2,axis=1)),1))
write('score.wav',sr,(mix*32767).astype(np.int16))
