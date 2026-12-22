//
// Created by ua on 13/11/2026.
//

#include "Species.h"
#include <algorithm>
#include <cmath>
constexpr double MASSACRE_SIZE = 70;//%
Species::Species(const Genome &firstMember) {
  AddMember(firstMember);
  this->Representative = firstMember;
}

// fitness funcs
float Species::FindBestFitness() const {
  if (this->Members.empty()) {
    return 0.0f;
  }
  float max = this->Members[0].GetFitness();
  for (size_t i = 1; i < this->Members.size(); i++) {
    if (Members[i].GetFitness() > max) {
      max = Members[i].GetFitness();
    }
  }
  return max;
}
float Species::GetTotalAdjustedFitness() const {
  if (this->Members.empty()) {
    return 0.0f;
  }
  size_t i = 0;
  float totalFitness = 0;
  for (; i < this->Members.size(); i++) {
    totalFitness += Members[i].GetFitness();
  }
  return totalFitness / static_cast<float>(i);
}
void Species::SetSpeciesRepresentative() {
  if (Members.empty())
    return;
  Genome tmp = Members[0];
  for (size_t i = 0; i < this->Members.size(); i++) {
    if (tmp.GetFitness() < Members[i].GetFitness()) {
      tmp = Members[i];
    }
  }
  tmp.SortSynapsesByInnovation();
  this->Representative = tmp;
}
void Species::AdjustFitness()
{
  if (this->Members.empty())
    return;
  const size_t SpeciesCount = this->Members.size();
  for (size_t i = 0; i < SpeciesCount; i++)
  {
    auto& curr = this->Members.at(i);
    curr.SetFitness(curr.GetFitness() / static_cast<float>(SpeciesCount));
  }
}
float Species::CompatibilityDelta(const Genome &candidate)
{
  if (&candidate == &this->Representative) {
    return 0;
  }
  std::sort(candidate.GetSynapses().begin(), candidate.GetSynapses().end(),
            [](const Synapse &a, const Synapse &b) {
              return a.GetSynapseInnovation() < b.GetSynapseInnovation();
            });
  size_t i = 0;
  size_t j = 0;
  //not done
}

void Species::SortByFitness()
{
  if (this->Members.size() <= 1)
    return;
  std::ranges::sort(this->Members,
                    [](const Genome& a, const Genome& b) {
                      return a.GetFitness() > b.GetFitness();
                    });
}
// Species funcs
void Species::CullSpecies()
{
  if (this->Members.size() <= 1)
    return;
  SortByFitness();
  SetSpeciesRepresentative();
  const int KillSize = static_cast<int>(std::floor(static_cast<double>(this->Members.size()) * MASSACRE_SIZE / 100.0));
  int KeepSize = static_cast<int>(this->Members.size()) - KillSize;
  if (KeepSize < 1)
    KeepSize = 1;
  this->Members.erase(this->Members.begin() + KeepSize, this->Members.end());
}
void Species::UpdateStagnation() {
  if (const float BestFitnessCandidate = FindBestFitness();
      BestFitnessCandidate > this->BestFitnessEver) {
    this->BestFitnessEver = BestFitnessCandidate;
    this->Staleness = 0;
  } else {
    this->Staleness++;
  }
}

// array manipulation
void Species::ClearMembers() {
  if (this->Members.empty()) {
    return;
  }
  this->Members.clear();
}
void Species::AddMember(const Genome &g) { this->Members.push_back(g); }
