#include "Stepper.h"
#include "Container.h"

//===========================================================
// Base class for all stepers to implement
//===========================================================
Stepper::Stepper(int registers, int stages, int index) :
    registers(registers), stages(stages), indexing_from(index) {

    b = VecDoub(stages + indexing_from, 0.);
    c = VecDoub(stages + indexing_from, 0.);
    
    k_state = new state * [registers + indexing_from];
    k_matter = new matter_state * [registers + indexing_from];

    inter_state = Container::manager->Inter();
    // inter_state->assemble_dump_list("Dump_List");
    inter_matter = Container::matter->Inter();
}

Stepper::~Stepper() {
    for (int r=0; r < registers + indexing_from; r++) {
        delete k_state[r];
        delete k_matter[r];
    }
    delete[] k_state;
    delete[] k_matter;

    delete inter_state;
    delete inter_matter;
}

//===========================================================
// Lower Memory implementation that only uses previous k state  
// Works for the 'classic' RK4 tableau                          
// 
// k_0 is the derivs register
// k_1 is the accumulation (updates) register
//===========================================================
SimpleStepper::SimpleStepper(int stages, int index) : Stepper(2, stages, index) {
    k_state[0] = new state(Container::grid, Container::dump, "derivs");
    k_state[1] = new state(Container::grid, Container::dump, "accumulator");

    k_matter[0] = Container::matter->Setup("derivs");
    k_matter[1] = Container::matter->Setup("accumulator");

    k_state[1]->equals(Container::manager->Last());
    k_matter[1]->equals(Container::matter->Last());

    // Derivs will always get stored in k_0
    Container::manager->Derivs(k_state[0]);
    Container::matter->Derivs(k_matter[0]); 

}

void SimpleStepper::Step(double& t, double& tau_c) {
    h = Container::manager->TimeStep();

    // Calculate the intermediate state and its derivatives
    for (int s=indexing_from; s < stages + indexing_from; s++) {

        // intermediate state from previous k value
        if  (c[s] != 0) {
            inter_state->add(Container::manager->Last(), h * c[s], k_state[0]);
            inter_matter->add(Container::matter->Last(), h * c[s], k_matter[0]);
        }

        // State and Curvature
        inter_state->fill_ghosts();
        if (Container::manager->Char_OB() == 1) inter_state->char_OB(Container::manager->Last(), h * c[s]);

        Container::manager->curve->Update(inter_state);

        // Matter and ADM
        inter_matter->fill_ghosts();
        inter_matter->char_OB(Container::matter->Last(), h * c[s]);

        Container::matter->ADM_Sources(inter_state, Container::manager->curve);

        // Calculate derivatives
        Container::manager->Compute_RHS(t + h * c[s]);
        Container::matter->Compute_RHS(inter_state, Container::manager->curve, t + h * c[s]);

        // Add to the accumulation register
        if (b[s] != 0) {
            k_state[1]->add(h * b[s], k_state[0]);
            k_matter[1]->add(h * b[s], k_matter[0]);
            tau_c += inter_state->lapse(0.0, Container::grid->N_ghosts(), Container::grid->N_ghosts()) * h * b[s];
        }
    }

    // intermediate state is set to the accumulation/updates state
    inter_state->equals(k_state[1]);
    inter_matter->equals(k_matter[1]);

    if (Container::manager->Sigma() == 1) {
        Container::manager->Rescale_Metric(inter_state);
        Container::manager->Remove_Trace(inter_state);
    }

    // State and Curvature
    inter_state->fill_ghosts();
    if (Container::manager->Char_OB() == 1) inter_state->char_OB(Container::manager->Last(), h);

    Container::manager->curve->Update(inter_state);

    // Matter and ADM
    inter_matter->fill_ghosts();
    inter_matter->char_OB(Container::matter->Last(), h);

    Container::matter->ADM_Sources(inter_state, Container::manager->curve);

    // Finalize the Step
    Container::manager->Last()->equals(inter_state);
    Container::matter->Last()->equals(inter_matter);

    t += h;
}


//===========================================================
// Full Butcher Tableau implementation
// 
// Works with any explicit Runge-Katta scheme
//===========================================================
FullRegister::FullRegister(int stages, int index) : Stepper(stages, stages, index) {
    for (int r=0 ; r < registers + indexing_from; r++ ) {
        ostringstream k_name;
        k_name << "k_" << r;
        const std::string& tmp = k_name.str();

        k_state[r] = new state(Container::grid, Container::dump, tmp.c_str());
        k_matter[r] = Container::matter->Setup(tmp.c_str());
    }
    a = MatDoub(stages + indexing_from, stages + indexing_from - 1, 0.);
}

void FullRegister::Step(double& t, double& tau_c) {
    h = Container::manager->TimeStep();

    // Calculate the intermediate state and its derivatives
    for (int s=indexing_from; s < stages + indexing_from; s++) {
        // Calculate the intermediate state 
        inter_state->equals(Container::manager->Last());
        inter_matter->equals(Container::matter->Last());

        for (int r=indexing_from; r < s; r++) {
            if (a[s][r] != 0) {
                inter_state->add(h * a[s][r], k_state[r]);
                inter_matter->add(h * a[s][r], k_matter[r]);
            }
        }

        // Store derivatives in the stage index
        Container::manager->Derivs(k_state[s]);
        Container::matter->Derivs(k_matter[s]);

        // State and Curvature
        inter_state->fill_ghosts();
        if (Container::manager->Char_OB() == 1) inter_state->char_OB(Container::manager->Last(), h * c[s]);

        Container::manager->curve->Update(inter_state);

        // Matter and ADM
        inter_matter->fill_ghosts();
        inter_matter->char_OB(Container::matter->Last(), h * c[s]);

        Container::matter->ADM_Sources(inter_state, Container::manager->curve);

        // Calculate derivatives
        Container::manager->Compute_RHS(t + h * c[s]);
        Container::matter->Compute_RHS(inter_state, Container::manager->curve, t + h * c[s]);

        // inter_state->dump_fcts(t, tau_c, s, "_inter");
        // k_state[s]->assemble_dump_list("Dump_List");
        // k_state[s]->dump_fcts(t, tau_c, s, "_k");
        // cout << "DEBUG: Dumping " << s << endl;

    }

    inter_state->equals(Container::manager->Last());
    inter_matter->equals(Container::matter->Last());

    // final state from b[] values
    for (int r=indexing_from; r < registers + indexing_from; r++) {
        if (b[r] != 0) {
            // cout << "DEBUG: h * b[" << r << "]: " << h * b[r] << endl;
            inter_state->add(h * b[r], k_state[r]);
            inter_matter->add(h * b[r], k_matter[r]);
        }                
    }

    // Updating trace and metric before calculating derivs
    if (Container::manager->Sigma() == 1) {
        Container::manager->Rescale_Metric(inter_state);
        Container::manager->Remove_Trace(inter_state);
    }

    // State and Curvature
    inter_state->fill_ghosts();
    if (Container::manager->Char_OB() == 1) inter_state->char_OB(Container::manager->Last(), h);

    Container::manager->curve->Update(inter_state);

    // Matter and ADM
    inter_matter->fill_ghosts();
    inter_matter->char_OB(Container::matter->Last(), h);

    Container::matter->ADM_Sources(inter_state, Container::manager->curve);

    // Finalize the step
    Container::manager->Last()->equals(inter_state);
    Container::matter->Last()->equals(inter_matter);
    
    tau_c += inter_state->lapse(0.0, Container::grid->N_ghosts(), Container::grid->N_ghosts()) * h;
    t += h;
    // cout << "DEBUG: DONE STEP" << endl;
}

