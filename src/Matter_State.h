// Tell emacs that this is -*-c++-*- mode
//================================================
//
// Class containing entire state of matter, i.e. collection
// of grid functions for dynamical matter variables
//
//================================================
#ifndef MATTER_STATE_H
#define MATTER_STATE_H


#include "gridfunction.h"
#include "Grid.h"
#include "dumper.h"
#include "State.h"

class matter_state : public StateBase {
public:
    //
    // Note: will add functions to matter_state through derived classes
    //
    Grid* grid;
    dumper* dump;
public:
    //===============================================
    // Constructor
    //===============================================
    matter_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
        StateBase(name_i), grid(grid_i), dump(dump_i) {
    };

};

// class maxwell_state : public matter_state {
// public:
//     gf3d e_p, a_p;    // lower phi-components of fields, rescaled
//     //===============================================
//     // Constructor
//     //===============================================
//     maxwell_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
//         matter_state(grid_i, dump_i, name_i) {
//         cout << " MATTER: creating matter state for Maxwell... " << endl;
//         N_fcts = 2;
//         fct_list = new gf3d * [N_fcts];
//         dump_list = new gf3d * [N_fcts];   // allow for N_fcts, but restrict loops to N_dump...
//         N_dump = 0;                      // set in assemble_dump_list
//         //
//         int gf_counter = 2;
//         //
//         fct_list[gf_counter] = e_p.setup(grid, 1, "e_p", gf_counter, -1, -1, 1);
//         gf_counter++;
//         fct_list[gf_counter] = a_p.setup(grid, 1, "a_p", gf_counter, -1, -1, 1);
//         gf_counter++;
//     }
//     ~maxwell_state() {
//     };
// };


#endif  /* MATTER_STATE_H */
