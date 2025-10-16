// Programming in C++
// 21/03/2025 Assignment 5
// Class Header for a base class nucleus

#ifndef NUCLEUS_H
#define NUCLEUS_H

#include <iostream>
#include <memory>
#include <string>

class Nucleus
{
protected:
  std::string type{"unknown"};
  int atomic_number{0};
  double atomic_mass{0.0};
public:
  // Default constructor
  Nucleus() = default;

  // Paramaterised constructor
  Nucleus(const std::string& nucleus_type, int nucleus_atomic_number, double nucleus_atomic_mass);

  // Rule of 5: Copy constructor
  Nucleus(const Nucleus& other);

  // Rule of 5: Copy assignment operator
  Nucleus& operator=(const Nucleus& other);

  // Rule of 5: Move constructor
  Nucleus(Nucleus&& other) noexcept;

  // Rule of 5: Move assignment operator
  Nucleus& operator=(Nucleus&& other) noexcept;

  // Destructor 
  virtual ~Nucleus() {}

  // Getters
  std::string get_type() const {return type;}
  int get_atomic_number() const {return atomic_number;}
  double get_atomic_mass() const {return atomic_mass;}

  // Setters
  void set_type(const std::string& new_type) {type = new_type;}
  void set_atomic_number(int new_atomic_number);
  void set_atomic_mass(double new_atomic_mass);

  // Virtual function to print nucleus data
  virtual void print_data() const;
};
#endif