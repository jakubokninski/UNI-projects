# 2D convolution and demosaicing

Discrete 2D convolution with zero padding, applied to:

1. **Demosaicing:** rebuilding an RGB image from a Bayer mosaic with interpolation kernels and per-channel gain,
2. **Blurring:** box and Gaussian filters,
3. **Edge detection:** Sobel, Laplace, and in the extra tasks the Sobel magnitude, Prewitt and Scharr,
4. **Sharpening.**

## Files

- `jakoknconv.py`: filters and edge detection (uses `scipy.signal.convolve2d`)
- `JakubOkn_demozaika.py`: Bayer mosaic simulation and demosaicing (uses `scipy.ndimage`)
- `report.pdf`: report (Polish)

## How to run

```bash
pip install numpy scipy matplotlib scikit-image
python jakoknconv.py
python JakubOkn_demozaika.py
```

## Notes

`jakoknconv.py` uses the built-in scikit-image test image. `JakubOkn_demozaika.py` expects an RGB photo `caterpillar.jpg`, which is not included because it is a third-party photo. Any RGB image under that name works.
