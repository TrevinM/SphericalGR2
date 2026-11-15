// Tell emacs that this is -*-c++-*- mode
//================================================
//
// Class containing entire state of matter, i.e. collection
// of grid functions for dynamical matter variables
//
//================================================
#ifndef HYDRO_STATE_H
#define HYDRO_STATE_H


#include "gridfunction.h"
#include "Matter_State.h"
#include "Grid.h"
#include "dumper.h"

class hydro_state : public matter_state {
public:
    //
    // conserved fluid variables
    //  det_3D = \sqrt( \gamma / \hat \gamma )
    //
    //   D = det_3D W \rho_0
    //   S_r = det_3D W^2 \rho_0 h v_r
    //   S_t = det_3D W^2 \rho_0 h v_t / r 
    //   S_p = det_3D W^2 \rho_0 h v_p / (r sin \theta) 
    //   tau = det_3D (W^2 \rho_0 h - p) - W \rho_0)
    //
    gf3d D, tau, S_r, S_t, S_p;
    Grid* grid;
    dumper* dump;

    //===============================================
    // Constructor
    //===============================================
    hydro_state(Grid* grid_i, dumper* dump_i, const char* name_i);

    //===============================================
    // Destructor
    //===============================================
    ~hydro_state();

private:
    const char* CoutName() override;

};


#endif  /* HYDRO_STATE_H */
