// Tell emacs that this is -*-c++-*- mode
//================================================
//
// Class containing entire state of matter, i.e. collection
// of grid functions for dynamical matter variables
//
//================================================
#ifndef SCALAR_STATE_H
#define SCALAR_STATE_H


#include "gridfunction.h"
#include "Matter_State.h"
#include "Grid.h"
#include "dumper.h"

class scalar_state : public matter_state {
public:
    //
    // Note: will add functions to scalar_state through derived classes
    //
    gf3d sf, pi;
    Grid* grid;
    dumper* dump;

    //===============================================
    // Constructor
    //===============================================
    scalar_state(Grid* grid_i, dumper* dump_i, const char* name_i);

    //===============================================
    // Destructor
    //===============================================
    ~scalar_state();

private:
    const char* CoutName() override;

};


#endif  /* SCALAR_STATE_H */
