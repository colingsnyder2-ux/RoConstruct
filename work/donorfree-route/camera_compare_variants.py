"""Compare camera screenshots of candidate variants against the frozen original."""
from pathlib import Path

from PIL import Image, ImageChops, ImageStat

H = Path(__file__).resolve().parent / 'auto'
REGIONS = {
    'right_palette': (700, 200, 976, 560),
    'bottom_right': (700, 400, 976, 638),
    'status_bar': (0, 610, 976, 638),
}


def changed_bbox(a, b):
    d = ImageChops.difference(a, b)
    return d.getbbox()


def compare(label, orig, other):
    a = Image.open(H / orig).convert('RGB')
    b = Image.open(H / other).convert('RGB')
    d = ImageChops.difference(a, b)
    print(label, 'sizes', a.size, b.size, 'full bbox', d.getbbox(),
          'mean=%.3f' % (sum(ImageStat.Stat(d).mean) / 3))
    if a.size != b.size:
        return
    hist = []
    for y in range(0, a.height, 32):
        row = ImageChops.difference(a.crop((0, y, a.width, min(y + 32, a.height))),
                                    b.crop((0, y, a.width, min(y + 32, a.height))))
        changed = sum(1 for p in row.getdata() if any(p))
        if changed:
            hist.append((y, changed))
    print('  changed rows', hist[:20], '...', hist[-10:])
    for name, box in REGIONS.items():
        if box[0] >= a.width or box[1] >= a.height:
            continue
        crop = ImageChops.difference(a.crop(box), b.crop(box))
        pixels = list(crop.getdata())
        changed = sum(any(p) for p in pixels)
        maxv = max(crop.getextrema()[i][1] for i in range(3))
        print(' ', name, 'bbox=', crop.getbbox(), 'changed=', changed,
              '/', len(pixels), 'max=', maxv,
              'mean=%.3f' % (sum(ImageStat.Stat(crop).mean) / 3))


compare('max2 File->New', 'camera_gui_orig.png', 'camera_gui_max2.png')
compare('max2 Run', 'camera_run_orig.png', 'camera_run_max2.png')
