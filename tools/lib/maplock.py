"""Exclusive lock around rewrites of lib/map.json (remap.py, saferemap.py).

flock on macOS and Linux; a one-byte msvcrt lock on Windows, where fcntl does not exist.
"""
import contextlib
import time

try:
    import fcntl
except ImportError:  # Windows
    fcntl = None
    import msvcrt


@contextlib.contextmanager
def locked(path):
    with open(path, "a+") as lk:
        if fcntl:
            fcntl.flock(lk, fcntl.LOCK_EX)
        else:
            while True:
                lk.seek(0)
                try:
                    msvcrt.locking(lk.fileno(), msvcrt.LK_NBLCK, 1)
                    break
                except OSError:
                    time.sleep(0.05)
        try:
            yield
        finally:
            if fcntl:
                fcntl.flock(lk, fcntl.LOCK_UN)
            else:
                lk.seek(0)
                msvcrt.locking(lk.fileno(), msvcrt.LK_UNLCK, 1)
