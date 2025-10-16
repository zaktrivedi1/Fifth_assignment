// Programming in C++
// Assignment 5
// Photon class declaration using unique_ptr

#ifndef PHOTON_H
#define PHOTON_H

#include "particle.h"
#include <memory>
#include <vector>
#include <cmath>

// Forward declaration for Electron.
class Electron;

class Photon : public Particle 
{
private:
  std::vector<std::unique_ptr<Electron>> pair_produced_electrons;

public:
  // Default constructor
  Photon() = default;

  // Paramterised construcotr (rest mass is fixed at 0)
  Photon(double particle_energy) : Particle(0.0, particle_energy) {}

  // Rule of 5: Copy constructor
  Photon(const Photon& other);

  // Rule of 5: Copy assignment operator
  Photon& operator=(const Photon& other);

  // Rule of 5: Move constructor
  Photon(Photon&& other) noexcept;

  // Rule of 5: Move assignment operator
  Photon& operator=(Photon&& other) noexcept;
  
  // Overriding photon destructor
  ~Photon() override;
  
  // Setter and getter for pair produced electrons
  void add_electron(std::unique_ptr<Electron> electron);
  const std::vector<std::unique_ptr<Electron>>& get_electrons() const;

  // Overriding print function for photons
  void print_data() const override;

  // Friend functions for photon interactions.
  friend double photoelectric_effect(const Photon& photon);
  friend void compton_scattering(Photon& photon, double theta);
  friend std::vector<std::unique_ptr<Electron>> pair_production(const Photon& photon);
};

#endif
