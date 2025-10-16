// Programming in C++
// Assignment 5
// Derivative particle class for an electron

#ifndef ELECTRON_H
#define ELECTRON_H

#include "particle.h"
#include <memory>
#include <vector>

// Forward declaration for Photon.
class Photon;

class Electron : public Particle 
{
private:
  std::vector<std::unique_ptr<Photon>> radiated_photons;
  bool is_antiparticle{false}; // To allow positrons

public:

  // Default constructor
  Electron() = default;

  // Paramterised constructor (mass is set automatically)
  Electron(double electron_energy, bool antiparticle = false)
      : Particle(0.511, electron_energy), is_antiparticle(antiparticle) {}

  // Rule of 5: Copy constructor
  Electron(const Electron& other);

  // Rule of 5: Copy assignment operator
  Electron& operator=(const Electron& other);

  // Rule of 5: Move constructor
  Electron(Electron&& other) noexcept;

  // Rule of 5: Move assignment operator
  Electron& operator=(Electron&& other) noexcept;
  
  // Destructor
  ~Electron() override;
  
  // Setters
  void add_photon(std::unique_ptr<Photon> photon);
  void set_is_antiparticle(bool value) {is_antiparticle = value;}

  // Getters
  const std::vector<std::unique_ptr<Photon>>& get_photons() const {return radiated_photons;}
  bool get_is_antiparticle() const {return is_antiparticle;}
  
  // Print function
  void print_data() const override;

  // Friend function for electron radiation.
  friend std::unique_ptr<Photon> radiate(Electron& electron);
};

#endif
