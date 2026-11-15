#include "Hydro_State.h"
    
    //===============================================
    // Constructor
    //===============================================
    hydro_state::hydro_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
    matter_state(grid_i, dump_i, name_i) {
        N_fcts = 5;
        fct_list = new gf3d * [N_fcts];
        dump_list = new gf3d * [N_fcts];   // allow for N_fcts, but restrict loops to N_dump...
        N_dump = 0;                      // set in assemble_dump_list
        //
        int gf_counter = 0;
        //
        fct_list[gf_counter] = D.setup(grid, 1, "D", gf_counter, +1, +1, +1);
        gf_counter++;
        fct_list[gf_counter] = tau.setup(grid, 1, "tau", gf_counter, +1, +1, +1);
        gf_counter++;
        fct_list[gf_counter] = S_r.setup(grid, 1, "S_r", gf_counter, -1, +1, +1);
        gf_counter++;
        fct_list[gf_counter] = S_t.setup(grid, 1, "S_t", gf_counter, +1, -1, -1);
        gf_counter++;
        fct_list[gf_counter] = S_p.setup(grid, 1, "S_p", gf_counter, -1, -1, +1);
        gf_counter++;
        //
        // sanity check
        //
        if (gf_counter != N_fcts) cerr << " WRONG FUNCTION COUNT IN HYDRO_STATE!!! " << endl;
    };

    //===============================================
    // Destructor
    //===============================================
    hydro_state::~hydro_state() {
        cout << " HYDRO_STATE: ... closing hydro_state " << name << "... " << endl;
    };

    const char* hydro_state::CoutName() {
        return " HYDRO_STATE";
    }