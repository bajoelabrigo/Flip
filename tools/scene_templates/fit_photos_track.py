"""Every drawing of a liquid: its hole's box, followed through the whole element. -> pista.json {id:{clip:[[t,x0,y0,x1,y1,rad]]}}"""
import ver,json,numpy as np,sys,os
from ver import *; from scipy import ndimage as nd
import arregla
H=json.load(open('huecos.json')); ids=sys.argv[1:] or list(H); R=json.load(open('pista.json')) if os.path.exists('pista.json') else {}
ver.start()
for t in ids:
    if t in R and not sys.argv[1:]: continue
    d=json.load(open(arregla.BK+t+'/project.json',encoding='utf-8')); cl=[(sid,x) for sid,L in lists(d) for tr in L for x in tr['clips'] if x.get('placeholderId') and x['type']=='image']
    S=json.load(open('ver.json'))[t]['S']; ver.c('load_project',path=prep(t,d,{s['id'] for s in S},0)); W=d['width']
    dur=max(x['timelineStartUs']+x['timelineDurationUs'] for _,x in cl); C=[]
    for k in range(int(dur/1e6*30)):
        a=np.asarray(Image.open(ver.c('capture',at=(k+.4)/30,full=True)['path']).convert('RGB')).astype(int); z=a.shape[1]/W
        lb,n=nd.label(a.sum(2)<45); e=set(lb[0])|set(lb[-1])|set(lb[:,0])|set(lb[:,-1]); q=[]
        for i,sl in enumerate(nd.find_objects(lb),1):
            if i in e or sl is None: continue
            h,w=sl[0].stop-sl[0].start,sl[1].stop-sl[1].start
            if w*h<500*z*z: continue
            ys,xs=np.where(lb[sl]==i); cx,cy=(w-1)/2,(h-1)/2
            # smallest circle: a few steps from the box's middle towards the farthest point
            px,py=cx,cy
            for s in range(60):
                D=(xs-px)**2+(ys-py)**2; j=D.argmax(); g=1/(s+2); px+=(xs[j]-px)*g; py+=(ys[j]-py)*g
            r=float(np.sqrt(((xs-px)**2+(ys-py)**2).max()))
            q.append([round(v/z,1) for v in(sl[1].start,sl[0].start,sl[1].stop,sl[0].stop,len(xs)/z,sl[1].start+px,sl[0].start+py,r)])
        C.append(q)
    R[t]={'fr':C,'main':{}}; print(t,len(C),flush=True); json.dump(R,open('pista.json','w'))
ver.B.close()
