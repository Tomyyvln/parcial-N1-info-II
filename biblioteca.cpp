#include <iostream>
#include <math.h>
#include "biblioteca.h"

dron::dron(FILE*f, int n, int m) {
    tam=n;
    x=new double[tam];
    y=new double[tam];
    z=new double[tam];
    tiempo=new double[tam];
    velocidad=new double[tam];

    for(int i=0;i<tam;i++) {
        fread(&tiempo[i], sizeof(double), 1, f);
        fread(&x[i], sizeof(double), 1, f);
        fread(&y[i], sizeof(double), 1, f);
        fread(&z[i], sizeof(double), 1, f);
        
    }
    char nombre_archivo[20];
    sprintf(nombre_archivo, "dron%d.txt", m);
    txt=fopen(nombre_archivo, "w");
    fprintf(txt, "Dron %d\n", m);
}

void dron::time() {
    std::cout<<"Tiempo total: "<<tiempo[tam-1]-tiempo[0]<<std::endl;
    fprintf(txt, "Tiempo total: %lf\n", tiempo[tam-1]-tiempo[0]);
}
void dron::distancia() {
    double distancia=0;
    for(int i=1;i<tam;i++) {
        distancia+=sqrt(pow(x[i]-x[i-1],2)+pow(y[i]-y[i-1],2)+pow(z[i]-z[i-1],2));
    }
    std::cout<<"Distancia total: "<<distancia<<std::endl;
    fprintf(txt, "Distancia total: %lf\n", distancia);


}
void dron::velocidadmax() {
    double velocidadmax=0, distancia=0;
    for(int i=1;i<tam;i++) {
        velocidad[i]=sqrt(pow(x[i]-x[i-1],2)+pow(y[i]-y[i-1],2)+pow(z[i]-z[i-1],2))/(tiempo[i]-tiempo[i-1]);
        if(velocidad[i]>velocidadmax) {
            velocidadmax=velocidad[i];
        }
    }
    std::cout<<"Velocidad maxima: "<<velocidadmax<<std::endl;
    fprintf(txt, "Velocidad maxima: %lf\n", velocidadmax);
}
void dron::velocidadprom() {
    double velocidadprom=0, aux1=0.0, aux2=0.0, distancia=0;
    for(int i=1;i<tam;i++) {
        distancia+=sqrt(pow(x[i]-x[i-1],2)+pow(y[i]-y[i-1],2)+pow(z[i]-z[i-1],2));
    }
    velocidadprom=distancia/(tiempo[tam-1]-tiempo[0]);
    std::cout<<"Velocidad promedio: "<<velocidadprom<<std::endl;
    fprintf(txt, "Velocidad promedio: %lf\n", velocidadprom);

}
void dron::comparardistancia(dron &d1, dron &d2) {
    double tiempo_min = 0, x_min = 0, y_min = 0, z_min = 0;
    double min_dist_global = 99999999.0; 
  
    for(int i = 0; i < tam; i++) {

        double dist1 = sqrt(pow(x[i] - d1.x[i], 2) + pow(y[i] - d1.y[i], 2) + pow(z[i] - d1.z[i], 2));
        double dist2 = sqrt(pow(x[i] - d2.x[i], 2) + pow(y[i] - d2.y[i], 2) + pow(z[i] - d2.z[i], 2));
        double dist_min_instante = 0.0;
        
        if (dist1 < dist2) {
            dist_min_instante = dist1;
        } else {
            dist_min_instante = dist2;
        }
        if(dist_min_instante < min_dist_global) {
            min_dist_global = dist_min_instante;
            tiempo_min = tiempo[i];
            x_min = x[i];
            y_min = y[i];
            z_min = z[i];
        }
    }
    printf("Distancia minima a otro dron: %lf m en T= %lf s\n" , min_dist_global, tiempo_min);
    printf("Coordenadas de este dron en ese instante: X=%lf, Y=%lf, Z=%lf\n", x_min, y_min, z_min);
    fprintf(txt, "Distancia minima a otro dron: %lf m en T= %lf s\n", min_dist_global, tiempo_min);
    fprintf(txt, "Coordenadas de este dron en ese instante: X=%lf, Y=%lf, Z=%lf\n", x_min, y_min, z_min);

}
   
dron::~dron() {
    delete[] x;
    delete[] y;
    delete[] z;
    delete[] tiempo;
    delete[] velocidad;
    fclose(txt);
}