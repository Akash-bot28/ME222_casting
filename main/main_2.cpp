#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>

using namespace std;

//SOLID + LIQ 1 INTERFACE


int main() {

    // Stefan parameters for lead
    double k_s = 35.0;      // W/(m.k)
    double rho_s = 11340.0; // kg/m^3
    double Lh_s = 2.45e4;   // J/kg
    double C_s = 125;        // J/kg.k
    double alpha_s = k_s/(rho_s*C_s);

    double k_l = 16.0;      // W/(m.k)
    double rho_l = 10660.0; // kg/m^3
    double Lh_l = 2.45e4;   // J/kg
    double C_l = 150;        // J/kg.k
    double alpha_l = k_s/(rho_s*C_s);


    double T_m = 600.65;  // k 
    double T_r = 293.0;  



    // Parameters
    double L = 1.0;          // Rod length
    int N = 20;              // Number of grid points
    double dx = L / N;       // Grid spacing
    double dt =0.25*dx*dx/alpha_s;       // Time step
    int time_steps = 500;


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
    T[N-1]=T_r;
    
    
    ofstream file("solidification.csv");

    //Time loop
    for (int t = 0; t < time_steps; t++) {

        double time = t * dt;

        // SAVE CURRENT STATE before updating
        // Output current state
        
        for (int i = 0; i < N; i++) {
            file << time<<","<<T[i]<<"\n";
        }
       
    
        // solve heat eq in solid +liq
        for (int i = 1; i < N - 1; i++) {
            if(x[i]<s){
                //solid
                T_new[i] = T[i] + alpha_s * dt / (dx * dx) * (T[i+1] - 2.0*T[i] + T[i-1]);
                
            }
            else{
                T_new[i] = T[i] + alpha_l * dt / (dx * dx) * (T[i+1] - 2.0*T[i] + T[i-1]);
            }
        }
          
        // repply boundary conditions
        T_new[0] = T_r;
        T_new[N-1] = T_r;
        

        //interface index
        int i_s=int(s/dx);

        if (i_s <= 1 || i_s >= N-2) {
            cout << "Interface out of safe bounds: i_s = " << i_s << endl;
            break;
        }

        // temp gradient in x
        
        double dTdx_s = (T_m - T[i_s - 1]) / (s - x[i_s - 1]);
        double dTdx_l = (T[i_s + 1] - T_m) / (x[i_s + 1] - s);


        // stefan interface velocity
         double dsdt = (k_s * dTdx_s - k_l * dTdx_l) / (rho_s * Lh_s);

        cout << "s = " << s << "  i_s = " << i_s << endl;

        // new interface
        s=s+dsdt*dt;

        //new interface temp
        int new_i_s=int(s/dx);
        if (new_i_s >= 0 && new_i_s < N)
            T_new[new_i_s] = T_m;



        // Update temp for next time step
        T = T_new;



    }
    
    file.close();


    return 0;
}

