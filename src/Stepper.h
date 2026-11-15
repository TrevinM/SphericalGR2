#ifndef STEPPER_H
#define STEPPER_H

#include "nr3.h"
#include "State.h"
#include "Matter_State.h"

//===========================================================
// Base class for all stepers to implement
//===========================================================
class Stepper {
protected:
    inline static state* inter_state = nullptr;
    state** k_state;

    inline static matter_state* inter_matter = nullptr;
    matter_state** k_matter;

    int indexing_from;
    int registers, stages;
    double h;

    VecDoub c, b;
    // std::vector<double> c, b;

public:
    Stepper(int registers, int stages, int index);
    ~Stepper();

    virtual void Step(double& t, double& tau_c) = 0;
};


//===========================================================
// Lower Memory implementation that only uses previous k state
// Works for the 'classic' RK4 tableau
// 
// k_0 is the derivs register
// k_1 is the accumulation (updates) register
//===========================================================
class SimpleStepper : public Stepper {
public:
    SimpleStepper(int stages, int index=0);

    void Step(double& t, double& tau_c) override;

};

//===========================================================
// Full Butcher Tableau implementation
// 
// Works with any explicit Runge-Katta scheme
//===========================================================
class FullRegister : public Stepper {
protected:
    // std::vector<std::vector<double>> a;
    MatDoub a;

public:
    FullRegister(int stages, int index=0);

    void Step(double& t, double& tau_c) override;
};

#endif