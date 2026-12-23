//
// Created by ua on 13/11/2026.
//

#include "Population.h"
#include "Genome.h"

Population::Population(int PopulationSize, int InputNodeCount,int OutputNodeCount) 
{
  this->PopulationGenerationCount = 0;
}

void Population::Epoch() 
{
  
  // eval fitness
  // speciate
  // update stagnantion
  // cull
  // reproduce
  // mutate
}

const Genome &Population::FindBestGenome() const 
{
   return this->BestGenome; 
}