#include "Stepper.h"

class RK4 : public SimpleStepper {
public:
    RK4() : SimpleStepper(4) {
        c[0] = 0.;
        c[1] = 0.5;
        c[2] = 0.5;
        c[3] = 1.;

        b[0] = 1./6.;
        b[1] = 1./3.;
        b[2] = 1./3.;
        b[3] = 1./6.;
    }
};
