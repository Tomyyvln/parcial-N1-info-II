#include <iostream>
#include <math.h>
#pragma once

class dron {
    private:
        double *x;
        double *y;
        double *z;
        double *tiempo;
        FILE *txt;
        double *velocidad;
        int tam;

    public:
    dron(FILE *f,int n, int m);
    void time();
    void distancia();
    void velocidadmax();
    void velocidadprom();
    ~dron();
    void comparardistancia(dron &d1 , dron &d2);

};