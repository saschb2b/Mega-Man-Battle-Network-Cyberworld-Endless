"""Pack a silent local video loop for the TV in Lan's house."""
import argparse
from pathlib import Path
import subprocess

from PIL import Image


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('video', type=Path)
    parser.add_argument('data_dir', type=Path, help='game data folder containing settings.ini')
    parser.add_argument('--start', type=float, default=0, help='start time in seconds')
    parser.add_argument('--duration', type=float, help='seconds to keep (default: to the end)')
    args = parser.parse_args()
    if args.start < 0 or (args.duration is not None and args.duration <= 0):
        parser.error('use a nonnegative start and a positive duration')
    limit = [] if args.duration is None else ['-t', str(args.duration)]
    raw = subprocess.check_output([
        'ffmpeg', '-v', 'error', '-ss', str(args.start), '-i', str(args.video.resolve()),
        '-an', *limit, '-vf', 'fps=12,scale=32:18:flags=lanczos',
        '-pix_fmt', 'rgb24', '-f', 'rawvideo', '-'])
    frames = len(raw) // (32 * 18 * 3)
    if not frames:
        parser.error('no frames in the selected interval')
    strip = Image.frombytes('RGB', (32, 18 * frames), raw).quantize(256)
    output = args.data_dir / 'house-tv.dat'
    output.write_bytes(b'CTV2' + frames.to_bytes(4, 'little') +
                       bytes(strip.getpalette()).ljust(768, b'\0') + strip.tobytes())
    print(f'{output} ({frames} frames, {output.stat().st_size} bytes)')


if __name__ == '__main__':
    main()
