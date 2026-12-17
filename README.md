# Assembly MC photon transport — reconstruction

This is a NEW implementation, not the original V2 source used for the previously reported figures. It does not reproduce those results by construction. Handwritten x86-64 assembly controls the particle history loop and RNG; C implements geometry, physics, scoring and I/O. Do not describe this hybrid implementation as entirely assembly.

## Geometry and physics
- 2 MeV isotropic point photon source at (0,0,-10) cm; water cylinder R=20 cm, z=0–40 cm, density 1 g/cm3.
- External region is vacuum (air interactions neglected).
- NIST liquid-water total attenuation coefficients, log-log interpolation: https://physics.nist.gov/PhysRefData/XrayMassCoef/ComTab/water.html
- Free-electron Klein–Nishina total and angular rejection sampling. The difference between total attenuation and estimated Compton attenuation is treated as effective local absorption (clamped to nonnegative). This is a simplified approximation, not independent photoelectric, Rayleigh or pair-production transport. No secondary electron transport, bremsstrahlung or annihilation photons; energies below 1 keV deposited locally.
- Bottom-plane scalar fluence uses 1/|w| divided by area and histories. 40 energy bins, normalized by the sum of fluence. Local energy deposition divided by total water mass, converted to Gy/source. Relative standard errors from history scores.

## Build
Windows (NASM + MinGW-w64 GCC in PATH): `build.bat`, then `run.bat 1000000`. Windows NASM build was not executed in this environment.
Linux: `sh build.sh`, then `./photon_mc 1000000 123456789`. GNU assembler Intel-syntax version was built and run here; same logic as the NASM version. No executable supplied. `spectrum.csv` is overwritten on each run. The included outputs are actual Linux runs using the same seed (1M is a prefix of 10M; not independent runs). CPU timings are not directly comparable to earlier MCNPX timings.

## Files
`photon_mc.asm` NASM source; `photon_mc.S` equivalent GNU assembler source; `support.c` C physics and I/O; `result_1M.txt`, `result_10M.txt`, and corresponding spectrum CSVs. Review approximation and assignment requirements before using these results; they are not the earlier V2 benchmark. For exact prior reproduction, recover the original V2 source and cross sections.
