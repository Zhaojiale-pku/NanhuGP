"""四轮总成。旋转件和转向节有独立顶点组，所有字体、徽章留白。"""
from fleet31_geom import *

def wheels(b):
    car=b.car
    i=b.design
    for j in range(4):
        k=(1,-1,-1,1)[j]
        ctr=car.center(j);out=X*k
        front=(j>=2)
        r=car.tire;rim=car.rim;tw=car.tw if front else car.rw
        h=tw*.5
        def v(x,y,z):
            return ctr+V(k*x,y,z)
        def at(x,d,a):
            return v(x,d*cos(a),d*sin(a))
        def lat(m,profile,n=68):b.lathe(m,ctr,out,profile,n)
        def hub(m,x,d,q,n=28,**args):b.cyl(m,v(x,0,0),out,d,q,n,**args)
        b.section('01 · 胎体与胎纹',2+2*j)
        # 轮辋护唇，圆弧胎肩。每道主沟槽有单独底部。
        a=[(-h*.86,rim-.013),(-h*.946,rim+.007),(-h*.99,rim+.022),
           (-h,r-(r-rim)*.48),(-h*.98,r-.022),(-h*.933,r-.014),(-h*.875,r-.0055),(-h*.83,r-.002)]
        bands=[-.58,-.18,.18,.58]if i!=5 else [-.31,.31]
        for g in bands:
            a+= [(h*g-.007,r-.002*g*g),(h*g-.004,r-.008),(h*g+.004,r-.008),(h*g+.007,r-.002*g*g)]
        a+=[(-x,y) for x,y in a[7::-1]]
        lat('胎侧',a,96)
        # 模压凸筋、同心胎侧保护圈和磨损位置短标线。
        for q in [rim+.0145,rim+.0195,r-.033]:
            x=np.interp(q,[rim+.007,rim+.022,r-(r-rim)*.48,r-.022],[h*.946,h*.99,h,h*.98])
            lat('胎肩',[(x-.0008,q+.0016),(x+.001,q+.00065),(x+.001,q-.0008),(x-.0008,q-.0014)],80)
        for g in bands:
            lat('切痕',[(g*h-.004,r-.0076),(g*h+.004,r-.0076)],86)
        # 排水斜槽沿胎肩延伸。交错纹与轻型跑车、越野规格区分。
        count=[43,46,38,42,35,32][i]
        for side in (-1,1):
            for q in range(count):
                angle=tau*(q+.30*side*(q%2))/count
                start=.42 if i!=4 else .14
                w=.015 if i==4 else .008 if i!=5 else .003
                seq=[(h*start,0,r+.00036),(h*.741,.037,r-.00055),(h*.836,.038,r-.00144),
                     (h*.909,.049,r-.0097),(h*.968,.06,r-.0184),(h*.99,.067,r-.027)]
                layer=A([[at(side*x,d,angle+t*k+f*w)for x,t,d in seq]for f in [-1,1]])
                b.grid('切痕',layer,layer-ctr,flat=True)
                if side==1 and q%2==0:
                    pts=[at(h+.00038,d,angle+o)for o,d in [(-.012,r-.036),(.012,r-.036),(.007,r-.044),(-.006,r-.044)]]
                    b.mesh('胎肩',pts,[(0,1,2,3)],np.tile(out,(4,1)))
        b.section('02 · 锻造轮辋',2+2*j)
        face=h-.011
        lat('轮辐暗',[(-h*.90,rim+.004),(face+.005,rim+.001),(face+.005,rim-.010),
                    (face-.009,rim-.017),(-h*.79,rim-.017),(-h*.87,rim-.009),(-h*.90,rim+.004)])
        lat('拉丝银' if i!=5 else '钛灰',
            [(face-.006,rim+.005),(face+.002,rim+.006),(face+.006,rim+.003),(face+.006,rim-.006),
             (face+.002,rim-.011),(face-.012,rim-.013)],88)
        lat('镜铬' if i in(0,2,4) else '钢灰',[(face+.0062,rim+.002),(face+.0062,rim-.0013)],86)
        # 制动盘是完整的两片式结构，钟形盘帽和六角紧固件独立。
        disc=(rim-.052 if front else rim-.061)
        diskx=face-.090
        b.section('03 · 浮动盘与制动器',2+2*j)
        lat('制动盘',[(diskx-.025,disc*.56),(diskx-.025,disc),(diskx-.002,disc),
                  (diskx,disc-.002),(diskx,disc*.576),(diskx-.004,disc*.56),(diskx-.025,disc*.56)])
        lip=disc*.58
        for rr in [lip+.011,disc-.014,disc-.025]:
            lat('盘纹',[(diskx+.00029,rr+.00046),(diskx+.00029,rr-.00046)])
        hub('钛灰',diskx+.001,lip,.047)
        hub('钢灰',diskx+.015,lip*.75,.046)
        hub('轮辐暗',diskx+.026,.044,.048)
        count=15 if i!=2 else 12
        for slot in range(count):
            phi=slot*tau/count
            for l in range(4):
                d=mix(lip+.014,disc-.008,l/3)
                a=phi+k*(.076*l+.018)
                hole=at(diskx+.0006,d,a)
                t=arc(7)
                pts=hole+V(0,.00258*cos(t),.00258*sin(t))
                b.disk('孔洞',pts,out)
            if slot%2==0:
                b.cyl('拉丝银',at(diskx+.026,lip*.886,phi),out,.005,.0045,6,flat=True)
        # 卡钳位于轮辐内侧，与车轮共用转向轴而不随车轮滚动。
        b.section('浮动卡钳',3+2*j)
        cc='卡钳红' if i in(0,2,4) else '卡钳金' if i in(1,5) else '轮辐暗'
        ang=pi-.135 if front else .154
        middle=diskx+.035
        def cal(x,r,a):return at(x,r,ang+a)
        outline=roundpoly([(-.591,disc-.028),(-.557,disc+.007),(-.354,disc+.023),
                      (.317,disc+.023),(.51,disc+.017),(.59,disc-.021),(.46,disc-.034),
                      (.315,disc-.043),(-.375,disc-.043)],.018,2)
        for x,sc,depth,m in [(middle-.016,1.025,.065,'钛灰'),(middle,1,.032,cc)]:
            P=cal(x,disc+(outline[:,1]-disc)*sc,outline[:,0]*sc)
            b.prism(m,P,out,depth,.004)
        for ll in (-.319,.0,.319):
            b.cyl(cc,cal(middle-.020,disc-.019,ll),out,.022,.051,12)
            b.cyl('黑塑',cal(middle+.009,disc-.010,ll),out,.004,.0023,8)
        for aa in [-.461,.47]:
            b.cyl('钢灰',cal(middle+.003,disc,aa),out,.006,.005,6,flat=True)
        # 钳体的两道白色磨砂条，无任何厂标。
        for radius in [disc+.005,disc+.012]:
            a=np.linspace(-.257,.257,10)
            b.grid('象牙白',[cal(middle+.002,radius+t,a)for t in [-.0012,.0012]],out)
        b.section('04 · 辐条与中心锁',2+2*j)
        # 辐条截面沿半径方向变化，中心收凹，根部和外缘均倒角。
        a0=face-.032
        def spoke(phi,lengths,offsets,widths,mat,contrast,lean=.012):
            data=A(lengths)
            d=np.linspace(data[0],data[-1],9)
            half=np.interp(d,data,widths)
            twist=np.interp(d,data,offsets)
            w=sat((d-.037)/(rim-.042))
            middle=a0+(.024+lean)*sin(pi*w*.814)+.004*w
            sections=[]
            profile=[(-.745,.003),(-.934,.001),(-1,-.005),(-.755,-.022),
                     (.765,-.022),(1,-.005),(.937,.001),(.78,.003)]
            for f,off in profile:sections.append(at(middle+off,d,phi+(twist+f*half)/d))
            xyz=A(sections)
            # 两道刨切面对光泽有不同法线。
            b.grid(contrast,xyz,wrap=True)
            b.grid(mat,[xyz[-1]+out*.00052,xyz[0]+out*.00052],out)
            b.disk(contrast,xyz[:,0,:],-(Y*cos(phi)+Z*sin(phi)))
            b.disk(contrast,xyz[:,-1,:],Y*cos(phi)+Z*sin(phi))
        number=getattr(car,'number',None)
        # 经典车沿用制动和轮胎的实体细节，轮圈按各车的年代和辐条截面分别放样。
        count={16:6,29:12,30:16,31:5,32:16,18:10,15:8,9:5,2:8,1:6,3:5,7:5}.get(number,[5,8,8,5,6,10][i])
        outer=rim-.006
        for l in range(count):
            ang=tau*l/count+pi*.5
            if number is not None:
                metal={16:'赛车金',29:'白轮',30:'赛车金',31:'白轮',32:'白轮',18:'赛车金',2:'钛灰',7:'车身黑',15:'白轮',1:'老银',9:'钻石切面',3:'老银'}[number]
                widths={16:[.024,.025,.026,.036],29:[.013,.012,.011,.017],30:[.010,.009,.009,.014],31:[.025,.025,.036,.055],32:[.014,.011,.009,.014],7:[.029,.044,.036,.021],9:[.023,.026,.027,.036],1:[.017,.016,.015,.022]}.get(number,[.021,.018,.018,.028])
                spoke(ang,[.042,.078,outer*.8,outer],[0,.001,.003,.001],widths,metal,metal,.010 if number not in (16,7) else -.001)
                if number in (16,7,29,30,15,31):
                    for n in range(3 if number==16 else 1):
                        a=ang+n*tau/count/3
                        b.cyl('拉丝银',at(face+.005,rim-.009,a),out,.0034,.004,7)
                if number==31:
                    b.cyl('钢灰',at(face+.006,.105,ang),out,.008,.006,20)
                    b.cyl('孔洞',at(face+.009,.105,ang),out,.006,.003,20)
            elif i==0:
                for direction in (-1,1):
                    spoke(ang,[.042,.084,.131,.177,outer],[direction*.007,direction*.011,direction*.019,direction*.030,direction*.047],
                          [.017,.014,.012,.016,.012],'钻石切面','钛灰')
            elif i==1:
                spoke(ang,[.041,.120,.185,outer],[.000,.013,.018,.004],[.016,.011,.014,.019],'拉丝银','轮辐暗')
                spoke(ang,[.115,.162,outer],[.013,.034,.057],[.007,.008,.012],'钛灰','轮辐暗')
            elif i==2:
                spoke(ang,[.043,.085,.148,outer],[-.003,.007,.001,-.004],[.021,.015,.013,.023],'香槟金','香槟金',.004)
                for d in [-.28,.28]:
                    b.cyl('镜铬',at(face+.005,rim-.006,ang+d),out,.0034,.0033,7)
            elif i==3:
                for direction in (-1,1):
                    spoke(ang,[.042,.097,.155,outer],[.003*direction,.021*direction,.061*direction-.026,.101*direction-.030],
                          [.019,.018,.009,.016],'轮辐暗' if direction<0 else '钻石切面','钛灰')
            elif i==4:
                spoke(ang,[.047,.12,.192,outer],[.004,.006,.018,.0],[.025,.023,.041,.053],'拉丝银','轮辐暗',.006)
                spoke(ang,[.112,.174,.218],[.006,.015,.004],[.008,.015,.018],'轮辐暗','钛灰',.009)
            else:
                spoke(ang,[.033,.066,.165,outer],[0,.014,.025,.019],[.009,.010,.008,.016],'钛灰','轮辐暗')
        if number in (16,29,30,31,32,7,9):
            lip='镜铬' if number in (16,7) else metal
            lat(lip,[(face-.012,rim-.011),(face+.007,rim-.012),(face+.008,rim+.007),(face+.003,rim+.010)],80)
            if number==16:
                lat('赛车金',[(face-.031,outer-.015),(face-.022,outer-.009),(face-.014,outer-.007)],76)
        if i==5 or number==9:
            hub('轮辐暗',a0,.052,.036)
            hub('钢灰',a0+.018,.039,.022)
            hub('卡钳红' if k>0 else '电蓝',a0+.033,.030,.025,12,flat=True)
            hub('消光',a0+.047,.019,.007)
            hub('钢灰',a0+.050,.013,.010,6,flat=True)
            lat('琥珀',[(face+.0063,rim-.006),(face+.0063,rim-.003)])
        else:
            hub('钛灰',a0-.002,.074,.027)
            hub('轮辐暗',a0+.013,.068,.010)
            hub('拉丝银',a0+.019,.035,.006)
            hub('消光',a0+.023,.031,.005)
            hub('钛灰',a0+.025,.024,.003)
            for l in range(5):
                a=l*tau/5+.276
                b.cyl('消光',at(a0+.022,.051,a),out,.012,.007,12)
                b.cyl('拉丝银',at(a0+.027,.051,a),out,.0084,.013,6,flat=True)
                b.cyl('钢灰',at(a0+.034,.051,a),out,.004,.002,6)
        if number is not None:
            from works_detail import tire_mark
            tire_mark(b,j,k,ctr,h,r,rim,number)
            if number in (7,2,3):
                lat('钻石切面',[(face-.017,rim-.013),(face+.004,rim-.012),(face+.007,rim-.009),(face+.005,rim+.006)],84)
            if number in (29,30,31,32,16,7):
                for q in range(24):
                    a=tau*q/24+.061
                    b.cyl('钛灰',at(face+.004,rim-.002,a),out,.0027,.0022,8)
            b.section('04 · 辐条与中心锁',2+2*j)
        stem=at(face,rim-.013,-1.727)
        b.cyl('胶条',stem,out,.0046,.021,9)
        b.cyl('钢灰',stem+out*.009,out,.0052,.0095,8)
    b.section('01 · 侧围')
