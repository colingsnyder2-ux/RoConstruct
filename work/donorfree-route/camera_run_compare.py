from PIL import Image, ImageChops, ImageEnhance
from collections import Counter

a = Image.open('auto/camera_run_orig.png').convert('RGB')
b = Image.open('auto/camera_run_ours.png').convert('RGB')
print('sizes', a.size, b.size)
d = ImageChops.difference(a, b)
print('full diff bbox', d.getbbox(), 'extrema', d.getextrema())
box = (700, 240, 976, 638)
for name, im in (('orig', a), ('ours', b)):
    crop = im.crop(box)
    print(name, 'top colors', Counter(crop.getdata()).most_common(12))
    ImageEnhance.Contrast(crop).enhance(3).resize((crop.width * 3, crop.height * 3)).save('auto/camera_run_%s_crop.png' % name)
dr = ImageChops.difference(a.crop(box), b.crop(box))
print('crop diff bbox', dr.getbbox(), 'extrema', dr.getextrema())
ImageEnhance.Contrast(dr).enhance(20).resize((dr.width * 3, dr.height * 3)).save('auto/camera_run_crop_diff.png')
