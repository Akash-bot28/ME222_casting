#include <iostream>
#include <cmath>
#include <vector>
#include <fstream>
using namespace std;

int main(){

  double t_s= 10000;
  double t_c = 22000;
  double s1 = 0.05;
  double s2 = 0.95;
  double dx = 0.01;
  double count = 0;
  double k =35.0;
  double rho = 11340.0;
  double L = 2.45e4;
  double c = 125;
  double a = k/(rho*c);
  double dt = 0.45*(dx*dx)/a;

int n = 1/dx;
cout << n;
vector <double> u(n,1.5*600.65);
vector <double> u_new = u;

 vector<double> x(n,0);
  for(int i = 1; i < n; i++){
    x[i] = x[i-1] + dx;
  }

ofstream file("s3.csv");

while((count < t_s) && (s1 < s2)){
  
    u_new = u;

    for(int j = 1; j < n-1; j++){
            u_new[j] = u[j] + a*dt/(dx*dx)*(u[j-1] + u[j+1] - 2*u[j]);   
    }
    u_new[0] = 293;
    u_new[n-1] = 293;
    int i_s1 = s1/dx;
    int i_s2 = s2/dx;
    u_new[i_s1] = 600.65; 
    u_new[i_s2] = 600.65;
    u = u_new;
  for(int m = 0; m < n; m++){
             if(m != n-1){
               file << u[m]<<",";
             }
             else{
               file << u[m];
             }  
  }
 file <<"\n";
 
 s1 = s1 + k/(rho*L)*dt/(2*dx)*(u[i_s1+1] - u[i_s1-1]);
 s2 = s2 + k/(rho*L)*dt/(2*dx)*(u[i_s2+1]-u[i_s2-1]);
 cout <<s1<<"\n";

 count = count + dt;
}

count = 0;

while(count < t_c){
  u_new = u;

    for(int j = 1; j < n-1; j++){
            u_new[j] = u[j] + a*dt/(dx*dx)*(u[j-1] + u[j+1] - 2*u[j]);   
    }
    u_new[0] = 293;
    u_new[n-1] = 293;
    u = u_new; 

 for(int p = 0; p < n; p++){
             if(p != n-1){
               file << u[p]<<",";
             }
             else{
               file << u[p];
             }  
  }
 file <<"\n";
 
count = count + dt;
}

file.close();
return 0;

}