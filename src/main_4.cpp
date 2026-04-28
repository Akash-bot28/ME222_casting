//SOLID + LIQ TWO INTERFACE FROM BOTH SIDE

#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;


int main(){
    //Material property(Lead)
    double k_s = 35.0;      // W/(m.k)  Thermal conductivity
    double k_l = 16.0;  

    double rho_s = 11340.0; // kg/m^3
    double rho_l = 10660.0; // kg/m^3

    double C_s = 125;        // J/kg.k
    double C_l = 150;        // J/kg.k

    double alpha_s = k_s/(rho_s*C_s);    thermal diffusivity                     
    double alpha_l = k_l/(rho_l*C_l);

    double Lh = 2.45e4;   // J/kg   Latent heat of fusion

    double T_r = 293.0;    //K
    double T_m = 600.65; 
    double T_initial=1.5*T_m;  // Initial liquid temperature of molten metal


    // domain parameters

    double L = 1.0;   // rod length
    int N = 51;
    double dx = L/(N-1);
    double k=0.5;
    double dt = k*min((0.5*dx*dx)/alpha_s,(0.5*dx*dx)/alpha_l);
    int max_time=2000;

    // initial position of interface
    double s1 = dx;   // left interface
    double s2 = L-dx; // right interface

    // initial condition temperature
    vector<double> T(N,T_initial);
    vector<double> T_new(N);

    // boundary condition temperature
    T[0] = T_r;
    T[N-1]=T_r;

    ofstream file("cool.csv");
    ofstream file2("interface.csv");

    // time loop
    double time = 0.0;
    for(int t=0; t< max_time; t++){
    
        time = t*dt;

        // store current temp
        file<<time;
        for(int i=0; i<N; i++){
            file<<","<<T[i];
        }
        file <<"\n";

        // interface index
        int i_1=int(s1/dx);
        int i_2=int(s2/dx);

        // solve heat equation
        for(int i=1; i<N-1; i++){
            double xi=i*dx;
            double alpha;

            if(xi<s1 || xi>s2){
                alpha = alpha_s;   // this inequality might be causing fluctuation of slope of temp-vs-x graph near T_m
            }      
            else {
                alpha = alpha_l;
            }
            T_new[i] = T[i] + alpha*dt/(dx*dx) *(T[i+1]-2*T[i]+T[i-1]);
        }

        // reapply interface temperature in new interface 
        int new_i_1=int(s1/dx);
        int new_i_2=int(s2/dx);

        T_new[new_i_1] = T_m;
        T_new[new_i_2] = T_m;

        // reapply boundary condtion temperature
        T_new[0] = T_r;
        T_new[N-1] = T_r;

        // update temperature for the next time step
        T = T_new;

        

        // left interface
        double dTdx_1_s = (T_m-T[i_1-1])/dx;
        double dTdx_1_l = (T[i_1+1]-T_m)/dx;

        //right interface
        double dTdx_2_l = (T_m-T[i_2-1])/dx;
        double dTdx_2_s = (T[i_2+1]-T_m)/dx;

        // interface velocity
        double ds1dt = (k_s*dTdx_1_s - k_l*dTdx_1_l)/(rho_s*Lh);
        double ds2dt = -(k_l*dTdx_2_l - k_s*dTdx_2_s)/(rho_s*Lh);

        file2<<time<<","<<s1<<","<<s2<<"\n";
        // new interface
        s1 += ds1dt*dt;
        s2 += ds2dt*dt;

        // stop loop
        if (s1 >= s2) {
            cout << "Fully solidified at time = " << time << endl;
            break;
        }

        // // reapply interface temperature in new interface 
        // int new_i_1=int(s1/dx);
        // int new_i_2=int(s2/dx);

        // T_new[new_i_1] = T_m;
        // T_new[new_i_2] = T_m;

        // // reapply boundary condtion temperature
        // T_new[0] = T_r;
        // T_new[N-1] = T_r;

        // // update temperature for the next time step
        // T = T_new;
    }

    for(int t=0; t< max_time; t++){
        time=t*dt;
        file<<time;
        for(int i=0; i<N; i++){
            file<<","<<T[i];
        }
        file<<"\n";

    // heat equation
    for(int i=0; i<N; i++){
        T_new[i] = T[i] + alpha_s*dt/(dx*dx)*(T[i+1]-2*T[i]+T[i-1]);
    }

    // reapply boundary condition
    T_new[0] = T_r;
    T_new[N-1] = T_r;

    // update for next time step
    T = T_new;

    }

    cout<<"Fully cooled to room temperature at time = "<<time<<endl;
    file.close();
    file2.close();

    return 0;
}