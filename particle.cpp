// Programming in C++
// Particle base class implementation

#include "particle.h"

// Setter for rest mass
void Particle::set_rest_mass(double particle_mass)
{
  if(particle_mass >= 0.0)
    rest_mass = particle_mass;
  else
    std::cerr<<"Rest mass must be non-negative.\n";
}

// Setter for energy
void Particle::set_energy(double particle_energy)
{
  if(particle_energy >= 0.0)
    energy = particle_energy;
  else
    std::cerr<<"Energy must be non-negative.\n";
}

// Print function
void Particle::print_data() const
{
  std::cout<<"Particle with mass: "<<rest_mass<<" MeV/c^2, energy: "<<energy<<" MeV\n";
}
