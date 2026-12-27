"""把实机诊断抓取的 RGB 帧转成仓库预览。使用 build.py 的同一套 Pillow 依赖。"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
FRAMES = ROOT / '.stage33/evidence'
IMAGES = ROOT / 'docs/images'
SHOTS = {
    'home': 'gp-circuit', 'handbook': 'gp-guide', 'chapters': 'gp-chapters',
    'campus': 'take-lights-live', 'train': 'a-road0', 'rally': 'rally3-3',
    'aquarium': 'take-coast-live', 'ghost': 'g103-near', 's8': 'd-studio20',
    'dust': 'rally-clip2', 'route': '05-map', 'rotor': 'take-rotor-front',
    'cliff': 'take-cliff-1090', 'garage': 'rally-back4', 'start': 'take-sky-front',
    'artnight': 'take-lights-line', 'route-end': 'take-sky-result',
}


def main():
    for filename in SHOTS.values():
        frame = FRAMES / (filename + '.ppm')
        if not frame.is_file():
            raise FileNotFoundError('请先完成实机诊断，缺少 ' + frame.name)
    IMAGES.mkdir(exist_ok=True, parents=True)
    for name, source in SHOTS.items():
        with Image.open(FRAMES / (source + '.ppm')) as frame:
            if frame.size != (1600, 900) or frame.mode != 'RGB':
                raise ValueError('实机画幅异常 ' + source)
            frame.thumbnail((1280, 720), Image.Resampling.LANCZOS)
            frame.save(IMAGES / (name + '.jpg'), quality=93, subsampling=0, optimize=True)
    print('实机截图', len(SHOTS))


if __name__ == '__main__':
    main()
