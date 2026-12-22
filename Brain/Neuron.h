//
// Created by ua on 11/11/2026.
//

#ifndef FINALPROJECT_NEUROEVOLUTION_3D_SIMULATOR_NEURON_H
#define FINALPROJECT_NEUROEVOLUTION_3D_SIMULATOR_NEURON_H

class Neuron
{
    int NeuronID;
    float Bias;
    float ActivationValue;
public:
    static int NeuronIDCounter;
    enum class NeuronTypes { INPUT, OUTPUT, HIDDEN};
    Neuron(NeuronTypes Type);
    Neuron(int id, NeuronTypes Type);
    Neuron();
    void SetNeuronType(NeuronTypes Type){this->ThisNeuronType = Type;}
    [[nodiscard]] int GetNeuronID() const{return this->NeuronID;}
    [[nodiscard]] float GetBias() const{return this->Bias;}
    [[nodiscard]] NeuronTypes GetNeuronType() const { return this->ThisNeuronType; }
    [[nodiscard]] float GetActivationValue() const{return this->ActivationValue;}
    void SetBias(float ThisBias){this->Bias = ThisBias;}
    void SetActivationValue(float ThisActivationValue){this->ActivationValue = ThisActivationValue;}
private:
    NeuronTypes ThisNeuronType;
};


#endif //FINALPROJECT_NEUROEVOLUTION_3D_SIMULATOR_NEURON_H