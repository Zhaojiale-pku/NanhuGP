"""驰境字形图集。字体许可证见 licenses/OFL-*.txt。中英文按同一基线排版。"""
from pathlib import Path
import re,struct
from PIL import Image, ImageFont, ImageDraw
root=Path(__file__).resolve().parents[1]
fonts=root/'art/fonts31'
def make(out=None):
    src=root/'src'
    retail=out is not None
    inputs=[p for p in src.glob('*.h') if re.search(r'(31|32|33|34)' if retail else '31',p.name)
            and not p.name.startswith(('test','balance','venues','probe','guard','fleet','smoke','pilot','ground','bloom','bake'))]+[src/'main.cpp',src/'product.h']
    text=''.join(p.read_text('utf-8-sig') for p in inputs)
    text=''.join(re.findall(r'"([^"\r\n]*)"',text))
    # 保留完整汉字，标点与基本拉丁字符。程序自绘方向标和按键轮廓。
    han=sorted(set(re.findall(r'[\u3400-\u9fff\u3000-\u303f\uff00-\uffef]',text)) | set('〈〉「」！？：，。／〔〕（）《》×—·…“”…左右上下空格加速刹车返回确认转向关闭开启退出比赛准备加载正在载入资源启动检查赛道迁'))
    latin=''.join(map(chr,range(32,127)))+'±º°·×–—…©'
    sheet=Image.new('L',(4096,4096));pen=ImageDraw.Draw(sheet)
    cursor=[5,5,0];entries=[]
    def layout(typ,path,size,chars):
        ft=ImageFont.truetype(str(fonts/path),size)
        for c in chars:
            l,t,r,b=ft.getbbox(c,anchor='ls')
            x,y,h=cursor;w=r-l+4;dh=b-t+4
            if x+w>4092:x=5;y+=h+8;h=0
            if y+dh>=4092:raise ValueError(f'Atlas full {typ}: {c} total {len(han)}')
            pen.text((x-l+2,y-t+2),c,255,ft,anchor='ls')
            entries.append(struct.pack('<II5Hhhf',typ,ord(c),x,y,w,dh,size,l-2,t-2,ft.getlength(c)))
            cursor[:]=[x+w+8,y,max(h,dh)]
    layout(0,'Barlow-SemiBold.ttf',78,latin)
    layout(1,'Barlow-ExtraBoldItalic.ttf',82,latin)
    layout(2,'BarlowCondensed-ExtraBold.ttf',96,latin)
    layout(3,'BarlowCondensed-BlackItalic.ttf',116,latin)
    layout(4,'NotoSansCJKsc-Bold.otf',72 if len(han)<1120 else 62 if len(han)<1620 else 54,han)
    layout(5,'NotoSansCJKsc-Regular.otf',46 if len(han)<1120 else 40 if len(han)<1620 else 34,han)
    p=Path(out) if retail else root/'data/ink31.bin'
    part=p.with_suffix('.partial')
    with part.open('wb')as f:
        f.write(struct.pack('<4sI',b'UI31',len(entries)));f.write(b''.join(entries));f.write(sheet.tobytes())
    part.replace(p)
    print('UI31',len(entries),'glyphs',len(han),'han, height',cursor[1]+cursor[2])
if __name__=='__main__':make()
