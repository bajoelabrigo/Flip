"""Liquids: the photo covers the whole hole all the time it is there. Round and square holes: the photo goes UNDER the
drawing and follows the hole, so the drawing itself cuts it and nothing is left black. Odd holes (a note, a drop): a circle on top."""
import json,os,sys,math,numpy as np
from fit_photos_geometry import P,lists
from fit_photos import BK,rr,lane
R=json.load(open('pista.json')); U=json.load(open('huecos.json'))
RARO={'fx-l39-e05','fx-l52-e06','fx-l57-e06','fx-l58-e01','fx-l58-e08'}
ENCIMA={'fx-l57-e01'}  # the hole is a camera drawn in two pieces: the photo covers it
CAJA={'fx-l57-e01','fx-l57-e03','fx-l57-e05','fx-l58-e02','fx-l58-e03','fx-l58-e06','fx-l58-e07'}
def follow(fr,a,z,slot,raro):
    """the hole from the middle of its still time, backwards and forwards"""
    W=range(max(0,int(a*30)),min(len(fr),int(z*30))); mid=list(W)[len(W)//2]; sx,sy=slot[0]+slot[2]/2,slot[1]+slot[3]/2
    d=lambda h,x,y: math.hypot((h[0]+h[2])/2-x,(h[1]+h[3])/2-y)
    c=[h for h in fr[mid] if d(h,sx,sy)<1.2*max(slot[2:])]; m=max(c,key=lambda h:h[4]); out={mid:m}
    for st in(1,-1):
        p=m; k=mid+st; miss=0; lo,hi=(.55,1.7) if raro else (.15,4)
        while 0<=k<len(fr):
            s=max(p[2]-p[0],p[3]-p[1]); c=[h for h in fr[k] if d(h,(p[0]+p[2])/2,(p[1]+p[3])/2)<.9*s+20 and lo<h[4]/p[4] and h[4]<(hi*p[4] if raro else max(hi*p[4],1.4*m[4])) and (not raro or h[7]<1.2*m[7])]
            if not c:
                miss+=1; k+=st
                if miss>12: break
                continue
            miss=0
            p=min(c,key=lambda h:d(h,(p[0]+p[2])/2,(p[1]+p[3])/2)+abs(h[4]-p[4])**.5); out[k]=p; k+=st
    return out,m
def window(q):
    on=[x[0] for x in q if x[1]>.5]; return min(on),max(on)+.001
def fix(t):
    doc=json.load(open(BK+t+'/project.json',encoding='utf-8')); L=doc['tracks']; fr=R[t]['fr']; info=[]; move=[]
    cl=[(tr,c) for tr in L for c in tr['clips'] if c.get('placeholderId') and c['type']=='image']
    wins={c['id']:window(U[t][c['id']]['q']) for _,c in cl}; N=len(cl)
    for tr,c in cl:
        u=U[t][c['id']]; H,m=follow(fr,*wins[c['id']],u['slot'],t in RARO or t=='fx-l57-e05')
        others=[wins[i] for i in wins if i!=c['id']]
        for k in list(H):
            if any((k+.5)/30>=o[0]-.12 if o[0]>wins[c['id']][0] else (k+.5)/30<wins[c['id']][0]-.1 for o in others): H.pop(k)
        raro=t in RARO; box=t in CAJA; w0,h0=m[2]-m[0],m[3]-m[1]; keys={p:[] for p in('x','y','width','height','opacity')}; pad=1.10 if not raro else 1.03
        ks=sorted(H); last=None; ok=False
        for k in range(len(fr)):
            h=H.get(k); T=round(k/30*1e6); o=1.0 if h else 0.0
            if last!=o: keys['opacity'].append({'timeUs':T,'value':o,'hold':True}); last=o
            if not h: continue
            if raro: cx,cy,r=h[5],h[6],h[7]; w=hh=2*r*pad+2
            elif box: s=max((h[2]-h[0])/w0,(h[3]-h[1])/h0); w,hh=w0*s*pad+3,h0*s*pad+3; cx,cy=(h[0]+h[2])/2,(h[1]+h[3])/2
            else: w=hh=max(h[2]-h[0],h[3]-h[1],2*h[7])*pad+3; cx,cy=(h[0]+h[2])/2,(h[1]+h[3])/2
            for p,v in(('x',cx-w/2),('y',cy-hh/2),('width',w),('height',hh)): keys[p].append({'timeUs':T,'value':round(v,2)})
        # still parts: first and last key only, small wobble of the measure ironed out
        for p in('x','y','width','height'):
            q=keys[p]; 
            for i in range(1,len(q)):
                if abs(q[i]['value']-q[i-1]['value'])<1.1: q[i]['value']=q[i-1]['value']
            q=[e for i,e in enumerate(q) if not(0<i<len(q)-1 and q[i-1]['value']==e['value']==q[i+1]['value'])]
            if len({e['value'] for e in q})==1: q=q[:1]; q[0]['timeUs']=0
            if t.startswith('fx') and len(q)>1:
                for e in q[:-1]: e['hold']=True  # drawn frame by frame: it steps with the drawing
            c[p]={'keyframes':q}
        c['opacity']={'keyframes':keys['opacity']}; info.append((c['id'],ks[0]/30,ks[-1]/30,[round(v) for v in(w0,h0)],len(c['x']['keyframes'])))
        asp=h0/w0; move.append((tr,c,'freeform' if box else 'ellipse',rr(1,asp,(.5 if asp<.4 else .06 if t=='fx-l58-e06' else .3)*min(1,asp)) if box else None,raro))
    for tr,c,sh,pts,raro in move:
        lane(L,next(i for i,q in enumerate(L) if q is tr),c,sh,pts)
        if not raro and t not in ENCIMA:
            i=next(i for i,q in enumerate(L) if q is tr); two=L[i:i+2]; del L[i:i+2]; L.extend(two)
    return doc,info
if __name__=='__main__':
    for t in sys.argv[1:] or R:
        if len(R[t]['fr'])<5: continue
        d,i=fix(t); print(t,i); raw=open(BK+t+'/project.json','rb').read().decode('utf-8'); nl='\r\n' if '\r\n' in raw else '\n'; se=raw.split('\n',2)[1]; ind=len(se)-len(se.lstrip(' ')) or None
        open(P+t+'/project.json','wb').write(json.dumps(d,ensure_ascii=False,indent=ind).replace('\n',nl).encode('utf-8'))
