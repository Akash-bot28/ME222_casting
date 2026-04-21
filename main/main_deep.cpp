//SOLID + LIQ TWO INTERFACE FROM BOTH SIDE - SIMPLIFIED
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <algorithm>

using namespace std;

int main() {
    // Stefan parameters for lead
    double k_s = 35.0;      // W/(m.K)
    double rho_s = 11340.0; // kg/m^3
    double Lh_s = 2.45e4;   // J/kg
    double C_s = 125;       // J/(kg.K)
    double alpha_s = k_s/(rho_s*C_s);
    double k_l = 16.0;      // W/(m.K)
    double rho_l = 10660.0; // kg/m^3
    double C_l = 150;       // J/(kg.K)
    double alpha_l = k_l/(rho_l*C_l);
    double T_m = 600.65;    // K 
    double T_r = 293.0;     // K
    double T_initial = 1.5 * T_m;
    
    // Parameters
    double L = 1.0;
    int N = 100;
    double dx = L / N;
    double dt = 0.25 * dx * dx / alpha_s;
    int max_steps = 5000;
    
    // Interface positions (start near boundaries)
    double s1 = 2 * dx;
    double s2 = L - 2 * dx;
    
    // Initialize temperature (all liquid at high temp)
    vector<double> T(N, T_initial);
    vector<double> T_new(N);
    
    // Boundary conditions (walls at room temp)
    T[0] = T_r;
    T[N-1] = T_r;
    
    ofstream file("solidification.csv");
    file << "Time";
    for (int i = 0; i < N; i++) file << ",T_" << i;
    file << ",s1,s2\n";
    
    // Time loop
    for (int t = 0; t < max_steps; t++) {
        double time = t * dt;
        
        // Output
        file << time;
        for (int i = 0; i < N; i++) file << "," << T[i];
        file << "," << s1 << "," << s2 << "\n";
        
        // Check if fully solidified
        if (s1 >= s2 - dx) {
            cout << "Fully solidified at time = " << time << " s" << endl;
            break;
        }
        
        // Solve heat equation
        for (int i = 1; i < N - 1; i++) {
            double xi = i * dx;
            double alpha;
            
            // Phase change happens automatically based on temperature and position
            if (T[i] <= T_m && (xi < s1 || xi > s2)) {
                alpha = alpha_s;  // Solid region
            } else {
                alpha = alpha_l;  // Liquid region
            }
            
            T_new[i] = T[i] + alpha * dt/(dx*dx) * (T[i+1] - 2*T[i] + T[i-1]);
        }
        
        // Boundary conditions
        T_new[0] = T_r;
        T_new[N-1] = T_r;
        
        // Update interfaces using Stefan condition
        int i_s1 = max(1, min(N-2, (int)(s1/dx)));
        int i_s2 = max(1, min(N-2, (int)(s2/dx)));
        
        // Left interface gradients
        double dTdx_s1_s = (T_m - T[i_s1 - 1]) / dx;
        double dTdx_s1_l = (T[i_s1 + 1] - T_m) / dx;
        
        // Right interface gradients
        double dTdx_s2_l = (T_m - T[i_s2 - 1]) / dx;
        double dTdx_s2_s = (T[i_s2 + 1] - T_m) / dx;
        
        // Stefan condition (only move if temperature is at T_m)
        if (T[i_s1] >= T_m - 1e-6) {
            double ds1dt = (k_s * dTdx_s1_s - k_l * dTdx_s1_l) / (rho_s * Lh_s);
            s1 += ds1dt * dt;
            s1 = max(dx, min(s2 - dx, s1));
        }
        
        if (T[i_s2] >= T_m - 1e-6) {
            double ds2dt = (k_l * dTdx_s2_l - k_s * dTdx_s2_s) / (rho_s * Lh_s);
            s2 += ds2dt * dt;
            s2 = min(L - dx, max(s1 + dx, s2));
        }
        
        // Set interface temperature to melting point
        int new_i_s1 = (int)(s1/dx);
        int new_i_s2 = (int)(s2/dx);
        if (new_i_s1 >= 0 && new_i_s1 < N) T_new[new_i_s1] = T_m;
        if (new_i_s2 >= 0 && new_i_s2 < N) T_new[new_i_s2] = T_m;
        
        // Update temperature
        T = T_new;
    }
    
    file.close();
    cout << "Simulation completed. Results saved to solidification.csv" << endl;
    return 0;
}