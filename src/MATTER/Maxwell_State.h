// Tell emacs that this is -*-c++-*- mode
//================================================
//
// Class containing entire state of matter, i.e. collection
// of grid functions for dynamical matter variables
//
//================================================
#ifndef MAXWELL_STATE_H
#define MAXWELL_STATE_H


#include "gridfunction.h"
#include "Matter_State.h"
#include "Grid.h"
#include "dumper.h"

class maxwell_state : public matter_state {
public:
    //
    // Note: will add functions to maxwell_state through derived classes
    //
    gf3d e_p, a_p;
    Grid* grid;
    dumper* dump;

    //===============================================
    // Constructor
    //===============================================
    maxwell_state(Grid* grid_i, dumper* dump_i, const char* name_i);

    //===============================================
    // Destructor
    //===============================================
    ~maxwell_state();

private:
    const char* CoutName() override;
    
};


#endif  /* MAXWELL_STATE_H */
