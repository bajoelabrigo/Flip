"""Photo slots cut to the shape they sit on. Reads measurements of ver.py (o/*_0.jpg: the template without photos)."""
import json,os,sys,math,shutil,copy,numpy as np
from PIL import Image
from scipy import ndimage as nd
from fit_photos_geometry import P,lists,box,out as outside
BK='E:/FlipStudio/pruebas/paquetes-antes-fotos-forma/'
V=json.load(open('ver.json')); SRC=BK if os.path.isdir(BK) else None
# holes and discs measured on the picture: id -> (kind, share of what was measured)
MED={**{t:'disc' for t in ('yt-intro-a-mano','yt-intro-educacion','llt-david','llt-sarah','fx-l54-e01','fx-l54-e02','fx-l54-e03','fx-l54-e04','fx-l57-e02','fx-l57-e04','fx-l57-e07','fx-l58-e04','fx-l58-e05','fx-l52-e07','fx-l52-e06','fx-l52-e08','fx-l39-e05','fx-l57-e06','fx-l58-e01','fx-l58-e08','fx-l58-e02')},
     **{t:'caja' for t in ('fx-l57-e01','fx-l57-e03','fx-l57-e05','fx-l58-e03','fx-l58-e06','fx-l58-e07')}}
MAN={'fx-l57-e01':(1.06,1.06,'caja'),'fx-l57-e02':(1.2,1.2,'disc'),'fx-l57-e03':(1.02,1.36,'caja'),'fx-l58-e02':(.6,.6,'disc'),'yt-intro-a-mano':(1.27,1.27,'disc'),'yt-intro-educacion':(1.25,1.25,'disc')}
NO={'yt-game-mvp','yt-game-intro-pixel'}
def rr(w,h,r,n=8):
    r=min(r,w/2,h/2); pts=[]
    for cx,cy,a0 in ((w-r,r,-90),(w-r,h-r,0),(r,h-r,90),(r,r,180)):
        for i in range(n+1):
            a=math.radians(a0+90*i/n); pts.append([round((cx+r*math.cos(a))/w,6),round((cy+r*math.sin(a))/h,6)])
    return pts
def lane(L,i,c,shape,pts=None):
    ids={x['id'] for t in L for x in t.get('clips',[])}|{t.get('id') for t in L}
    def nid(p):
        n=1
        while f'{p}{n}' in ids: n+=1
        ids.add(f'{p}{n}'); return f'{p}{n}'
    m={'shape':shape,'x':.5,'y':.5,'w':1.0,'h':1.0,'feather':0,'enabled':True}
    if pts: m['points']=pts
    host=L[i]
    if not host.get('id'): host['id']=nid('tf')
    clip={'id':nid('mf'),'type':'adjustment','adjustmentKind':'mask','linkedClipId':c['id'],'timelineStartUs':c['timelineStartUs'],'timelineDurationUs':c['timelineDurationUs'],'srcInUs':0,'srcOutUs':c['timelineDurationUs'],'mask':m}
    j=i+1
    while j<len(L) and L[j].get('parentTrackId')==host['id']:
        if L[j].get('adjustmentScope')=='parentTrack' and all(x['timelineStartUs']+x['timelineDurationUs']<=clip['timelineStartUs'] or x['timelineStartUs']>=clip['timelineStartUs']+clip['timelineDurationUs'] for x in L[j]['clips']):
            L[j]['clips'].append(clip); L[j]['clips'].sort(key=lambda x:x['timelineStartUs']); return
        j+=1
    L.insert(j,{'id':nid('tl'),'type':'adjustment','name':'Máscara','clips':[clip],'transitions':[],'adjustmentScope':'parentTrack','parentTrackId':host['id']})
