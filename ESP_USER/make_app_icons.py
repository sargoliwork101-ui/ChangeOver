#!/usr/bin/env python3
"""Optimize the approved artwork and export PNG app icons (requires Pillow 12.0.0)."""
import argparse
from pathlib import Path
from PIL import Image
ROOT = Path(__file__).resolve().parent
SIZES = (32, 180, 192, 512)
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent / 'deliverables/changeover-battery-icon.png')
    args = parser.parse_args()
    source = Image.open(args.source).convert('RGB')
    # Preserve the selected silhouettes while removing background artifacts and color noise.
    pixels = []
    for red, green, blue in source.getdata():
        if green > 100 and green > red * 1.5 and green > blue * 1.1:
            pixels.append((29, 230, 181))
        elif red > 150 and green > 85 and blue < 125 and red > green * 1.1:
            pixels.append((255, 185, 43))
        else:
            pixels.append((3, 17, 49))
    cleaned = Image.new('RGB', source.size)
    cleaned.putdata(pixels)
    output = ROOT / 'assets'
    output.mkdir(exist_ok=True)
    total = 0
    for size in SIZES:
        image = cleaned.resize((size, size), Image.Resampling.LANCZOS)
        image = image.quantize(colors=32, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        target = output / f'app-icon-{size}.png'
        image.save(target, format='PNG', optimize=True)
        data = target.read_bytes()
        total += len(data)
        print(f'{target.name}: {len(data)} bytes')
    print(f'Total exported PNG payload: {total} bytes')
if __name__ == '__main__':
    main()
