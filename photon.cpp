// Programming in C++
// Assignment 5
// Photon class implementation

#include "photon.h"
#include "electron.h"
#include <iostream>
#include <cmath>

// Copy constructor 
Photon::Photon(const Photon& other)
    : Particle(other)
{
  for(const auto& ptr : other.pair_produced_electrons) 
  {
    if(ptr)
      pair_produced_electrons.push_back(std::make_unique<Electron>(*ptr));
  }
  std::cout<<"Calling Copy Constructor for Photon\n";
}

// Copy assignment operator
Photon& Photon::operator=(const Photon& other)
{
  if(this != &other) 
  {
    Particle::operator=(other);
    pair_produced_electrons.clear();
    for(const auto& ptr : other.pair_produced_electrons) 
    {
      if(ptr)
        pair_produced_electrons.push_back(std::make_unique<Electron>(*ptr));
    }
  }
  std::cout<<"Calling Copy Assignment for Photon\n";
  return *this;
}

// Move Constructor
Photon::Photon(Photon&& other) noexcept
    : Particle(std::move(other)),
      pair_produced_electrons(std::move(other.pair_produced_electrons))
{
  std::cout<<"Calling Move Constructor for Photon\n";
}

// Move Assignment
Photon& Photon::operator=(Photon&& other) noexcept
{
  if(this != &other) 
  {
    Particle::operator=(std::move(other));
    pair_produced_electrons = std::move(other.pair_produced_electrons);
  }
  std::cout<<"Calling Move Assignment for Photon\n";
  return *this;
}

// Destructor
Photon::~Photon()
{
  std::cout<<"Destroying Photon\n";
}

// Pair produced electrons setter
void Photon::add_electron(std::unique_ptr<Electron> electron)
{
  pair_produced_electrons.push_back(std::move(electron));
}

// Pair produced electrons getter
const std::vector<std::unique_ptr<Electron>>& Photon::get_electrons() const
{
  return pair_produced_electrons;
}

// Print functiom
void Photon::print_data() const
{
  std::cout<<"Photon: Energy = "<<get_energy()<<" MeV, number of pair-produced electrons = "
            <<pair_produced_electrons.size()<<"\n";
}

// Friend function: photoelectric effect returns the photon energy.
double photoelectric_effect(const Photon& photon)
{
  std::cout<<"Photoelectric effect: photon energy = "<< photon.get_energy()<<" MeV\n";
  return photon.get_energy();
}

// Friend function: Compton scattering adjusts the photon energy.
void compton_scattering(Photon& photon, double theta)
{
  const double electron_mass = 0.511;  // in MeV
  double new_energy = photon.get_energy() / (1.0 + (photon.get_energy() / electron_mass) * (1.0 - std::cos(theta)));
  std::cout<<"Compton scattering: photon energy changed from "<<photon.get_energy() 
            <<" MeV to "<<new_energy<<" MeV\n";
  photon.set_energy(new_energy);
}

// Friend function: Pair production returns a vector of unique pointers to Electrons.
std::vector<std::unique_ptr<Electron>> pair_production(const Photon& photon)
{
  const double electron_mass = 0.511;
  std::vector<std::unique_ptr<Electron>> electrons;

  // Checks is pair production is possible and if so produces 2 electrons with correct energies
  if(photon.get_energy() > 2 * electron_mass) 
  {
    double kinetic_energy = photon.get_energy() - 2 * electron_mass;
    double electron_energy = electron_mass + kinetic_energy / 2.0;
    electrons.push_back(std::make_unique<Electron>(electron_energy));
    electrons.push_back(std::make_unique<Electron>(electron_energy));
    std::cout<<"Pair production: created two electrons, each with energy "<<electron_energy<<" MeV\n";
  } 
  else 
  {
    std::cerr<<"Pair production not possible: photon energy "<<photon.get_energy()
              <<" MeV is less than twice the electron mass.\n";
  }
  return electrons;
}
