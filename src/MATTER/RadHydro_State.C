#include "RadHydro_State.h"

    //===============================================
    // Constructor
    //===============================================
    radhydro_state::radhydro_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
    matter_state(grid_i, dump_i, name_i) {
        N_fcts = 9;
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
        fct_list[gf_counter] = tau_rad.setup(grid, 1, "tau_rad", gf_counter, +1, +1, +1);
        gf_counter++;
        fct_list[gf_counter] = S_rad_r.setup(grid, 1, "S_rad_r", gf_counter, -1, +1, +1);
        gf_counter++;
        fct_list[gf_counter] = S_rad_t.setup(grid, 1, "S_rad_t", gf_counter, +1, -1, -1);
        gf_counter++;
        fct_list[gf_counter] = S_rad_p.setup(grid, 1, "S_rad_p", gf_counter, -1, -1, +1);
        gf_counter++;
        //
        // sanity check
        //
        if (gf_counter != N_fcts) cerr << " WRONG FUNCTION COUNT IN RADHYDRO_STATE!!! " << endl;
    };
  
    //===============================================
    // Destructor
    //===============================================
    radhydro_state::~radhydro_state() {
        cout << " RADHYDRO_STATE: ... closing radhydro_state " << name << "... " << endl;
    };

    const char* radhydro_state::CoutName() {
        return " RADHYDRO_STATE";
    }
