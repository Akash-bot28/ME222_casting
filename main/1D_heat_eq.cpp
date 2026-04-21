#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>

using namespace std;


int main() {
    // Parameters
    double alpha = 0.01;      // Thermal diffusivity
    double L = 1.0;          // Rod length
    int N = 20;              // Number of grid points
    double dx = L / N; // Grid spacing
    double dt =0.25*dx*dx/alpha;       // Time step
    int time_steps = 200;

    
    // // Check stability
    // double stability_limit = dx * dx / (2.0 * alpha);
    // if (dt > stability_limit) {
    //     std::cout << "Warning: dt too large! Max stable dt = " << stability_limit << "\n";
    // }
    
    // Initialize temperature (20°C everywhere)
    vector<double> T(N, 20.0);
    vector<double> T_new(N);
    
    // Boundary conditions
    T[0] = 100.0;
    T[N-1] = 100.0;
    
    ofstream file("data.csv");


    for (int j = 0; j < time_steps; j++) {

        double time = j * dt;
        // SAVE CURRENT STATE before updating
        // Output current state
        file << time;
        for (int i = 0; i < N; i++) {
            file <<","<< T[i];
        }
        file << "\n";
    
        // Update interior nodes
        for (int i = 1; i < N - 1; i++) {
            T_new[i] = T[i] + alpha * dt / (dx * dx) * (T[i+1] - 2.0*T[i] + T[i-1]);
        }
          
        // Apply boundary conditions
        T_new[0] = 100.0;
        T_new[N-1] = 100.0;

        // Update for next time step
        T = T_new;



    }
    
    file.close();


    return 0;
}