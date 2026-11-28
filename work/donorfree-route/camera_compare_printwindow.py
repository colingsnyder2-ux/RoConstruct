"""Compare stable PrintWindow camera screenshots of candidate variants."""
from pathlib import Path

from PIL import Image, ImageChops, ImageStat

H = Path(__file__).resolve().parent / 'auto'
LABELS = ('orig', 'max2', 'vt', 'ir', 'ir2', 'ir5', 'ir5z', 'ir6')


def stats(a, b, box=None):
    x = a.crop(box) if box else a
    y = b.crop(box) if box else b
    d = ImageChops.difference(x, y)
    px = list(d.getdata())
    return {
        'bbox': d.getbbox(),
        'changed': sum(any(p) for p in px),
        'total': len(px),
        'mean': round(sum(ImageStat.Stat(d).mean) / 3, 3),
        'max': max(d.getextrema()[i][1] for i in range(3)),
    }


for phase in ('gui', 'run'):
    paths = {k: H / ('camera_%s_pw_%s.png' % (phase, k)) for k in LABELS}
    present = [k for k, p in paths.items() if p.exists()]
    if len(present) < 2:
        print(phase, 'missing captures:', [k for k, p in paths.items() if not p.exists()])
        continue
    images = {k: Image.open(paths[k]).convert('RGB') for k in present}
    print('\n===', phase, '===', {k: images[k].size for k in present})
    base = images['orig']
    W, Hh = base.size
    regions = {
        'full': (0, 0, W, Hh),
        'viewport': (0, 0, W, Hh - 28),
        'bottom_right_200': (W - 200, Hh - 200, W, Hh - 28),
        'bottom_right_320': (W - 320, Hh - 260, W, Hh - 28),
        'status_bar': (0, Hh - 28, W, Hh),
    }
    for label in present:
        if label == 'orig':
            continue
        im = images[label]
        print(' ', label, 'vs orig', 'sizes', base.size, im.size)
        if im.size != base.size:
            continue
        for name, box in regions.items():
            print('   ', name, stats(base, im, box))
