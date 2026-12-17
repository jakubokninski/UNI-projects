# Interpolation and image scaling

1. **Function interpolation:** reconstructing `sin(x)`, `sin(1/x)` and `sign(sin(8x))` from a few samples with three kernels: nearest neighbour, linear and sinc. The error is measured with MSE.
2. **Image scaling:** downscaling with an averaging kernel and upscaling with 2D interpolation, then comparing the result with the original.

**Findings:** sinc interpolation keeps more detail but can cause ringing. Linear interpolation is a good compromise. Nearest neighbour produces a staircase effect.

## Files

- `interpf.py`: 1D interpolation with the three kernels
- `scaling2.py`: image downscaling and upscaling
- `report.pdf`: report (Polish)

## How to run

```bash
pip install numpy matplotlib scikit-learn pillow
python interpf.py
python scaling2.py
```

## Notes

`scaling2.py` reads a greyscale test image `sample.png`. The original photo is not included, so put any PNG under that name.
