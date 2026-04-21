//SOLID + LIQ TWO INTERFACE FROM BOTH SIDE

#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;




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
    double alpha_l = k_l/(rho_l*C_l);


    double T_m = 600.65;  // k 
    double T_r = 293.0;  
    double T_initial=1.5*T_m;  // Initial liquid temperature of molten metal



    // Parameters
    double L = 1.0;          // Rod length
    int N = 50;              // Number of grid points
    double dx = L / N;       // Grid spacing
    double dt =0.25*dx*dx/alpha_s;       // Time step
    int time_steps = 1000;


    // Interface position (start at first grid point from boundaries)
    double s1 = 2*dx;   // Left interface
    double s2 = L-2*dx; // Right interface

    // // Check stability
    // double stability_limit = dx * dx / (2.0 * alpha);
    // if (dt > stability_limit) {
    //     std::cout << "Warning: dt too large! Max stable dt = " << stability_limit << "\n";
    // }

    // // Grid
    // vector<double> x(N);
    // for (int i = 0; i < N; i++) {
    //     x[i] = i * dx;
    // }
    
    // Initialize temperature
    vector<double> T(N, T_initial);
    vector<double> T_new(N);
    
    // Boundary conditions
    T[0] = T_r;
    T[N-1]=T_r;
    
    
    
    ofstream file("solidification.csv");

    //Time loop
    for (int t = 0; t < time_steps; t++) {

        double time = t * dt;

        // SAVE CURRENT STATE before updating
        // Output current state
        
        file << time;
        for (int i = 0; i < N; i++){
            file << "," << T[i];
        }
        file << "\n";
       
    
        // solve heat eq in solid +liq
        for (int i = 1; i < N - 1; i++) {

            double xi = i * dx;  // replaced x[i]
            double alpha;

            if(xi<s1 || xi>s2){
                alpha = alpha_s;
            }
            else{
                alpha = alpha_l;
            }

            T_new[i] = T[i] + alpha * dt / (dx * dx) * (T[i+1] - 2.0*T[i] + T[i-1]);   

        }
        // repply boundary conditions
        T_new[0] = T_r;
        T_new[N-1] = T_r;
        
        //interface index
        int i_s1=int(s1/dx);
        int i_s2=int(s2/dx);
      
        // // Safety clamp
        // i_s1 = max(2, min(i_s1, N-3));
        // i_s2 = max(2, min(i_s2, N-3));

        // Left interface
        double dTdx_s1_s = (T_m - T[i_s1 - 1]) /dx;;
        double dTdx_s1_l = (T[i_s1 + 1] - T_m) /dx;
        // Right interface
        double dTdx_s2_l = (T_m - T[i_s2 - 1]) /dx;
        double dTdx_s2_s = (T[i_s2 + 1] - T_m) /dx;
        // stefan interface velocity
        double ds1dt = (k_s * dTdx_s1_s - k_l * dTdx_s1_l) / (rho_s * Lh_s);
        double ds2dt = (k_l * dTdx_s2_l - k_s * dTdx_s2_s) / (rho_s * Lh_s);

        // // Limit interface speed (stability)
        // double max_speed = dx / dt;
        // ds1dt = max(-max_speed, min(ds1dt, max_speed));
        // ds2dt = max(-max_speed, min(ds2dt, max_speed));

        // new interface
        s1+= ds1dt * dt;
        s2+= ds2dt * dt;

        // Clamp within domain
        s1 = max(dx, s1);
        s2 = min(L - dx, s2);

        // Clamp interfaces (ADD THIS for stability)
        s1 = max(dx, min(s2 - dx, s1));
        s2 = min(L - dx, max(s1 + dx, s2));

        // stop loop
        if (s1 >= s2) {
            cout << "Fully solidified at time = " << time << endl;
            break;
        }
        //new interface temp
        int new_i_s1=int(s1/dx);
        int new_i_s2=int(s2/dx);

        // reapply interface temp
        if (new_i_s1 >= 0 && new_i_s1 < N)
            T_new[new_i_s1] = T_m;

        if (new_i_s2 >= 0 && new_i_s2 < N)
            T_new[new_i_s2] = T_m;

        // T_new[new_i_s1] = T_m;
        // T_new[new_i_s2] = T_m;

        // Update temp for next time step
        T = T_new;
    }
    file.close();
    return 0;
}

