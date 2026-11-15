#include "Maxwell_State.h"

    //===============================================
    // Constructor
    //===============================================
    maxwell_state::maxwell_state(Grid* grid_i, dumper* dump_i, const char* name_i) :
    matter_state(grid_i, dump_i, name_i) {
        N_fcts = 2;
        fct_list = new gf3d * [N_fcts];
        dump_list = new gf3d * [N_fcts];   // allow for N_fcts, but restrict loops to N_dump...
        N_dump = 0;                      // set in assemble_dump_list
        //
        int gf_counter = 0;
        //
        fct_list[gf_counter] = e_p.setup(grid, 1, "e_p", gf_counter, -1, -1, +1);
        gf_counter++;
        fct_list[gf_counter] = a_p.setup(grid, 1, "a_p", gf_counter, -1, -1, +1);
        gf_counter++;
        //
        // sanity check
        //
        if (gf_counter != N_fcts) cerr << " WRONG FUNCTION COUNT IN MAXWELL_STATE!!! " << endl;
    };

    //===============================================
    // Destructor
    //===============================================
    maxwell_state::~maxwell_state() {
        cout << " MAXWELL_STATE: ... closing maxwell_state " << name << "... " << endl;
    };

    const char* maxwell_state::CoutName() {
        return " MAXWELL_STATE";
    }