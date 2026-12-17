# University projects

Coursework and mini-projects from my B.Eng. studies in **IT Automation Systems** (*Informatyczne Systemy Automatyki*), specialisation: Information Technology Applications, at **Wrocław University of Science and Technology**.

Each course has its own folder, and each project folder has a README with the goal, method, key results and how to run it. Reports are in Polish; code comments are mostly Polish too.

| Course | Projects | Main tools |
|---|---|---|
| [Data Structures](data-structures/) | array list and linked lists, priority queue, hash maps | C++ (OOP) |
| [Algorithm Design](algorithms/) | sorting algorithms, Bellman-Ford, tic-tac-toe with minimax | C++ |
| [Signals and Digital Images](signals-and-images/) | NumPy basics, interpolation and image scaling, convolution and demosaicing | Python, NumPy, SciPy |
| [Adaptive Control](adaptive-control/) | moving-average estimator, recursive least squares (RLS) | Python, NumPy |
| [Modelling and Simulation](modelling-and-simulation/) | thermal model of a building | MATLAB |
| [Fundamentals of Neural Networks](neural-networks/) | PCB defect classification with a CNN | Python, TensorFlow/Keras |
| [Embedded Systems](embedded-systems/) | MicroPython programs for ESP8266 (emulated) | Python, MicroPython |
| [Industrial Computer Networks](industrial-networks/) | GET/PUT communication between two Siemens PLCs | Siemens S7-1200, TIA Portal |
| [Input/Output Devices](io-devices/) | temperature transmitter measurements | TMT111, SP21 calibrator |

## Highlights

- **Recursive least squares with forgetting:** tuning the forgetting factor (optimum 0.978) cut the estimation MSE for a time-varying system from 3.94 to 0.21 ([adaptive-control/02](adaptive-control/02-recursive-least-squares/)).
- **CNN for PCB defects:** 83.0% test accuracy on 6 defect classes, with the split done by source image to avoid data leakage ([neural-networks](neural-networks/pcb-defect-classification/)).
- **Hash maps in C++:** open addressing compared with chaining on linked lists and on AVL trees ([data-structures/03](data-structures/03-hash-maps/)).

## Privacy

Names of co-authors and instructors and all student ID numbers were removed from the reports. Datasets and third-party images used in some labs are not included; each README says what to use instead.

My larger project, a backtesting platform for systematic trading strategies, lives in its own repository: [BacktestLab](https://github.com/jakubokninski/BacktestLab).
