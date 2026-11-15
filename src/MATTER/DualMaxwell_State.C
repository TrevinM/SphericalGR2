#include "DualMaxwell_State.h"

//===============================================
// Constructor
//===============================================
dualmaxwell_state::dualmaxwell_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
    matter_state(grid_i, dump_i, name_i) {
    N_fcts = 6;
    fct_list = new gf3d * [N_fcts];
    dump_list = new gf3d * [N_fcts];   // allow for N_fcts, but restrict loops to N_dump...
    N_dump = 0;                      // set in assemble_dump_list
    //
    int gf_counter = 0;
    //
    fct_list[gf_counter] = a_r.setup(grid, 1, "a_r", gf_counter, -1, +1, -1);
    gf_counter++;
    fct_list[gf_counter] = a_t.setup(grid, 1, "a_t", gf_counter, +1, -1, +1);
    gf_counter++;
    fct_list[gf_counter] = a_p.setup(grid, 1, "a_p", gf_counter, -1, -1, +1);
    gf_counter++;
    fct_list[gf_counter] = as_r.setup(grid, 1, "as_r", gf_counter, -1, +1, -1);
    gf_counter++;
    fct_list[gf_counter] = as_t.setup(grid, 1, "as_t", gf_counter, +1, -1, +1);
    gf_counter++;
    fct_list[gf_counter] = as_p.setup(grid, 1, "as_p", gf_counter, -1, -1, +1);
    gf_counter++;
    //
    // sanity check
    //
    if (gf_counter != N_fcts) cerr << " WRONG FUNCTION COUNT IN DUALMAXWELL_STATE!!! " << endl;
};

dualmaxwell_state::~dualmaxwell_state() {
    cout << CoutName() << ": ... closing dualmaxwell_state " << name << "... " << endl;
}


const char* dualmaxwell_state::CoutName() {
    return " DUALMAXWELL_STATE";
}
