// Programming in C++
// Assignment 5 - Stable Nucleus Implementations

#include "stable_nucleus.h"

// Parameterised Constructor
Stable_Nucleus::Stable_Nucleus(const std::string& nucleus_type, int nucleus_atomic_number, double nucleus_atomic_mass)
    : Nucleus(nucleus_type, nucleus_atomic_number, nucleus_atomic_mass)
{
  std::cout<<"Constructing Stable Nucleus: "<<type<<std::endl;
}

// Override print function for Stable Nucleus
void Stable_Nucleus::print_data() const
{
  std::cout<<"Stable Nucleus: "<<type<<" (Z = "<<atomic_number<<", A = "<<atomic_mass<<")\n";
}
