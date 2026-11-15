// #include "Stepper.h"

class RK4_38 : public FullRegister {
public:
    RK4_38() : FullRegister(4) {
        c[1] = 1./3.;
        c[2] = 2./3.;
        c[3] = 1.;

        a[1][0] = 1./3.;
        a[2][0] = -1./3.;
        a[2][1] = 1.;
        a[3][0] = 1.;
        a[3][1] = -1.;
        a[3][2] = 1.;

        b[0] = 1./8.;
        b[1] = 3./8.;
        b[2] = 3./8.;
        b[3] = 1./8.;
    }
};
