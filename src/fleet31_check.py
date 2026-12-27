"""验证六车游戏网格、转动中心和材质。

python -X utf8 src/fleet31_check.py [--preview]
--preview 仅在没有烘焙的联调版本使用；终版要求包含有效的 AO。
"""
from __future__ import annotations
from pathlib import Path
import argparse,struct,json
import numpy as np
from fleet31_cabin import EYE,wheel_geometry
from fleet31_geom import MODELS,ROOT,A,V,X,Y,Z,unit

VBO=np.dtype([('p','<f4',3),('n','<i2',3),('ao','<i2'),('c','u1',4)])
HEADER=struct.Struct('<4sII12f11I')

def require(cond,msg):
    if not cond:raise ValueError(msg)

def check(path:Path,i:int,*,preview=False):
    spec=MODELS[i]
    raw=path.read_bytes()
    magic,nv,ni,*fields=HEADER.unpack_from(raw)
    require(magic==b'458S',f'{path} 文件头错误')
    require(nv>0 and ni%3==0 and 200000<=ni//3<=350000,'异常网格密度')
    require(len(raw)==HEADER.size+nv*VBO.itemsize+ni*4,'文件截断或者尾部污染')
    wheels=A(fields[:12]).reshape(4,3)
    require(np.max(np.abs(wheels-A([spec.center(j)for j in range(4)])))<.00002,'轮轴次序或坐标错误')
    counts=np.array(fields[12:])
    require(np.all(counts>0) and np.all(counts%3==0) and counts.sum()==ni,'11 个批次不完整')
    mesh=np.frombuffer(raw,VBO,nv,HEADER.size)
    ind=np.frombuffer(raw,'<u4',ni,HEADER.size+nv*VBO.itemsize)
    require(ind.max()<nv,'错误索引')
    batches=np.split(ind,counts.cumsum()[:-1])
    xyz=mesh['p'];tags=mesh['c'][:,3]
    require(np.all(np.isfinite(xyz)) and np.abs(xyz).max()<2.5,'坐标超界')
    normals=mesh['n'].astype('f')/32767
    require(np.all(np.abs(np.linalg.norm(normals,axis=1)-1)<.005),'异常法线')
    require(np.all(mesh['ao']>=0),'AO 取值越界')
    threshold=np.quantile(mesh['ao'],.05)/32767
    if not preview:require(threshold<.78,'烘焙缺失或过弱')
    first=-1
    for j,ids in enumerate(batches):
        require(ids.min()>first,'批次共用错误顶点')
        first=ids.max()
        tris=xyz[ids.reshape(-1,3)]
        areas=np.sum(np.cross(tris[:,1]-tris[:,0],tris[:,2]-tris[:,0])**2,axis=1)
        require(np.all(areas>1.e-19),f'批次 {j} 中有零面积三角形')
        if j==1:require(set(tags[ids])=={2,3},'透明件误分类')
        if j in (2,4,6,8):
            c=wheels[(j-2)//2]
            dist=np.linalg.norm((xyz[ids]-c)[:,1:],axis=1)
            require(abs(dist.max()-spec.tire)<.003,'轮胎半径不一致')
        if j==0:
            require(set(tags[ids])>={1,18,19,20,21,29,30,32,33,34,35,55},'仪表、镜面或灯组标签缺失')
            require(not set(tags[ids])&{2,3},'车身中有透明件')
    o,r,U,N=wheel_geometry(i)
    wp=xyz[tags>=40]
    require(len(wp)>500 and np.linalg.norm(wp-o,axis=1).max()<.239,'方向盘批次异常')
    mirrors=[]
    for tag in (32,33,34,35):
        mask=tags==tag
        q=xyz[mask]
        flat=q[:,(0,2)]
        width,height=np.ptp(flat,axis=0)
        vals=mesh['c'][mask,:2]/255.
        expect=(flat-flat.min(0))/(width,height)
        require(width>.10 and height>.045 and np.max(abs(vals-expect))<.0021,'后视镜或路书 UV 范围错误')
        mirrors.append([round(float(t),5)for t in [*((q.max(0)+q.min(0))*.5),width,height]])
    # 校对双表针按逆时针数学约定取负角，确保原点、零位、满刻度方向无误。
    normal=np.cross(X,unit(Z+Y*.185))
    dial=EYE[i]+V(0,.655,-.305)
    dial+=normal*((.042 if i in(0,2,3)else .055 if i in(1,4)else .026)+.012)
    if i==5:dial+=Z*.083
    xs=[(0,.115),(-.132,.132),(-.093,.093),(0,.115),(-.132,.132),(-.143,.143)]
    centers=[]
    for j,tag in enumerate([29,30]):
        cp=dial+X*xs[i][j]
        pts=xyz[tags==tag]
        require(len(pts)>=12,'表针缺失')
        delta=pts-cp
        q=delta@(unit(X+unit(Z+Y*.185)))
        require(.023<-min(q)<.068 and abs(max(q)-.011)<.00002,'表针锚点不一致')
        require(np.abs(delta@normal).max()<.0022,'表针法线不一致')
        centers.append(cp.round(6).tolist())
    return dict(name=spec.title+' '+spec.grade,vertices=nv,triangles=ni//3,bytes=len(raw),
                ao_p05=round(float(threshold),3),steering=o.round(6).tolist(),
                speed=centers[0],rpm=centers[1],panels=mirrors,batches=(counts//3).tolist())

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--preview',action='store_true')
    p.add_argument('--data',type=Path,default=ROOT/'data')
    a=p.parse_args()
    for i in range(6):
        result=check(a.data/f'gt31-{i}.bin',i,preview=a.preview)
        print(json.dumps(result,ensure_ascii=False))

if __name__=='__main__':main()
