#!/usr/bin/env python3
"""Verify pinned source SHA-256, compile independent exact checker, and replay both profiles."""
import argparse, hashlib, pathlib, subprocess, tempfile
p=argparse.ArgumentParser();p.add_argument('source',type=pathlib.Path);a=p.parse_args()
expected='b8a792bd6e99e391babcc16a325b04af752eadc42724ebfec8b1c2a230a90358'
if hashlib.sha256(a.source.read_bytes()).hexdigest()!=expected: raise SystemExit('FAIL source SHA-256')
with tempfile.TemporaryDirectory() as d:
 exe=pathlib.Path(d)/'verify';subprocess.run(['cc','-O3','-std=c11',str(pathlib.Path(__file__).with_name('verify.c')),'-lgmp','-lz','-o',str(exe)],check=True)
 subprocess.run([str(exe),'--selftest'],check=True);subprocess.run([str(exe),str(a.source.resolve())],check=True)
