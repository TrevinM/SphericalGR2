// Tell emacs that this is -*-c++-*- mode
//================================================
//
// Class containing entire state of matter, i.e. collection
// of grid functions for dynamical matter variables
//
//================================================
#ifndef DUALMAXWELL_STATE_H
#define DUALMAXWELL_STATE_H


#include "gridfunction.h"
#include "Grid.h"
#include "dumper.h"

class dualmaxwell_state : public matter_state {
public:
    //
    // Note: will add functions to dualmaxwell_state through derived classes
    //
    //  rescaled vector potentials for B and E, indices downstairs
    //
    gf3d a_r, a_t, a_p, as_r, as_t, as_p;

    //===============================================
    // Constructor
    //===============================================
    dualmaxwell_state(Grid* grid_i, dumper* dump_i, const char* name_i);
    ~dualmaxwell_state();

private:
    const char* CoutName() override;

};


#endif  /* DUALMAXWELL_STATE_H */
