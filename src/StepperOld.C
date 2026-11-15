#include "Stepper.h"
#include "Container.h"

//===========================================================
// Base class for all stepers to implement
//===========================================================
Stepper::Stepper(int registers, int stages, int index) :
    registers(registers), stages(stages), indexing_from(index) {

    // Adding an extra element to the end of the c vector
    // This wil always be set to one, it is used to calculate the end of the step
    b = VecDoub(stages + indexing_from, 0.);
    c = VecDoub(stages + indexing_from + 1, 0.);
    c[stages+indexing_from] = 1.;
    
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

    k_state[1]->equals(Container::manager->last);
    k_matter[1]->equals(Container::matter->Last());

    // Derivs will always get stored in k_0
    Container::manager->Derivs(k_state[0]);
    Container::matter->Derivs(k_matter[0]); 

}

void SimpleStepper::Step(double& t, double& tau_c) {
    h = Container::manager->TimeStep();

    // Calculate k_0 at the beginning here, then calculate it at the end of each step
    // so that it is ready for the next step.
    if (true) {
        inter_state->equals(Container::manager->Last());
        inter_matter->equals(Container::matter->Last());

        // State and Curvature
        inter_state->fill_ghosts();
        Container::manager->curve->Update(inter_state);

        // Matter and ADM
        inter_matter->fill_ghosts();
        Container::matter->ADM_Sources(inter_state, Container::manager->curve);

        Container::manager->Compute_RHS(t);
        Container::matter->Compute_RHS(inter_state, Container::manager->curve, t);      
    }

    // Add to the accumulation register
    k_state[1]->add(inter_state, h * b[indexing_from], k_state[0]);
    k_matter[1]->add(inter_matter, h * b[indexing_from], k_matter[0]);
    tau_c += inter_state->lapse(0.0, Container::grid->N_ghosts(), Container::grid->N_ghosts()) * h * b[indexing_from];

    // So we begin with the second stage, and we do one additional stage at the end to
    // calculate the resulting state and its derivatives
    for (int s=indexing_from + 1; s < stages + indexing_from + 1; s++) {

        // Calculate the intermediate state 
        if (s < stages + indexing_from) {
            // intermediate state from previous k value
            inter_state->add(Container::manager->Last(), h * c[s], k_state[0]);
            inter_matter->add(Container::matter->Last(), h * c[s], k_matter[0]);
        } else {
            // intermediate state is set to the accumulation/updates state
            inter_state->equals(k_state[1]);
            inter_matter->equals(k_matter[1]);

            if (Container::manager->Sigma() == 1) {
                Container::manager->Rescale_Metric(inter_state);
                Container::manager->Remove_Trace(inter_state);
            }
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

        if ( s < stages + indexing_from) {
            // Add to the accumulation register (skip on final calculation for now)
            k_state[1]->add(h * b[s], k_state[0]);
            k_matter[1]->add(h * b[s], k_matter[0]);
            tau_c += inter_state->lapse(0.0, Container::grid->N_ghosts(), Container::grid->N_ghosts()) * h * b[s];
        }
    }
    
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

    // Calculate k_0 at the beginning here, then calculate it at the end of each step
    // so that it is ready for the next step.
    if (true) {
        inter_state->equals(Container::manager->Last());
        inter_matter->equals(Container::matter->Last());

        // Store derivatives in the first index
        Container::manager->Derivs(k_state[indexing_from]);
        Container::matter->Derivs(k_matter[indexing_from]);

        Container::manager->Compute_RHS(t);
        Container::matter->Compute_RHS(inter_state, Container::manager->curve, t);   

        k_state[indexing_from]->assemble_dump_list("Dump_List");
        k_state[indexing_from]->dump_fcts(t, tau_c, indexing_from, "_k");
    }

    // So we begin with the second stage, and we do one additional stage at the end to
    // calculate the resulting state and its derivatives
    for (int s=indexing_from + 1; s < stages + indexing_from + 1; s++) {
        // Calculate the intermediate state 
        inter_state->equals(Container::manager->Last());
        inter_matter->equals(Container::matter->Last());
        if (s < stages + indexing_from) {
            // intermediate state from a[][] values
            for (int r=indexing_from; r < s; r++) {
                if (a[s][r] != 0) {
                    inter_state->add(h * a[s][r], k_state[r]);
                    inter_matter->add(h * a[s][r], k_matter[r]);
                }
            }
            // Store derivatives in the stage index
            Container::manager->Derivs(k_state[s]);
            Container::matter->Derivs(k_matter[s]);
        } else {
            // final state from b[] values
            for (int r=indexing_from; r < registers + indexing_from; r++) {
                if (b[r] != 0) {
                    cout << "h * b[" << r << "]: " << h * b[r] << endl;
                    inter_state->add(h * b[r], k_state[r]);
                    inter_matter->add(h * b[r], k_matter[r]);
                }                
            }
            // Store derivatives in the first index for next step
            Container::manager->Derivs(k_state[indexing_from]);
            Container::matter->Derivs(k_matter[indexing_from]);

            // Updating trace and metric before calculating derivs
            if (Container::manager->Sigma() == 1) {
                Container::manager->Rescale_Metric(inter_state);
                Container::manager->Remove_Trace(inter_state);
            }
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

        inter_state->dump_fcts(t, tau_c, s, "_inter");
        // k_state[s]->assemble_dump_list("Dump_List");
        // k_state[s]->dump_fcts(t, tau_c, s, "_k");
        cout << "DEBUG: Dumping " << s << endl;

    }

    // Finalize the step
    Container::manager->Last()->equals(inter_state);
    Container::matter->Last()->equals(inter_matter);
    
    tau_c += inter_state->lapse(0.0, Container::grid->N_ghosts(), Container::grid->N_ghosts()) * h;
    t += h;
    cout << "DONE STEP" << endl;

}

