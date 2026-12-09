# Deterministic voter tests (host-based)

Python/PyTest suite for the median voter `vd_calcAS` (`firmware/src/core/voter_det.cpp`).
The voter is compiled for the host as a shared library and called from Python with ctypes.
Scope: logic correctness on the host. Not run on the target board.

## Test table

`voter_det_cases.csv`: one test per row.
Columns: case_id, description, s1, s2, s3 (pitot IAS, knots), expected, tolerance.
Expected values come from the specification (middle of the three inputs), not from running the code.

## Run

From the repo root:

1. python3 -m venv ~/venvs/sensor-voter
2. source ~/venvs/sensor-voter/bin/activate
3. pip install -r test/requirements.txt
4. bash test/build.sh
5. pytest test/ -v
6. pytest test/ --html="$HOME/build/sensor-voter/report.html" --self-contained-html

## Files

- shim.cpp: extern "C" wrapper so ctypes can find the function
- build.sh: builds libvoter.dylib into ~/build/sensor-voter
- voter_det_cases.csv: test table
- test_voter_det.py: parametrized tests
- requirements.txt: pinned Python packages