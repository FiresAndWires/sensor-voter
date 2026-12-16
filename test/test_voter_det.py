import csv
import ctypes
import os
import pathlib
import pytest

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
LIB_PATH = os.environ.get("VOTER_LIB", str(REPO_ROOT / "build" / "libvoter.dylib"))

@pytest.fixture(scope="module")
def voter():
    lib = ctypes.CDLL(LIB_PATH)
    lib.shim_vd_calcAS.argtypes = [ctypes.c_float, ctypes.c_float, ctypes.c_float]
    lib.shim_vd_calcAS.restype = ctypes.c_float
    return lib.shim_vd_calcAS

CSV_PATH = pathlib.Path(__file__).parent / "voter_det_cases.csv"

def load_cases():
    with open(CSV_PATH, newline="") as f:
        return list(csv.DictReader(f))

@pytest.mark.parametrize("row", load_cases(), ids=lambda r: r["case_id"])
def test_voter_det(voter, row):
    s1 = float(row["s1"])
    s2 = float(row["s2"])
    s3 = float(row["s3"])
    expected = float(row["expected"])
    tolerance = float(row["tolerance"])
    actual = voter(s1, s2, s3)
    assert abs(actual - expected) <= tolerance