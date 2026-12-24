//
// Created by ua on 13/11/2026.
//

#include "Population.h"
#include <algorithm>
#include "Genome.h"
#include "Synapse.h"

constexpr int STAGNATION_LIMIT = 10;
constexpr float POPULATION_SIZE = 0;
float Population::dt = 3.0f;

Population::Population(const int PopulationSize, const int InputNodeCount, const int OutputNodeCount)
{
  this->PopulationGenerationCount = 0;
  this->PopulationSize = PopulationSize;
  if (PopulationSize <= 0)
    return;
  this->AllSpecies.emplace_back(Genome(InputNodeCount, OutputNodeCount));//TODO emplace cng or define  
  for (int i = 1; i < PopulationSize; i++)
  {
      this->AllSpecies.at(0).AddMember(Genome(InputNodeCount, OutputNodeCount));
  }
}

void Population::UpdateDt() const {
  const auto S = static_cast<float>(this->AllSpecies.size());
  constexpr auto S_Target =  POPULATION_SIZE;
  const float sgn_x = static_cast<float>((S - S_Target) > 0) - static_cast<float>((S - S_Target) < 0);
  constexpr float Delta_delta = 0.15f; //5% of init dt (3.0f)
  constexpr float Delta_min = 0.1f; //change prob
  constexpr float Delta_max = 10.0f;//change prob
  dt = std::clamp((dt+Delta_delta * sgn_x), Delta_min, Delta_max);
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
    auto &JudgedGenome = Pool.at(i);
    //formula => Species is compatible if Delta(g,r) < delta t
    // sort into species according to Compatibility Delta (threshold)
    //go over every species and check formula
    bool AddedToSpecies = false;
    for (size_t j = 0; j < AllSpecies.size(); j++)
    {
      if (AllSpecies.at(j).CompatibilityDelta(JudgedGenome) < dt)
      {
        AllSpecies.at(j).AddMember(JudgedGenome);
        AddedToSpecies = true;
        break;
      }
    }
    if (!AddedToSpecies)
    {
      AllSpecies.emplace_back(JudgedGenome);
    }
  }
  // remove extinct species
  for (size_t i = 0; i < AllSpecies.size(); i++)
  {
    if (AllSpecies.at(i).IsEmpty())
      this->AllSpecies.erase(this->AllSpecies.begin() + static_cast<long>(i));
  }
  //species update loop
  for(size_t i = 0; i < this->AllSpecies.size(); i++)
  {
    auto &JudgedSpecies = this->AllSpecies.at(i);
    // update each species's representative genome
    JudgedSpecies.SetSpeciesRepresentative();
    // update each species's best fitness + species's stagnation count
    JudgedSpecies.UpdateStagnation();
    // kill any species that has stagnated for too long
    if(JudgedSpecies.GenerationsSinceImprovement() > STAGNATION_LIMIT && this->AllSpecies.size() > 5)
    {
      this->AllSpecies.erase(this->AllSpecies.begin() + static_cast<long>(i));
      i--;
      continue;
    }
  }
    // update Best genome of population
    auto TopGenomeFitness = this->BestGenome.GetFitness();
    for (size_t j = 0; j < AllSpecies.size(); j++)
    {
      if (AllSpecies.at(j).FindBestFitness() > TopGenomeFitness)
      {
        this->BestGenome = AllSpecies.at(j).GetRepresentative();
        TopGenomeFitness = AllSpecies.at(j).FindBestFitness();
      }
    }
    // cull each species low performers keeping to population size Note: may have to add param to CullSpecies
    for (size_t j = 0; j < AllSpecies.size(); j++)
    {
      AllSpecies.at(j).CullSpecies();
    }
    // sum up GetTotalAdjustedFitness as each species gets offspring proportional to its share of the total add survivor size
    // reproduce + mutate + rm the elders
    UpdateDt();
    this->PopulationGenerationCount++;
    Synapse::ResetInnovationHistory();
}

const Genome &Population::FindBestGenome() const 
{
   return this->BestGenome; 
}