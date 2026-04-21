
/*
Initialize grid
Initialize temperature field
Initialize interface position

FOR each time step:
    1. Solve heat equation in both regions
    2. Compute temperature gradients at interface
    3. Update interface position (Stefan condition)
    4. Enforce boundary conditions
    5. Update phase regions
    6. Store results
END



grid : grid_1D.cpp  : Fixed grid method, uniform , track nodes for solid and liquid, use interpolation

physics:heat_solver_1D.cpp    : implicit(backward Euler or Crank-Nicolson) or explicit
        interface_tracked.cpp : Explicit interface update(s n+1 = c n +det-t * velocity)
        boundary_cond.cpp     : t at interface =T-melting
        stefan_solver.cpp     : stefans condition

numerical methods:  derivatives.cpp : central/forward/backward difference for temperature gradient  
                    interpolation.cpp : linear interpolation as interface wont be exactly at nodes
                    stability.cpp

data: field.cpp : temperature array, phase inicator(sol/liq), interface position

output: output.cpp  : temp vs x, interface position vs t


*/

// include other modules


#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>

using namespace std;


int main() {

    // Stefan parameters for lead
    double k = 35.0;      // W/(m.k)
    double rho = 11340.0; // kg/m^3
    double Lh = 2.45e4;   // J/kg
    double C = 125;        // J/kg.k
    double alpha = k/(rho*C);
    double T_m = 600.65;  // k 
    double T_r = 293.0;  



    // Parameters
    double L = 1.0;          // Rod length
    int N = 100;              // Number of grid points
    double dx = L / N;       // Grid spacing
    double dt =0.25*dx*dx/alpha;       // Time step
    int time_steps = 14000;


    // Interface position
    double s = 0.3;   // initial interface


    // // Check stability
    // double stability_limit = dx * dx / (2.0 * alpha);
    // if (dt > stability_limit) {
    //     std::cout << "Warning: dt too large! Max stable dt = " << stability_limit << "\n";
    // }
    
    // Initialize temperature (20°C everywhere)
    vector<double> T(N, T_m);
    vector<double> T_new(N);
    
    // Grid
    vector<double> x(N);
    for (int i = 0; i < N; i++) {
        x[i] = i * dx;
    }


    // Boundary conditions
    T[0] = T_r;
    
    
    ofstream file("solidification.csv");
    ofstream file_2("s.csv");

    for (int j = 0; j < time_steps; j++) {

        double time = j * dt;

        // SAVE CURRENT STATE before updating
        // Output current state
        file << time;
        for (int i = 0; i < N; i++) {
            file << ","<<T[i];
        }
        file << "\n";
    
        // solve heat eq in solid
        for (int i = 1; i < N - 1; i++) {
            if(x[i]<s){
                T_new[i] = T[i] + alpha * dt / (dx * dx) * (T[i+1] - 2.0*T[i] + T[i-1]);
                
            }
            else{
                T[i]=T_m;
            }
        }
          
        // repply boundary conditions
        T_new[0] = 293;
        T_new[N-1] = T_m;
        

        //interface index
        int i_s=int(s/dx);

        // temp gradient in x
        double x_im1=x[i_s-1]; // distance just before interface

        double dTdx=(T_m-T[i_s-1])/(s-x[i_s-1]);

        // stefan interface velocity
        double dsdt = k*dTdx/(rho*Lh);

        // new interface
        s=s+dsdt*dt;

        file_2<<s<<"\n";

        //new interface temp
        int new_i_s=int(s/dx);
        
        T_new[new_i_s]=T_m;


        // Update temp for next time step
        T = T_new;



    }
    
    file.close();


    return 0;
}



