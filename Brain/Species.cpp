//
// Created by ua on 13/11/2026.
//

#include "Species.h"

Species::Species(const Genome& firstMember)
{
    AddMember(firstMember);
    this->Representative = firstMember;
}

//fitness funcs
float Species::FindBestFitness() const
{
    float max = 0;
    for (size_t i = 0; i < this->Members.size();i++)
    {
        if (Members[i].GetFitness() > BestFitnessEver)
        {
            max= Members[i].GetFitness();
        }
    }
    return max;
}
float Species::GetTotalAdjustedFitness() const
{

}
void Species::SetSpeciesRepresentative()
{

}
void Species::AdjustFitness()
{

}
float Species::CompatibilityDelta(const Genome& candidate)
{
    if (&candidate == &this->Representative)
    {
        return 0;
    }
    
}

//Species funcs
int Species::GenerationsSinceImprovement()
{

}
void Species::CullSpecies()
{

}
void Species::UpdateStagnation()
{
    if (const float BestFitnessCandidate = FindBestFitness(); BestFitnessCandidate > this->BestFitnessEver)
    {
        this->BestFitnessEver = BestFitnessCandidate;
        this->Staleness = 0;
    }
    else
    {
        this->Staleness++;
    }
}

//array manipulation
void Species::ClearMembers()
{
    const Genome tmp =  Members[0];
    this->Members.clear();
    this->Representative = tmp;
    AddMember(tmp);
}
void Species::AddMember(const Genome& g)
{
    this->Members.push_back(g);
}
