// Programming in C++
// Assignment 5
// Electron derivative class implementation 

#include "electron.h"
#include "photon.h"
#include <iostream>
#include <utility>

// Helper function to differentiate electrons from positrons
static std::string particle_type(const Electron &electron) 
{
  return electron.get_is_antiparticle() ? "Positron" : "Electron";
}

// Copy constructor
Electron::Electron(const Electron& other)
    : Particle(other), is_antiparticle(other.is_antiparticle)
{
  for (const auto& ptr : other.radiated_photons)
  {
    if (ptr)
      radiated_photons.push_back(std::make_unique<Photon>(*ptr));
  }
  std::cout<<"Calling Copy Constructor for "<<particle_type(*this)<<"\n";
}

// Copy assignment operator
Electron& Electron::operator=(const Electron& other)
{
  if (this != &other) 
  {
    Particle::operator=(other);
    is_antiparticle = other.is_antiparticle;
    radiated_photons.clear();
    for(const auto& ptr : other.radiated_photons) 
    {
      if(ptr)
        radiated_photons.push_back(std::make_unique<Photon>(*ptr));
    }
  }
  std::cout<<"Calling Copy Assignment for "<<particle_type(*this)<<"\n";
  return *this;
}

// Move constructor.
Electron::Electron(Electron&& other) noexcept
    : Particle(std::move(other)),
      radiated_photons(std::move(other.radiated_photons)),
      is_antiparticle(other.is_antiparticle)
{
  std::cout<<"Calling Move Constructor for "<<particle_type(*this)<<"\n";
}

// Move assignment operator.
Electron& Electron::operator=(Electron&& other) noexcept
{
  if(this != &other) 
  {
    Particle::operator=(std::move(other));
    radiated_photons = std::move(other.radiated_photons);
    is_antiparticle = other.is_antiparticle;
  }
  std::cout<<"Calling Move Assignment for "<<particle_type(*this)<<"\n";
  return *this;
}

// Destructor.
Electron::~Electron()
{
  std::cout<<"Destroying "<<particle_type(*this)<<"\n";
}

// Setter for radiated photons
void Electron::add_photon(std::unique_ptr<Photon> photon)
{
  radiated_photons.push_back(std::move(photon));
}

// Print function
void Electron::print_data() const
{
  std::cout<<particle_type(*this)<<": rest mass = "<< get_rest_mass()
            <<" MeV/c^2, energy = "<<get_energy()<<" MeV, number of radiated photons = "
            <<radiated_photons.size()<<"\n";
}

// Friend function simulating an electron radiating a photon. (Longer description as requested in brief)
// It checks if the electron has kinetic energy and emits a photon with energy equal to 50% 
// of the available kinetic energy, reduces the electron's energy by that amount, 
// adds the photon to its radiated_photons vector, and returns the photon.
//
// Rationale:
// - An electron cannot radiate if it only has rest mass energy.
// - The fraction (50% in this example) is an arbitrary design choice for simulation.
std::unique_ptr<Photon> radiate(Electron& electron)
{
  // Energy validation
  double rest_mass = electron.get_rest_mass();
  double total_energy = electron.get_energy();
  if(total_energy <= rest_mass) 
  {
    std::cerr<<"Electron has insufficient kinetic energy to radiate.\n";
    return nullptr;
  }

  // Photon emission with energy = 0.5 * kinetic energy
  double kinetic_energy = total_energy - rest_mass;
  double photon_energy = 0.5 * kinetic_energy;
  electron.set_energy(total_energy - photon_energy);
  auto new_photon = std::make_unique<Photon>(photon_energy);
  electron.add_photon(std::make_unique<Photon>(photon_energy));
  std::cout<<"Electron radiated a photon with energy "<<photon_energy<<" MeV.\n";
  return new_photon;
}