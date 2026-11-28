from PIL import Image, ImageChops, ImageEnhance
from collections import Counter
from pathlib import Path

a = Image.open('auto/camera_gui_orig.png').convert('RGB')
b = Image.open('auto/camera_gui_ours.png').convert('RGB')
box = (700, 240, 976, 638)
for name, im in (('orig', a), ('ours', b)):
    crop = im.crop(box)
    print(name, 'top colors', Counter(crop.getdata()).most_common(12))
    # upscale and boost contrast for manual viewing if needed
    ImageEnhance.Contrast(crop).enhance(3).resize((crop.width * 3, crop.height * 3)).save('auto/camera_gui_%s_crop.png' % name)
d = ImageChops.difference(a.crop(box), b.crop(box))
print('crop diff bbox', d.getbbox(), 'max', max(d.getextrema()[i][1] for i in range(3)))
ImageEnhance.Contrast(d).enhance(20).resize((d.width * 3, d.height * 3)).save('auto/camera_gui_crop_diff.png')
