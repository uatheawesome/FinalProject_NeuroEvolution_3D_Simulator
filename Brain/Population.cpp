//
// Created by ua on 13/11/2026.
//

#include "Population.h"
#include "Genome.h"
#include "Synapse.h"
constexpr int STAGNANTION_LIMIT = 10;

Population::Population(int PopulationSize, int InputNodeCount,int OutputNodeCount) 
{
  this->PopulationGenerationCount = 0;
  this->PopulationSize = PopulationSize;
  if (PopulationSize <= 0)
    return;
  this->AllSpecies.emplace_back(Genome(InputNodeCount, OutputNodeCount));
  for (int i = 1; i < PopulationSize; i++)
  {
      this->AllSpecies.at(0).AddMember(Genome(InputNodeCount, OutputNodeCount));
  }
}

void Population::Epoch() 
{
  std::vector<Genome> Pool;
  for (size_t i = 0; i < this->AllSpecies.size(); i++)
  {
    auto Members = this->AllSpecies.at(i).GetMembers();
    for (size_t j = 0; j < Members.size(); j++)
    {
      Pool.push_back(Members.at(j));
    }
    this->AllSpecies.at(i).ClearMembers();
  }
  // speciate
  for (size_t i = 0; i < Pool.size(); i++)
  {
    // sort into species acording to Cdelta (threshold) 
  }
  // remove exstict species
  for(size_t i = 0; i < this->AllSpecies.size(); i++)
  {
    auto &JudgedSpecies = this->AllSpecies.at(i);
    // update each species's representative genome
    JudgedSpecies.SetSpeciesRepresentative();
    // update each species's best fitness + species's stagnantion count
    JudgedSpecies.UpdateStagnation();
    // kill any species that has stagnated for too long (Make a constexr)
    if(JudgedSpecies.GenerationsSinceImprovement() > STAGNANTION_LIMIT && this->AllSpecies.size() > 5)
    {
      this->AllSpecies.erase(this->AllSpecies.begin() + i);
      i--;
      continue;
    }
    // update Best genome of population
    // cull each species low performers keeping to population size Note: may have to add param to CullSpecies
    // sum up GetTotalAdjustedFitness as each species gets offspring proportional to its share of the total add surviver size
  }
    // reproduce + mutate + rm the elders
    this->PopulationGenerationCount++;
    Synapse::ResetInnovationHistory();
}

const Genome &Population::FindBestGenome() const 
{
   return this->BestGenome; 
}