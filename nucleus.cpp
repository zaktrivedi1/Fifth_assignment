// Programming in C++
// Assignment 5
// Nucleus class implementation file

#include "nucleus.h"

// Paramaterised constructor
Nucleus::Nucleus(const std::string& nucleus_type, int nucleus_atomic_number, double nucleus_atomic_mass) 
: type{nucleus_type}, atomic_number{nucleus_atomic_number}, atomic_mass{nucleus_atomic_mass} {}

// Copy constructor
Nucleus::Nucleus(const Nucleus& other)
  : type(other.type), atomic_number(other.atomic_number), atomic_mass(other.atomic_mass)
{
  std::cout<<"Calling Copy Constructor for "<<type<<std::endl;
}

// Copy assignment operator
Nucleus& Nucleus::operator=(const Nucleus& other)
{
  if(this != &other) // Self-assignment check
  {
    std::cout<<"Calling Copy Assignment Operator for "<<type<<std::endl;
    type = other.type;
    atomic_number = other.atomic_number;
    atomic_mass = other.atomic_mass;
  }
  return *this;
}

// Move constructor
Nucleus::Nucleus(Nucleus&& other) noexcept
  : type(std::move(other.type)), atomic_number(other.atomic_number), atomic_mass(other.atomic_mass)
{
  std::cout<<"Calling Move Constructor for "<<type<<std::endl;
  other.atomic_number = 0;
  other.atomic_mass = 0.0;
}

// Move assignment operator
Nucleus& Nucleus::operator=(Nucleus&& other) noexcept
{
  if(this != &other)
  {
    std::cout<<"Calling Move Assignment Operator for "<<type<<std::endl;
    type = std::move(other.type);
    atomic_number = other.atomic_number;
    atomic_mass = other.atomic_mass;
    other.atomic_number = 0;
    other.atomic_mass = 0.0;
  }
  return *this;
}

// Set atomic number with validation (positive integers only)
void Nucleus::set_atomic_number(int new_atomic_number)
{
  if(new_atomic_number > 0)
  {
    atomic_number = new_atomic_number;
  }
  else
  {
    std::cerr << "Invalid atomic number! Must be positive.\n";
    atomic_number = 0;
  }
}

// Set atomic mass with validation (positive mass only)
void Nucleus::set_atomic_mass(double new_atomic_mass)
{
  if(new_atomic_mass > 0)
  {
    atomic_mass = new_atomic_mass;
  }
  else
  {
    std::cerr<<"Invalid atomic mass! Must be positive.\n";
    atomic_mass = 0.0;
  }
}

// Print nucleus data
void Nucleus::print_data() const
{
  std::cout<<"Nucleus: "<<type<<"\n"
            <<"Atomic Number: "<<atomic_number<<"\n"
            <<"Atomic Mass: "<<atomic_mass<<" u\n";
}
