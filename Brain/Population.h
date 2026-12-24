//
// Created by ua on 13/11/2026.
//

#ifndef FINALPROJECT_NEUROEVOLUTION_3D_SIMULATOR_POPULATION_H
#define FINALPROJECT_NEUROEVOLUTION_3D_SIMULATOR_POPULATION_H
#include "Species.h"

class Population {
  std::vector<Species> AllSpecies;
  Genome BestGenome;
  int PopulationSize;
  int PopulationGenerationCount;
  static float dt; //Delta Threshold

public:
  Population(int PopulationSize, int InputNodeCount, int OutputNodeCount);
  void Epoch();
  void UpdateDt() const;
  [[nodiscard]] const Genome &FindBestGenome() const;
};

#endif // FINALPROJECT_NEUROEVOLUTION_3D_SIMULATOR_POPULATION_H
