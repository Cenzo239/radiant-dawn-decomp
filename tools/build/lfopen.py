"""Write text files with LF on every platform.

The generators write committed files (src/tu/**, config/RFEE01/*.txt, docs/*.tsv). Native Windows
would end their lines with CRLF and every regenerated file would show up as changed. Importing this
module makes open() default to newline="\\n" for text files opened for writing; reads are untouched.
"""
import builtins
import os

if os.name == "nt" and not getattr(builtins.open, "_lf", False):
    _open = builtins.open

    def _lf_open(file, mode="r", buffering=-1, encoding=None, errors=None, newline=None, *args, **kwargs):
        if newline is None and "b" not in mode and any(c in mode for c in "wax"):
            newline = "\n"
        return _open(file, mode, buffering, encoding, errors, newline, *args, **kwargs)

    _lf_open._lf = True
    builtins.open = _lf_open
