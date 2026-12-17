# Fast exponentiation in MicroPython

A program portable between a PC and an ESP8266 that computes aⁿ with **binary (fast) exponentiation**. It needs ⌊log₂ n⌋ + w(n) − 1 multiplications, where w(n) is the number of ones in n's binary form, instead of the n − 1 of the naive method, so the complexity drops from O(n) to O(log n).

- Logic is kept separate from the platform layer (`machine`, `time.ticks_ms`, `sys.platform`).
- Automated tests with assertions.
- Timing on large inputs, run on a PC with the emulator of the `machine` module.

## Files

- `funkcja.py`: naive vs fast exponentiation, tests and timing
- `report.pdf`: report; the full code of `funkcja.py` with its tests is in the appendix (Polish)

## How to run

```bash
python3 funkcja.py
```

The program imports `machine`. On a PC it needs the emulator of the `machine` module from the course starter pack (not included, as it was provided by the instructors). On an ESP8266 it runs under MicroPython as is.
