#!/usr/bin/env python3
"""Morph one image into another with the FFT (Cooley & Tukey, 1965).

    pip install numpy
    python3 fft_morph.py                     # built-in X morphs into O
    python3 fft_morph.py cat.png dog.png     # your own images (needs pillow)

Three acts:

  1. THE RACE — the naive Fourier transform (O(n²)) vs the FFT
     (O(n log n)) on the same data: same answer, wildly different cost.
  2. THE CROSSFADE — interpolate the two images' *spectra* linearly and
     watch a mere crossfade come out. That is a THEOREM appearing before
     your eyes: the Fourier transform is linear, so mixing spectra IS
     mixing pixels. ("Pixel interpolation", seen from frequency space.)
  3. THE MORPH — interpolate magnitude and phase SEPARATELY and the
     images genuinely melt into each other: the ghostly dissolve used
     (with refinements) in audio cross-synthesis and texture morphing.

Frames are animated in the terminal (ASCII) and written to
morph_frames/*.pgm — a bare-bones image format any viewer opens.
"""

import os
import sys
import time

import numpy as np

SIZE = 96          # image side; keep it a power-of-2-ish small number
FRAMES = 13        # morph steps


# ------------------------------------------------- act 1: DFT vs FFT race

def naive_dft(signal):
    """The Fourier transform exactly as defined: for each of n output
    frequencies, a weighted sum over all n input samples — n·n work."""
    n = len(signal)
    k = np.arange(n)
    out = np.empty(n, dtype=complex)
    for f in range(n):                       # n frequencies...
        out[f] = (signal * np.exp(-2j * np.pi * f * k / n)).sum()  # ...n terms
    return out


def race():
    n = 4096
    signal = np.random.rand(n)
    t0 = time.perf_counter(); slow = naive_dft(signal)
    t1 = time.perf_counter(); fast = np.fft.fft(signal)
    t2 = time.perf_counter()
    assert np.allclose(slow, fast), "same transform, same answer"
    print(f"Fourier transform of {n:,} samples:")
    print(f"  by the definition (n²):      {t1-t0:8.3f} s")
    print(f"  by Cooley-Tukey (n log n):   {t2-t1:8.6f} s"
          f"   — {(t1-t0)/(t2-t1):,.0f}x faster, identical result")
    print("  (your phone does the fast one thousands of times per second:")
    print("   every JPEG, MP3, video call and WiFi packet rides on it)\n")


# --------------------------------------------------------- test images

def disk(cx, cy, r, size=SIZE):
    y, x = np.mgrid[0:size, 0:size]
    return ((x - cx) ** 2 + (y - cy) ** 2 <= r * r).astype(float)


def letter_X(size=SIZE):
    y, x = np.mgrid[0:size, 0:size]
    m = size * 0.18
    d1 = np.abs(x - y)                    # main diagonal
    d2 = np.abs(x + y - (size - 1))       # anti-diagonal
    img = ((d1 < size * 0.09) | (d2 < size * 0.09)).astype(float)
    img[(x < m) | (x >= size - m) | (y < m) | (y >= size - m)] = 0
    return img


def letter_O(size=SIZE):
    c = (size - 1) / 2
    return disk(c, c, size * 0.33) - disk(c, c, size * 0.19)


def load_image(path, size=SIZE):
    from PIL import Image                 # only needed for your own files
    img = Image.open(path).convert("L").resize((size, size))
    return np.asarray(img, dtype=float) / 255.0


# ------------------------------------------------------------ rendering

ASCII = " .:-=+*#%@"

def to_ascii(img, cols=48):
    """Downsample to a small grid and map brightness to characters.
    Rows are halved because terminal characters are ~twice as tall as wide."""
    step = img.shape[0] // cols
    small = img[: cols * step, : cols * step]
    small = small.reshape(cols, step, cols, step).mean(axis=(1, 3))
    small = small[::2]                                   # fix aspect ratio
    lo, hi = small.min(), small.max()
    norm = (small - lo) / (hi - lo + 1e-12)
    idx = (norm * (len(ASCII) - 1)).round().astype(int)
    return "\n".join("".join(ASCII[i] for i in row) for row in idx)


def write_pgm(img, path):
    """PGM 'P5': a 3-line header then raw bytes. The whole file format."""
    data = np.clip(img, 0, 1)
    data = (data * 255).astype(np.uint8)
    with open(path, "wb") as f:
        f.write(f"P5\n{data.shape[1]} {data.shape[0]}\n255\n".encode())
        f.write(data.tobytes())


def animate(frames, title):
    print(f"--- {title} ---")
    for img in frames:
        art = to_ascii(img)
        print(art)
        print(title.ljust(48))
        time.sleep(0.15)
        # move the cursor back up to overwrite the previous frame
        print(f"\033[{art.count(chr(10)) + 3}A", end="")
    print("\n" * (to_ascii(frames[-1]).count("\n") + 3), end="")


# ------------------------------------------------------- acts 2 and 3

def crossfade(A, B, t):
    """Linear mix of the SPECTRA... which, because the Fourier transform
    is linear, is provably identical to a plain pixel crossfade."""
    F = (1 - t) * np.fft.fft2(A) + t * np.fft.fft2(B)
    return np.fft.ifft2(F).real


def spectral_morph(A, B, t):
    """Interpolate magnitude and phase separately — NOT a linear
    operation, so this one escapes the crossfade and truly morphs."""
    FA, FB = np.fft.fft2(A), np.fft.fft2(B)
    mag = (1 - t) * np.abs(FA) + t * np.abs(FB)
    # phases are angles: interpolate along the shorter way around
    pa, pb = np.angle(FA), np.angle(FB)
    delta = np.angle(np.exp(1j * (pb - pa)))        # wrapped difference
    phase = pa + t * delta
    return np.fft.ifft2(mag * np.exp(1j * phase)).real


if __name__ == "__main__":
    race()

    if len(sys.argv) == 3:
        A, B = load_image(sys.argv[1]), load_image(sys.argv[2])
        names = (os.path.basename(sys.argv[1]), os.path.basename(sys.argv[2]))
    else:
        A, B = letter_X(), letter_O()
        names = ("X", "O")

    ts = np.linspace(0, 1, FRAMES)
    fades = [crossfade(A, B, t) for t in ts]
    morphs = [spectral_morph(A, B, t) for t in ts]

    # sanity check of the theorem: spectra mixing == pixel mixing
    assert np.allclose(fades[6], (1 - ts[6]) * A + ts[6] * B)

    animate(fades, f"act 2: spectra mixed linearly = plain {names[0]}->{names[1]} crossfade")
    animate(morphs, "act 3: magnitude+phase morph — the shapes actually melt")

    outdir = "morph_frames"
    os.makedirs(outdir, exist_ok=True)
    for i, (f_img, m_img) in enumerate(zip(fades, morphs)):
        write_pgm(f_img, f"{outdir}/crossfade_{i:02d}.pgm")
        write_pgm(m_img, f"{outdir}/morph_{i:02d}.pgm")
    print(f"wrote {2 * FRAMES} frames to {outdir}/ (open the .pgm files in any viewer)")
    print("\nThings to try: morph two photos of faces (pass two image files);")
    print("zero out all but the lowest 5% of frequencies before inverting")
    print("(np.fft.fftshift + a small centered mask) — congratulations, you")
    print("just invented blur, and 90% of JPEG compression.")
