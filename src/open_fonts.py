"""为早期图集和自绘车贴选用仓库内的开放字体，所有字面名均为样式键。"""
from pathlib import Path
from PIL import ImageFont

FONTS = Path(__file__).resolve().parents[1] / 'art/fonts31'
def font_path(name):
    key = Path(name).stem.lower()
    family = {
        'msyh': 'NotoSansCJKsc-Regular.otf',
        'msyhbd': 'NotoSansCJKsc-Bold.otf',
        'simkai': 'NotoSansCJKsc-Bold.otf',
        'simhei': 'NotoSansCJKsc-Bold.otf',
        'impact': 'BarlowCondensed-ExtraBold.ttf',
        'arial': 'Barlow-Medium.ttf',
        'arialbi': 'Barlow-ExtraBoldItalic.ttf',
        'arialbd': 'Barlow-Bold.ttf',
    }
    return str(FONTS / family[key])

def face(name, size):
    return ImageFont.truetype(font_path(name), size)
