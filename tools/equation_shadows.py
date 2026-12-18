#!/usr/bin/env python3
"""Regenerate the shared, nine-sliced window shadow (requires Pillow)."""

from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter

# Render at 2x so corners stay smooth at fractional desktop scales. The panel
# footprint matches the frame's 8/5/8/12 logical-pixel transparent margins.
scale = 2
size = 192
mask = Image.new('L', (size * scale, size * scale))
ImageDraw.Draw(mask).rounded_rectangle(
    (8 * scale, 8 * scale, (size - 9) * scale, (size - 10) * scale),
    radius=16 * scale,
    fill=125,
)
mask = mask.filter(ImageFilter.GaussianBlur(3 * scale))
image = Image.new('RGBA', mask.size)
image.putalpha(mask)
output = (
    Path(__file__).resolve().parents[1]
    / 'data/themes/common/images/equation_window_shadow.png'
)
image.save(output)
