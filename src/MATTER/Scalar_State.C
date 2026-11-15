#include "Scalar_State.h"

//===============================================
// Constructor
//===============================================
scalar_state::scalar_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
    matter_state(grid_i, dump_i, name_i) {
    N_fcts = 2;
    fct_list = new gf3d * [N_fcts];
    dump_list = new gf3d * [N_fcts];   // allow for N_fcts, but restrict loops to N_dump...
    N_dump = 0;                      // set in assemble_dump_list
    //
    int gf_counter = 0;
    //
    fct_list[gf_counter] = sf.setup(grid, 1, "scalarfield", gf_counter, +1, +1, +1);
    gf_counter++;
    fct_list[gf_counter] = pi.setup(grid, 1, "pi", gf_counter, +1, +1, +1);
    gf_counter++;
    //
    // sanity check
    //
    if (gf_counter != N_fcts) cerr << " WRONG FUNCTION COUNT IN SCALAR_STATE!!! " << endl;
};

//===============================================
// Destructor
//===============================================
scalar_state::~scalar_state() {
    cout << " SCALAR_STATE: ... closing scalar_state " << name << "... " << endl;
};


const char* scalar_state::CoutName() {
    return " SCALAR_STATE";
}