def grow(c,kw,kh,fx,fy):
    """Box scaled about its own centre, then its centre moved by a share (fx,fy) of the old size, at every key."""
    T=sorted({k['timeUs'] for p in('x','y','width','height') for k in c[p]['keyframes']}); old=copy.deepcopy({p:c[p] for p in('x','y','width','height')})
    from fit_photos_geometry import at
    for p,s,k,f in(('x','width',kw,fx),('y','height',kh,fy)):
        ks=[]
        base={q['timeUs']:q for q in old[p]['keyframes']}
        if len(old[s]['keyframes'])==1 and len(old[p]['keyframes'])>=1:
            w=old[s]['keyframes'][0]['value']
            for q in c[p]['keyframes']: q['value']=round(q['value']+w*(f+(1-k)/2),3)
        else:
            ts=sorted({q['timeUs'] for z in(p,s) for q in old[z]['keyframes']}); sb={q['timeUs']:q for q in old[s]['keyframes']}
            for t in ts:
                q=copy.deepcopy(base.get(t) or sb.get(t)); q['value']=round(at(old[p],t)+at(old[s],t)*(f+(1-k)/2),3); ks.append(q)
            c[p]['keyframes']=ks
        for q in c[s]['keyframes']: q['value']=round(q['value']*k,3)
        for q in c[p]['keyframes']+c[s]['keyframes']: pass
def measure(t,r,s):
    k=next((i for i,T in enumerate(r['T']) if s['a']<=T<s['z']),0); a=np.asarray(Image.open(f'o/{t}_{k}_0.jpg')).astype(int); z=a.shape[1]/r['w']
    x,y,w,h=[v*z for v in s['b']]; cx,cy=int(x+w/2),int(y+h/2); ref=np.median(a[cy-2:cy+3,cx-2:cx+3].reshape(-1,3),0); g=int(max(w,h)*1.6)
    y0,x0=max(0,cy-g),max(0,cx-g); A=a[y0:cy+g,x0:cx+g]; m=np.abs(A-ref).sum(2)<70; lb,n=nd.label(nd.binary_opening(m,iterations=1)); v=lb[cy-y0,cx-x0]
    if not v: return None
    ys,xs=np.where(lb==v); u0,u1,v0,v1=xs.min(),xs.max()+1,ys.min(),ys.max()+1; ox,oy=(u0+u1)/2,(v0+v1)/2; ok=u1-u0<2.6*w and v1-v0<2.6*h
    far=np.sqrt((xs-ox)**2+(ys-oy)**2).max()
    return dict(ok=ok,w=(u1-u0)/w,h=(v1-v0)/h,fx=(ox+x0-cx)/w,fy=(oy+y0-cy)/h,far=2*far/w)
