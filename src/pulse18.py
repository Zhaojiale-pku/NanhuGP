"""原创器乐《末班信号》。44.1 kHz 立体声，150 BPM，32 小节。使用解析波形与固定种子合成。"""
import numpy as np
from scipy.signal import butter,sosfilt
from pathlib import Path
S=44100;B=17640;L=128*B
rng=np.random.default_rng(139)
mix=np.zeros((L,2))
def add(pos,sound,pan=0):
 i=round(B*pos)%L;x=np.asarray(sound);p=min(L-i,len(x));v=np.sqrt([1-pan,1+pan])
 mix[i:i+p]+=x[:p,None]*v
 if p<len(x):mix[:len(x)-p]+=x[p:,None]*v
def T(n):return np.arange(int(S*n))/S
def flt(x,f,kind='lowpass'):return sosfilt(butter(2,f,fs=S,output='sos',btype=kind),x)
tau=2*np.pi
def voice(m,d,pan,level):
 t=T(d);f=440*2**((m-69)/12)
 z=f*t+pan*.08
 osc=sum(np.sin(tau*h*z)/h for h in range(1,10))
 return level*(osc+.5*np.sin(tau*.997*z)+.42*np.sin(tau*2.008*z))*np.minimum(1,t*245)*np.minimum(1,(d-t)*38)*np.exp(-t*2.8)
t=T(.37);kick=.96*np.sin(tau*(52*t-1.65*np.exp(-t*70)))*np.exp(-12*t)+rng.normal(0,.08,len(t))*np.exp(-t*370)
t=T(.27);sn=.55*np.sin(tau*(161*t-.24*np.exp(-t*45)))*np.exp(-t*28)+flt(rng.normal(0,.38,len(t)),720,'highpass')*np.exp(-t*16)
roots=[29,25,32,27,29,25,24,27]
lead=[12,19,22,19,15,17,15,12,10,15,19,22,24,19,17,15]
for b in range(32):
 root=roots[b%8];minor=b%8 in (0,4,6);third=3 if minor else 4
 for h in [0,7,12+third]:
  add(b*4,voice(root+12+h,1.60,.45,.046),.55)
  add(b*4,voice(root+12+h,1.60,-.55,.046),-.55)
 for i in range(16):
  p=b*4+i/4
  if i in (0,6,10) or i==13 and b%2 or b%8 in (3,7) and i in (3,14):add(p,kick)
  if i in (4,12) or (b%8==7 and i in (10,14,15)):add(p,sn,.02)
  if i%2==0 or b%4==3:
   t=T(.142);add(p,flt(rng.normal(0,1,len(t)),7900,'highpass')*np.exp(-t*(28 if i%4==2 else 90))*.11,(-1)**(i//2)*.38)
  if i in (0,3,6,8,10,13):
   t=T(.19);f=440*2**((root+(12 if i==8 else 7 if i==13 else 0)-69)/12)
   add(p,.32*np.sin(tau*t*f)*np.minimum(1,t*91)*np.minimum(1,(.19-t)*36)+voice(root,.19,0,.128))
  if (i in (2,5,7,10,13,15) and b%16 not in (7,8)) or (b%16 in (7,8) and i in (0,8)):
   m=53+lead[(b*3+i//2)%16]-(12 if b<8 or 16<=b<20 else 0)
   add(p,voice(m,.19,.19,.114),-.14)
   add(p+.375,voice(m,.26,-.07,.044),.67)
   add(p+.75,voice(m,.23,.22,.016),-.63)
 for k in (0,1):
  if b%8==7:
   t=T(1.6);add(b*4,flt(rng.normal(0,.062,len(t)),6000)*t**2*.6,(2*k-1)*.7)
mix=flt(mix.T,32,'highpass').T
mix=np.tanh(mix*1.42)*.93
print('score RMS peak',np.mean(mix**2)**.5,np.max(abs(mix)))
(mix*32767).astype('<i2').tofile('data/signal.pcm')
Path('data/music-credit.txt').write_text('南湖飞驰 18 · 末班信号 / LAST SIGNAL\n本游戏原创电子器乐，150 BPM。旋律、编曲和音色由 src/pulse18.py 离线合成。未使用外部音乐录音或采样包。可随游戏分发。\n',encoding='utf8')
