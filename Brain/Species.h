//
// Created by ua on 13/11/2026.
//

#ifndef NEUROEVOLUTION3DSIMULATOR_SPECIES_H
#define NEUROEVOLUTION3DSIMULATOR_SPECIES_H
#include "Genome.h"

class Species
{
  std::vector<Genome> Members;
  Genome Representative;
  float BestFitnessEver = 0.0f;
  int Staleness = 0;
public:
  explicit Species(const Genome& firstMember);

  //fitness funcs
  [[nodiscard]] float FindBestFitness()const;
  [[nodiscard]] float GetTotalAdjustedFitness() const;
  void SetSpeciesRepresentative();
  [[nodiscard]] Genome GetRepresentative() const { return Representative; }
  void AdjustFitness();
  [[nodiscard]] float CompatibilityDelta(const Genome& candidate) const;//write similar to procreate

  //Species funcs
  [[nodiscard]] int GenerationsSinceImprovement()const {return this->Staleness;}
  void CullSpecies();
  void UpdateStagnation();

  //array manipulation
  void ClearMembers();
  [[nodiscard]] std::vector<Genome> GetMembers() const { return Members; }
  void AddMember(const Genome& g);
  void SortByFitness();
  [[nodiscard]] bool IsEmpty() const { return Members.empty(); }

  //getters setters
  [[nodiscard]] float GetBestFitnessEver() const{return this->BestFitnessEver;}

};
//add when to mutate etc

#endif //NEUROEVOLUTION3DSIMULATOR_SPECIES_H
