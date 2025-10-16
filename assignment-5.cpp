// Programming in C++
// Assignment 5 - Main
// Code to simulate the decay of radioactive nuclei using derivative classes. It also simulates their 
// emitted photons' interactions with matter, including pair production, the photoelectric effect 
// and compton scattering. As a challenge the emmision of a positron from Na was simulated along with
// its subsequent annhilation with a captured electron.

#include <iostream>
#include <vector>
#include <memory>
#include "nucleus.h"
#include "stable_nucleus.h"
#include "radioactive_nucleus.h"
#include "photon.h"
#include "electron.h"

int main() {
  std::cout<<"-------Starting Assignment 5 Simulation-------\n\n";

  // Instantiate nuclei.
  Radioactive_Nucleus cs_nucleus("Cs", 55, 137.0);
  Radioactive_Nucleus na_nucleus("Na", 11, 22.0);
  Radioactive_Nucleus co_nucleus("Co", 27, 60.0);
  Stable_Nucleus fe_nucleus("Fe", 26, 56.0);
  
  // Output Nuclear data
  std::cout<<"\n-------Nuclei Data-------\n";
  cs_nucleus.print_data();
  na_nucleus.print_data();
  co_nucleus.print_data();
  fe_nucleus.print_data();
  
  // Simulate radioactive nuclear decays
  std::cout<<"\n-------Decaying Radioactive Nuclei-------\n";
  cs_nucleus.decay();
  na_nucleus.decay();
  co_nucleus.decay();
  
  std::cout<<"\n-------Photon Interactions-------\n";

  // Checks if there are emitted photons for Cs and if so simulates the 3 interactions with matter
  std::cout<<"\nPhoton Interactions for Cs nucleus:\n";  
  if(!cs_nucleus.get_emitted_photons().empty()) 
  {
    Photon& cs_photon = *cs_nucleus.get_emitted_photons()[0];
    photoelectric_effect(cs_photon);
    auto cs_pair = pair_production(cs_photon);
    compton_scattering(cs_photon, 0.5);
  }

  // Checks if there are emitted photons for Na and if so simulates the 3 interactions with matter
  std::cout<<"\nPhoton Interactions for Na nucleus:\n";
  if(!na_nucleus.get_emitted_photons().empty()) 
  {
    Photon& na_photon = *na_nucleus.get_emitted_photons()[0];
    photoelectric_effect(na_photon);
    auto na_pair = pair_production(na_photon);

    // If pair production is succeful, the electron radiates a photon
    if(!na_pair.empty()) 
    {
      Electron& electron_from_pair = *na_pair[0];
      std::unique_ptr<Photon> new_photon = radiate(electron_from_pair);
    }
    compton_scattering(na_photon, 1.0);
  }
  
  // Checks if there are emitted photons for Co and if so iterates through them to simulate
  // the 3 interactions with matter
  std::cout<<"\nPhoton Interactions for Co nucleus:\n";
  if(!co_nucleus.get_emitted_photons().empty())
  {
    const auto& co_photons = co_nucleus.get_emitted_photons();
    for(size_t i = 0; i < co_photons.size(); ++i) 
    {
      std::cout<<"\nInteracting with Co photon "<<(i + 1)<<":\n";
      Photon& co_photon = *co_photons[i];
      photoelectric_effect(co_photon);
      auto co_pair = pair_production(co_photon);
      compton_scattering(co_photon, 0.7);
    }
  }
  
  // Checks if a positron was emitted from Na and if so simulates its annhilation with a captured electron
  std::cout<<"\n-------Processing Positron Emission from Na-22-------\n";
  if(!na_nucleus.get_emitted_positrons().empty()) 
  {
    Electron& positron = *na_nucleus.get_emitted_positrons()[0];
    positron.print_data();
    
    // Simulate capture of an electron.
    Electron captured_electron(0.511);
    std::cout<<"A captured electron is available for annihilation:\n";
    captured_electron.print_data();
    
    // Simulate annihilation producing two 511 keV photons.
    auto annihilation_photon1 = std::make_unique<Photon>(0.511);
    auto annihilation_photon2 = std::make_unique<Photon>(0.511);
    std::cout<<"Annihilation produces two photons:\n";
    annihilation_photon1->print_data();
    annihilation_photon2->print_data();
  }

  std::cout<<"\nSimulation complete.\n";
  return 0;
}
