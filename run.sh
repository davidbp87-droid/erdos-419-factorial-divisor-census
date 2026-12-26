#!/bin/sh
set -e
gcc -O3 -o census419 census419.c -lm
nice -n 10 ./census419 200000
nice -n 10 python3 verify_independent.py
echo "Full census: nice -n 10 ./census419 100000000  (output in data.csv)"
