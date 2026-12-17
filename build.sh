#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
cc -O3 -Wall -Wextra photon_mc.S support.c -lm -o photon_mc
