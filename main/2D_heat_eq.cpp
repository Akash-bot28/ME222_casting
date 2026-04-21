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
    int N = 20;              // Number of grid points in x
    int M = 20;            // number of grid points in y
    double dx = L / N; // Grid spacing
    double dy = L/N;
    double dt =0.25*dx*dx/alpha;       // Time step
    int time_steps = 200;

    
    // // Check stability
    // double stability_limit = dx * dx / (2.0 * alpha);
    // if (dt > stability_limit) {
    //     std::cout << "Warning: dt too large! Max stable dt = " << stability_limit << "\n";
    // }
    
    // Initialize temperature (20°C everywhere)
    vector<vector<double>> T(N, vector<double>(M,20.0));
    vector<vector<double>> T_new(N,vector<double>(M));

    
    // Boundary conditions all edge 100
    for (int i=0; i<N; i++){
        T[i][0]=100.0;        //bottom
        T[i][M-1]=100.0;      //top
    }

    for (int j=0; j<M; j++){
        T[0][j]=100.0;        //left
        T[N-1][j]=100.0;      //right
    }
    
    
    ofstream file("data2D.csv");

    //Time loop
    for (int t = 0; t < time_steps; t++) {

        double time = t * dt;
        // SAVE CURRENT STATE before updating
        // Output current state

        for(int i=0; i<N; i++){
            for(int j=0; j<M; j++){
                file<<time<<","<<i<<","<<j<<","<<T[i][j]<<"\n";
            }
        }

    
        // Update interior nodes
        for (int i = 1; i < N - 1; i++) {
            for (int j = 1; j < M - 1; j++) {
                T_new[i][j] = T[i][j] +alpha * dt / (dx * dx) *(T[i+1][j] + T[i-1][j] -4.0*T[i][j] +T[i][j+1] + T[i][j-1] );
        }
    }

          
        // reapply boundary conditions
        for (int i = 0; i < N; i++) {
            T_new[i][0] = 100.0;
            T_new[i][M-1] = 100.0;
        }

        for (int j = 0; j < M; j++) {
            T_new[0][j] = 100.0;
            T_new[N-1][j] = 100.0;
        }
        
        // Update for next time step
        T = T_new;



    }
    
    file.close();


    return 0;
}