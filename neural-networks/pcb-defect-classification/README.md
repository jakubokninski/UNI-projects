# PCB defect classification with a CNN

A convolutional neural network that recognises the type of defect on a small crop of a printed circuit board photo. The 6 classes are: missing hole, mouse bite, open circuit, short, spur and spurious copper.

- **Data:** 693 board photos with 2,953 annotated defects, cropped into patches. The data passed consistency checks.
- **Split:** 70/15/15 **by source photo** (2,064 / 442 / 447 patches), so no board appears in both training and test sets. This prevents data leakage.
- **Baseline CNN** (TensorFlow/Keras): **83.0% test accuracy**, 84.6% macro precision and 82.8% macro recall.
- **Error analysis:** missing holes are recognised perfectly, while shorts and spurious copper reach over 90%. Most errors come from one pair of look-alike classes: *mouse bite* is confused with *open circuit*. *Spur* is most often confused with *short*.

Pair project; I built the data pipeline and the model. Co-author names and all student ID numbers were removed from the report for privacy.

## Files

- `report.pdf`: full stage-1 report with code listings (Polish)
- `notatka_etap1_6_klas.tex, summary-note.pdf`: short summary note and its LaTeX source
- `*.png`: class examples, patch-size choice, learning curves, confusion matrix, per-class accuracy
