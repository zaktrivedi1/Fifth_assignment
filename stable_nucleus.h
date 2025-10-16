// Programming in C++
// 28/03/2025 Assignment 5
// Stable_Nucleus derived class

#ifndef STABLE_NUCLEUS_H
#define STABLE_NUCLEUS_H

#include "nucleus.h"

class Stable_Nucleus : public Nucleus
{
public:
  // Default constructor
  Stable_Nucleus() = default;

  // Paramaterised constructor
  Stable_Nucleus(const std::string& nucleus_type, int nucleus_atomic_number, double nucleus_atomic_mass);

  // Rule of 5: Copy constructor
  Stable_Nucleus(const Stable_Nucleus& other) = default;

  // Rule of 5: Copy assignment operator
  Stable_Nucleus& operator=(const Stable_Nucleus& other) = default;

  // Rule of 5: Move constructor
  Stable_Nucleus(Stable_Nucleus&& other) noexcept = default;

  // Rule of 5: Move assignment operator
  Stable_Nucleus& operator=(Stable_Nucleus&& other) noexcept = default;

  // Destructor
  ~Stable_Nucleus() override 
  { 
    std::cout<<"Destroying Stable Nucleus: "<<type<<std::endl; 
  }

  // Override print function
  void print_data() const override;
};

#endif
