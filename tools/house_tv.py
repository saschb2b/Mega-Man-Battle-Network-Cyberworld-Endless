"""Pack three seconds of a local video for the TV in Lan's house."""
import argparse
from pathlib import Path
import subprocess

from PIL import Image


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('video', type=Path)
    parser.add_argument('data_dir', type=Path, help='game data folder containing settings.ini')
    parser.add_argument('--start', type=float, default=0, help='start time in seconds')
    args = parser.parse_args()
    # Resize at display aspect first. The slant comes from the game.
    raw = subprocess.check_output([
        'ffmpeg', '-v', 'error', '-ss', str(args.start), '-i', str(args.video.resolve()),
        '-an', '-vf', 'fps=12,scale=32:18:flags=lanczos', '-frames:v', '36',
        '-pix_fmt', 'rgb24', '-f', 'rawvideo', '-'])
    if len(raw) != 36 * 32 * 18 * 3:
        parser.error('choose a start with at least three seconds of video left')
    strip = Image.frombytes('RGB', (32, 18 * 36), raw).quantize(256)
    output = args.data_dir / 'house-tv.dat'
    output.write_bytes(b'CTV1' + bytes(strip.getpalette()).ljust(768, b'\0') + strip.tobytes())
    print(output)


if __name__ == '__main__':
    main()
