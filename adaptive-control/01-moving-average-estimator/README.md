# Moving-average estimator for a drifting signal

How well does a sliding-window mean (estimation with *radical forgetting*: the mean of the last H samples) track a signal that changes over time?

- True signal: a linear ramp X*ₖ = 0.01·k, N = 1000 samples.
- Noise: triangular distribution with zero mean and variance σ².
- Questions: how MSE depends on the window length H, how it depends on σ², and how the optimal H changes with noise.

**Findings:** a short window lets noise through, and a long one lags behind the ramp, so the optimal H grows with noise variance. At the optimal window, MSE drops about 9 times for σ² = 0.05 and about 28 times for σ² = 2 compared with no filtering.

Pair project. Co-author names and all student ID numbers were removed from the report for privacy.

## Files

- `projekt1_grupaG.py`: simulation, MSE analysis and plots
- `report.pdf`: report (Polish)

## How to run

```bash
pip install numpy matplotlib
python projekt1_grupaG.py   # figures are saved to figures/
```
