// Programming in C++
// Assignment 5
// Radioactive_Nucleus class implementation using unique_ptr

#include "radioactive_nucleus.h"
#include <iostream>
#include <cmath>
#include "photon.h"

// Paramaterised constructor which also sets half life based on atomic number
Radioactive_Nucleus::Radioactive_Nucleus(const std::string& nucleus_type, int nucleus_atomic_number, double nucleus_atomic_mass)
    : Nucleus(nucleus_type, nucleus_atomic_number, nucleus_atomic_mass), has_decayed(false)
{
  if(nucleus_atomic_number == 55)       // Cesium (Cs-137)
    half_life = 30 * 365.0 * 24 * 3600;    // approx 30 years in seconds
  else if(nucleus_atomic_number == 11)    // Sodium (Na-22)
    half_life = 2.6 * 365.0 * 24 * 3600;   // approx 2.6 years in seconds
  else if(nucleus_atomic_number == 27)    // Cobalt (Co-60)
    half_life = 5.3 * 365.0 * 24 * 3600;   // approx 5.3 years in seconds
  else
    half_life = 0.0;

  std::cout<<"Constructing Radioactive Nucleus: "<<type<<std::endl;
}

// Copy constructor
Radioactive_Nucleus::Radioactive_Nucleus(const Radioactive_Nucleus& other)
    : Nucleus(other), half_life(other.half_life), has_decayed(other.has_decayed)
{
  for(const auto& ptr : other.emitted_photons) 
  {
    if(ptr)
      emitted_photons.push_back(std::make_unique<Photon>(*ptr));
  }
  for(const auto& ptr : other.emitted_positrons) 
  {
    if(ptr)
      emitted_positrons.push_back(std::make_unique<Electron>(*ptr));
  }
  std::cout<<"Calling Copy Constructor for Radioactive Nucleus: "<<type<<std::endl;
}

// Copy assignment 
Radioactive_Nucleus& Radioactive_Nucleus::operator=(const Radioactive_Nucleus& other)
{
  if(this != &other) 
  {
    Nucleus::operator=(other);
    half_life = other.half_life;
    has_decayed = other.has_decayed;
    
    emitted_photons.clear();
    for(const auto& ptr : other.emitted_photons) 
    {
      if(ptr)
        emitted_photons.push_back(std::make_unique<Photon>(*ptr));
    }
    
    emitted_positrons.clear();
    for(const auto& ptr : other.emitted_positrons) 
    {
      if (ptr)
        emitted_positrons.push_back(std::make_unique<Electron>(*ptr));
    }
  }
  std::cout << "Calling Copy Assignment Operator for Radioactive Nucleus: " << type << std::endl;
  return *this;
}

// Move constructor
Radioactive_Nucleus::Radioactive_Nucleus(Radioactive_Nucleus&& other) noexcept
    : Nucleus(std::move(other)),
      half_life(other.half_life),
      has_decayed(other.has_decayed),
      emitted_photons(std::move(other.emitted_photons)),
      emitted_positrons(std::move(other.emitted_positrons))
{
  std::cout<<"Calling Move Constructor for Radioactive Nucleus: "<<type<<std::endl;
  other.has_decayed = false;
}

// Move assignment
Radioactive_Nucleus& Radioactive_Nucleus::operator=(Radioactive_Nucleus&& other) noexcept
{
  if(this != &other) 
  {
    Nucleus::operator=(std::move(other));
    half_life = other.half_life;
    has_decayed = other.has_decayed;
    emitted_photons = std::move(other.emitted_photons);
    emitted_positrons = std::move(other.emitted_positrons);
    other.has_decayed = false;
  }
  std::cout<<"Calling Move Assignment Operator for Radioactive Nucleus: "<<type<<std::endl;
  return *this;
}

// Destructor
Radioactive_Nucleus::~Radioactive_Nucleus()
{
  std::cout<<"Destroying Radioactive Nucleus: "<<type<<std::endl;
}

// Simulates the decay of different types of nuclei and stores the emitted photons and positrons
void Radioactive_Nucleus::decay()
{
  // Checks if it's already decayed
  if(has_decayed)
  {
    std::cerr<<"Nucleus "<<type<<" has already decayed.\n";
    return;
  }
  std::cout << "\nDecaying Nucleus: " << type << std::endl;
  emitted_photons.clear();
  emitted_positrons.clear();
  
  // Decays Cs-137
  if (atomic_number == 55) 
  {  
    auto photon = std::make_unique<Photon>(0.661);
    photon->print_data();
    emitted_photons.push_back(std::move(photon));
  }

  // Decays Na-22
  else if (atomic_number == 11) 
  {
    // Photon emission
    auto photon = std::make_unique<Photon>(1.2745);
    photon->print_data();
    emitted_photons.push_back(std::move(photon));
    
    // Positron emission
    auto positron = std::make_unique<Electron>(1.011, true);
    std::cout<<"Na-22 decay: Emitting a positron.\n";
    positron->print_data();
    emitted_positrons.push_back(std::move(positron));
  }

  // Decays Co-60
  else if (atomic_number == 27) 
  {  
    auto photon1 = std::make_unique<Photon>(1.1730);
    auto photon2 = std::make_unique<Photon>(1.3330);
    photon1->print_data();
    photon2->print_data();
    emitted_photons.push_back(std::move(photon1));
    emitted_photons.push_back(std::move(photon2));
  }
  else 
  {
    std::cerr<<"Decay scheme not defined for atomic number: "<<atomic_number<<"\n";
    return;
  }
  
  // Updates decay status
  has_decayed = true;
}

// Print function
void Radioactive_Nucleus::print_data() const
{
  std::cout<<"Radioactive Nucleus: "<<type<<" (Z = "<<atomic_number 
            <<", A = "<<atomic_mass<<", Half-life = "<<half_life 
            <<" s, Has decayed: "<<(has_decayed ? "Yes" : "No")<<")\n";
}
