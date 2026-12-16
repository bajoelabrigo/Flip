import json,os,collections,re,bisect,sys
P='C:/Users/bajoe/Downloads/FlipStudio/tienda/plantillas/paquetes/'
def lists(d):
    yield 'main',d.get('tracks',[])
    for s in d.get('sequences',[]) or []: yield s.get('id','seq'),s.get('tracks',[])
def at(v,t,df=0.):
    if v is None: return df
    if not isinstance(v,dict): return float(v)
    k=v.get('keyframes') or []
    if not k: return float(v.get('value',df))
    if t<=k[0]['timeUs']: return float(k[0]['value'])
    for a,b in zip(k,k[1:]):
        if a['timeUs']<=t<b['timeUs']:
            if a.get('hold'): return float(a['value'])
            f=(t-a['timeUs'])/(b['timeUs']-a['timeUs']); return a['value']+(b['value']-a['value'])*f
    return float(k[-1]['value'])
def box(c,t):
    l=t-c['timelineStartUs']; return at(c.get('x'),l),at(c.get('y'),l),at(c.get('width'),l),at(c.get('height'),l),at(c.get('opacity'),l,1.),at(c.get('rotation'),l,0.)
def out(sb,bb,st):
    # worst corner of the slot box sb outside the shape bb, as px beyond the edge
    x,y,w,h=sb[:4]; X,Y,W,H=bb[:4]; cx,cy=X+W/2,Y+H/2; k=st['kind']; worst=0
    for px in (x,x+w):
        for py in (y,y+h):
            dx,dy=abs(px-cx),abs(py-cy)
            if k=='ellipse':
                r=((dx/(W/2))**2+(dy/(H/2))**2)**.5; worst=max(worst,(r-1)*min(W,H)/2)
            else:
                r=min(st.get('cornerRadius',0) if k=='rounded-rectangle' else 0,W/2,H/2)
                ex,ey=dx-(W/2-r),dy-(H/2-r)
                worst=max(worst,(max(ex,0)**2+max(ey,0)**2)**.5-r if ex>0 and ey>0 else max(ex,ey)-r)
    return worst
if __name__=='__main__':
    kinds=collections.Counter(); R=[]
    for t in sorted(os.listdir(P)):
        try: d=json.load(open(P+t+'/project.json',encoding='utf-8'))
        except Exception: continue
        for sid,L in lists(d):
            MK={o.get('linkedClipId') for q in L for o in q.get('clips',[]) if (o.get('mask') or {}).get('shape','none') not in('none',None)}
            for i,tr in enumerate(L):
                for c in tr.get('clips',[]):
                    if not(c.get('placeholderId') and c.get('type') in('image','video')) or c.get('matte') or c['id'] in MK: continue
                    best=None
                    for fr in (.35,.5,.65):
                        T=c['timelineStartUs']+int(c['timelineDurationUs']*fr); sb=box(c,T)
                        if sb[4]<.5 or sb[2]<20 or sb[2]>=d['width']*.98 and sb[3]>=d['height']*.98: continue
                        for j,ot in enumerate(L):
                            for o in ot.get('clips',[]):
                                if o.get('type')!='shape' or not o['timelineStartUs']<=T<o['timelineStartUs']+o['timelineDurationUs']: continue
                                bb=box(o,T)
                                if bb[4]<.3 or bb[2]<=0 or bb[3]<=0: continue
                                s=o['shapeStyle']; kinds[s['kind']]+=1
                                if abs(bb[0]+bb[2]/2-sb[0]-sb[2]/2)>.15*sb[2] or abs(bb[1]+bb[3]/2-sb[1]-sb[3]/2)>.15*sb[3]: continue
                                q=(bb[2]/sb[2],bb[3]/sb[3])
                                if not(.8<q[0]<1.7 and .8<q[1]<1.7): continue
                                e=out(sb,bb,s) if s['kind'] in('ellipse','rounded-rectangle','rectangle') else None
                                best=(best or [])+[(j-i,s['kind'],round(q[0],2),round(q[1],2),None if e is None else round(e),o['id'],s.get('cornerRadius'))]
                    if best:
                        u={b[5]:b for b in best}; R.append(dict(t=t,seq=sid,clip=c['id'],label=c.get('placeholderLabel'),w=round(sb[2]),h=round(sb[3]),near=list(u.values())))
    print(kinds); json.dump(R,open('censo.json','w',encoding='utf-8'),ensure_ascii=False)
    print(len(R),len({r['t'] for r in R}))
    G=collections.Counter()
    for r in R:
        b=[n for n in r['near'] if n[0]>0]; a=[n for n in r['near'] if n[0]<0]
        f=lambda N:','.join(sorted({n[1][:4]+('!' if (n[4] or 0)>3 else '') for n in N}))
        G[(re.match(r'(fx-[a-z]+\d+|[a-z]+\d*)',r['t']).group(0),'debajo '+f(b),'encima '+f(a))]+=1
    for k,v in G.most_common(120): print(v,*k)
