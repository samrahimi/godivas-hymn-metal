from pathlib import Path
import numpy as np, subprocess, sys
assets = Path(__file__).resolve().parents[1] / "Godiva"
x=np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i',assets / "Song.mp3",'-map','0:a','-ar','16000','-ac','1','-f','f32le','-']),dtype='f')
h=80
N=1024
F=np.abs(np.fft.rfft(np.lib.stride_tricks.sliding_window_view(np.pad(x,N//2),N)[::h]*np.hanning(N).astype('f')))
hz=np.fft.rfftfreq(N,1/16000)
def band(a,b):
 return np.sum(F[:,(hz>=a)&(hz<b)]**2,axis=1)**0.5
def nr(a):
 l,r=np.percentile(a,[7,97])
 return np.clip((a-l)/(r-l),0,1)
def onset(a):
 return nr(np.maximum(0,a-np.roll(a,4)))
k=band(36,103)
s=band(137,255)
v=band(385,2450)
top=band(5500,8000)
allF=band(0,8000)
att=nr(np.maximum(0,(F**.6-np.roll(F**.6,4,axis=0))).sum(axis=1))
a=0.8*att+0.4*onset(top)+onset(k)+0.35*onset(s)
if 'time' in sys.argv:
 for start in range(0,209,8):
  l=int(start*200)
  peaks=[i for i in range(l,min(l+1600,len(a)-12)) if a[i]>1.1 and a[i]==max(a[max(0,i-11):i+12])]
  print(' '.join(f'{i/200:6.3f}'+('!' if a[i]>2 else ' ') for i in peaks))
times=[1.88,3.80,7.68,11.58,17.39,21.73,25.64,29.50,32.41,40.066,47.73,55.37,63.04,70.70,78.38,86.065,89.42,104.77,108.61,120.12,129.725,145.18,160.06,166.08,173.95,177.84,180.23,183.21,186.76,188.915,196.65,199.59,201.88,203.24,204.79,205.89,207.07,208.87]
beats=[0]
for i in np.diff(times):
 beats.append(beats[-1]+round(i/(.59 if 2.28<i<3.01 and beats[-1]>350 else .481)*2)/2)
def filt(y,w):
 kernel=np.hanning(w)
 return np.convolve(y,kernel/kernel.sum(),mode='same')
def decay(y,d):
 z=np.zeros_like(y)
 for j in range(1,len(z)):
  z[j]=max(z[j-1]*d,y[j])
 return z
ts=np.arange(len(a))/200
be=np.interp(ts,[-.04]+times+[210.31],[-4]+beats+[beats[-1]+3])
kick=decay((onset(k)*.72+.28*nr(k))**1.6,.94)
sn=decay((onset(top)*.45+.35*onset(s)+.2*att)**1.3,.953)
energy=nr(filt(allF,31))
voice=nr(filt(v,17))**1.6
np.column_stack((be,kick,sn,energy,voice)).astype('<f4').tofile(assets / "rhythm.bin")
print(list(zip(times,beats)))
