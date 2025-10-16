## About

This was developed as my Fifth Assignment in my third year C++ module of BSc(Hons) Physics course.

## Features

- Simulates the decay of radioactive nuclei using derivative classes. 
- Simulates their emitted photons' interactions with matter, including pair production, the photoelectric effect and compton scattering.
- The emmision of a positron from Na was simulated along with its subsequent annhilation with a captured electron.

## Building

The following is the build line for this codebase using g++:
g++ -g electron.cpp nucleus.cpp particle.cpp photon.cpp radioactive_nucleus.cpp stable_nucleus.cpp assignment-5.cpp -o assignment-5.exe -std=gnu++17

Afterwards run with (in powershell):
.\assignment-5.exe

