#include "Stepper.h"

class RK4_Full : public FullRegister {
public:
    RK4_Full() : FullRegister(4) {
        c[0] = 0.;
        c[1] = 0.5;
        c[2] = 0.5;
        c[3] = 1.;

        b[0] = 1./6.;
        b[1] = 1./3.;
        b[2] = 1./3.;
        b[3] = 1./6.;

        a[1][0] = 0.5;
        a[2][1] = 0.5;
        a[3][2] = 1.;

    }
};
