# System identification with recursive least squares

Identifying the parameters of a discrete FIR system of order 3,

yₖ = b₀uₖ + b₁uₖ₋₁ + b₂uₖ₋₂ + b₃uₖ₋₃ + zₖ,

from 20,000 noisy input/output samples (uₖ ~ U(0,1), zₖ ~ N(0, 0.5²)) with **recursive least squares (RLS)**.

1. **Stationary system:** RLS converges to the true parameters.
2. **Time-varying system:** one parameter changes over time. Plain RLS cannot follow it, because it weighs old and new data equally. Adding a **forgetting factor λ** fixes that. A grid search over λ found the optimum **λ = 0.978** (memory of about 45 samples).

| Method | λ | MSE |
|---|---|---|
| RLS without forgetting | 1 | 3.94 |
| RLS with forgetting | 0.978 | 0.21 |

Pair project. Co-author names and all student ID numbers were removed from the report for privacy.

## Files

- `main.tex`: LaTeX source of the report
- `*.png`: figures: simulated signals, estimates, MSE(λ), estimation error
- `report.pdf`: compiled report (Polish)

## How to run

```bash
tectonic main.tex   # or pdflatex
```
