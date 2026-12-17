# Number system converter

A MicroPython-ready program that converts integers from 0 to 65,535 into binary and hexadecimal.

- The conversion is implemented by hand. Python's `bin()` and `hex()` are used only to check results in the tests.
- The pure logic functions (conversion, bit grouping, input validation) are separate from the text menu, so they can be tested automatically.

## Files

- `funkcja2.py`: converter, text menu and tests
- `report.pdf`: report; the full code of `funkcja2.py` with its tests is in the appendix (Polish)

## How to run

```bash
python3 funkcja2.py
```

It runs on a PC with plain Python and on an ESP8266 under MicroPython.