def fix(t,log):
    d=json.load(open((BK if os.path.exists(BK+t+'/project.json') else P)+t+'/project.json',encoding='utf-8')); did=0
    for sid,L in lists(d):
        MK={o.get('linkedClipId') for q in L for o in q.get('clips',[]) if (o.get('mask') or {}).get('shape','none') not in('none',None)}
        todo=[]
        for i,tr in enumerate(L):
            for c in tr.get('clips',[]):
                if not(c.get('placeholderId') and c.get('type') in('image','video')) or c.get('matte') or c['id'] in MK: continue
                s=next((s for s in V.get(t,{}).get('S',[]) if s['id']==c['id']),None)
                if not s: continue
                if t in MED and c.get('placeholderLabel')=='Tu logo':
                    M=dict(ok=1,w=MAN[t][0],h=MAN[t][1],fx=0,fy=0,far=9) if t in MAN else measure(t,V[t],s)
                    if not M or not M['ok']: log.append((t,c['id'],'SIN MEDIDA',M)); continue
                    if MED[t]=='caja': grow(c,M['w']*1.04,M['h']*1.04,M['fx'],M['fy']); todo.append((tr,c,'freeform',rr(1,M['h']/M['w'],(.5 if M['w']>2*M['h'] else .24)*min(1,M['h']/M['w'])))); 
                    else: D=max(M['w'],M['h'])*1.04 if M['far']==9 else max(max(M['w'],M['h'])*1.03,M['far']*1.01); grow(c,D,D,M['fx'],M['fy']); todo.append((tr,c,'ellipse',None))
                    log.append((t,c['id'],MED[t],{k:round(float(v),2) for k,v in M.items()})); did+=1; continue
                if t in NO or t.startswith('ad-'): continue
                T=s['T']; sb=s['b']; B=[]
                for j,ot in enumerate(L):
                    for o in ot.get('clips',[]):
                        if o.get('type')!='shape' or not o['timelineStartUs']<=T<o['timelineStartUs']+o['timelineDurationUs']: continue
                        bb=box(o,T); st=o['shapeStyle']
                        if bb[4]<.3 or min(bb[2:4])<=0 or st['kind'] not in('rounded-rectangle','ellipse','parallelogram'): continue
                        if abs(bb[0]+bb[2]/2-sb[0]-sb[2]/2)>.1*sb[2] or abs(bb[1]+bb[3]/2-sb[1]-sb[3]/2)>.12*sb[3]: continue
                        if not(.9<bb[2]/sb[2]<1.7 and .9<bb[3]/sb[3]<1.7): continue
                        if st['kind']=='ellipse' and abs(sb[2]-sb[3])>1: continue
                        B.append((bb[2]*bb[3],j,o,bb,st))
                if not B: continue
                A,j,o,bb,st=min(B,key=lambda q:q[0]); k=st['kind']
                if k=='rounded-rectangle':
                    ins=max(0,min(sb[0]-bb[0],sb[1]-bb[1],bb[0]+bb[2]-sb[0]-sb[2],bb[1]+bb[3]-sb[1]-sb[3])); r=min(st.get('cornerRadius',0),bb[2]/2,bb[3]/2)-ins
                    if r<3 or outside(sb,bb,st)<.5: continue
                    todo.append((tr,c,'freeform',rr(sb[2],sb[3],min(r,.22*sb[2]) if t=='ig13-muro-de-fotos' else r))); log.append((t,c['id'],'redondeada',round(r)))
                elif k=='ellipse' and j>L.index(tr):
                    D=.93*min(bb[2],bb[3])/min(sb[2:4]); 
                    if sb[2]!=sb[3] or not 1<=D<1.6: log.append((t,c['id'],'elipse rara',sb,bb[:4])); continue
                    grow(c,D,D,(bb[0]+bb[2]/2-sb[0]-sb[2]/2)/sb[2],(bb[1]+bb[3]/2-sb[1]-sb[3]/2)/sb[3]); todo.append((tr,c,'ellipse',None)); log.append((t,c['id'],'circulo',round(D,2)))
                elif k=='parallelogram':
                    q=.25; w,h=sb[2:4]; W,H=bb[2:4]; dx,dy=sb[0]-bb[0],sb[1]-bb[1]; sk=q*W
                    ed=lambda yy: (sk*(1-(yy+dy)/H)-dx, W-sk+sk*(1-(yy+dy)/H)-dx)
                    g=14; l0,r0=ed(0); l1,r1=ed(h); pts=[[max(0,(l0+g)/w),0],[min(1,(r0-g)/w),0],[min(1,(r1-g)/w),1],[max(0,(l1+g)/w),1]]
                    todo.append((tr,c,'freeform',pts)); log.append((t,c['id'],'inclinada',pts))
                else: continue
                did+=1
        for tr,c,sh,pts in todo: lane(L,next(i for i,q in enumerate(L) if q is tr),c,sh,pts)
    return d,did
if __name__=='__main__':
    log=[]; n=0
    for t in V:
        if t=='_err' or sys.argv[2:] and t not in sys.argv[2:]: continue
        d,k=fix(t,log)
        if not k:
            if sys.argv[1]=='write' and os.path.exists(BK+t+'/project.json'): shutil.copy2(BK+t+'/project.json',P+t+'/project.json'); shutil.rmtree(BK+t)
            continue
        n+=1
        if sys.argv[1]=='write':
            f=P+t+'/project.json'
            if not os.path.exists(BK+t+'/project.json'): os.makedirs(BK+t,exist_ok=True); shutil.copy2(f,BK+t+'/project.json')
            raw=open(BK+t+'/project.json','rb').read().decode('utf-8'); nl='\r\n' if '\r\n' in raw else '\n'; se=raw.split('\n',2)[1] if '\n' in raw else ''; ind=len(se)-len(se.lstrip(' ')) or None
            open(f,'wb').write(json.dumps(d,ensure_ascii=False,indent=ind).replace('\n',nl).encode('utf-8'))
    json.dump(log,open('log.json','w'),default=str)
    import collections; print(n,len(log),collections.Counter(l[2] for l in log)); [print(*l) for l in log if l[2] not in('redondeada',)]
    print(sorted({l[0] for l in log if l[2]=='redondeada'}))
