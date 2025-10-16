// Programming in C++
// Particle base class header

#ifndef PARTICLE_H
#define PARTICLE_H

#include <iostream>
#include <string>

class Particle
{
protected:
  double rest_mass{0.0}; // MeV/c^2
  double energy{0.0};  //MeV

public:
  // Default constructor
  Particle() = default;
  
  // Paramaterised constructor
  Particle(double particle_mass, double particle_energy) : rest_mass{particle_mass}, energy{particle_energy} {}
  
  // Virtual destructor
  virtual ~Particle() {}

  // Getters
  double get_rest_mass() const {return rest_mass;}
  double get_energy() const {return energy;}

  // Setters
  void set_rest_mass(double particle_mass);
  void set_energy(double particle_energy);

  // Virtual function
  virtual void print_data() const;
};

#endif
