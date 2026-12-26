"""Percussion and plucked-string reduction of Beethoven Op.92 II, opening A minor ostinato.
Ernst Pauer piano reduction, Augener 8011, 1888, IMSLP 192167 p.18.
Repeat and vary the orchestration of the opening figure to fit the scene.
"""
import array, math, random, wave
from math import exp, sin, tau, tanh
rng=random.Random(476)
with wave.open('Ambience.wav','rb') as original:
    rate=original.getframerate()
    n=original.getnframes()
    source=array.array('h',original.readframes(n))
track=[0.0]*n
def strike(start,voice,velocity,strings):
    first=round(start*rate)
    length=1.8 if voice==0 else .94
    low=0
    for i in range(min(int(rate*length),n-first)):
        t=i/rate
        noise=rng.uniform(-1,1)
        low+=.17*(noise-low)
        # Drum head and rim sounds follow Beethoven's long-short-short-long-long rhythm.
        if voice==0:
            drum=.49*sin(tau*(55*t+1.54*(1-exp(-41*t))))*exp(-6.1*t)
            drum+=.19*sin(tau*111*t)*exp(-11*t)+low*.58*exp(-42*t)
        elif voice==1:
            drum=.19*sin(tau*164*t)*exp(-21*t)+(.18*noise+.45*low)*exp(-19*t)
        else:
            drum=.14*(noise-low)*exp(-33*t)+.16*sin(tau*332*t)*exp(-48*t)
        body=0
        for pitch,gain in strings:
            p=tau*pitch*t
            body+=gain*(sin(p)+.38*sin(2.001*p)+.16*sin(3.004*p)+.09*sin(4.01*p))
        body*=min(1,t*180)*exp(-t*(3.1 if voice==0 else 5.8))
        track[first+i]+=velocity*(drum*min(1,t*1600)+body)
beat=2.75/4
for k,level in enumerate([.66,.89,0,0,.34,.4,.54,1,.92,.52]):
    if not level:continue
    for j,(offset,voice,dynamic) in enumerate([(0,0,1),(1,1,.82),(1.5,2,.82),(2,0,.81),(3,1,.78)]):
        notes=[(110,.16),(164.814,.09),(261.626,.08)]
        if k>=4:notes.append((329.628,.09))
        if voice==0:notes.append((55,.11))
        strike(k*4*beat+offset*beat,voice,level*dynamic,notes)
# Short reflections in the stone hall
out=array.array('h')
for i,dry in enumerate(track):
    t=i/rate
    wet=sum(track[i-delay]*gain for delay,gain in [(1367,.14),(2537,.105),(4021,.07),(5953,.04)] if i>=delay)
    mix=(dry+wet)*min(1,(28-t)/1.9)+source[i]/32768*(.87 if 5.4<t<11 else .56)
    out.append(int(30200*tanh(1.29*mix)))
with wave.open('Stillness.wav','wb') as f:
    f.setparams((1,2,rate,0,'NONE','NONE'))
    f.writeframes(out.tobytes())
print(len(out)/rate,max(map(abs,out)))
