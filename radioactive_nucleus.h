// Programming in C++
// Assignment 5
// Radioactive_Nucleus derived class header

#ifndef RADIOACTIVE_NUCLEUS_H
#define RADIOACTIVE_NUCLEUS_H

#include "nucleus.h"
#include <memory>
#include <vector>
#include "photon.h"
#include "electron.h"

class Radioactive_Nucleus : public Nucleus 
{
private:
  double half_life{0.0};
  bool has_decayed{false};
  std::vector<std::unique_ptr<Photon>> emitted_photons;
  std::vector<std::unique_ptr<Electron>> emitted_positrons;

public:
  // Default constructor
  Radioactive_Nucleus() = default;
  
  // Parameterised constructor.
  Radioactive_Nucleus(const std::string& nucleus_type, int nucleus_atomic_number, double nucleus_atomic_mass);
  
  // Rule of 5: Copy constructor
  Radioactive_Nucleus(const Radioactive_Nucleus& other);

  // Rule of 5: Copy assignment operator
  Radioactive_Nucleus& operator=(const Radioactive_Nucleus& other);

  // Rule of 5: Move constructor
  Radioactive_Nucleus(Radioactive_Nucleus&& other) noexcept;

  // Rule of 5: Move assignment operator
  Radioactive_Nucleus& operator=(Radioactive_Nucleus&& other) noexcept;
  
  // Overriding destructor for radioactive nuclei
  ~Radioactive_Nucleus() override;
  
  // Getters.
  double get_half_life() const {return half_life;}
  bool get_has_decayed() const {return has_decayed;}
  const std::vector<std::unique_ptr<Photon>>& get_emitted_photons() const {return emitted_photons;}
  const std::vector<std::unique_ptr<Electron>>& get_emitted_positrons() const {return emitted_positrons;}
  
  // Decay function that emits photons (and for Na-22, a positron).
  void decay();
  
  // Overriding print function for radioactive nuclei
  void print_data() const override;
};

#endif
