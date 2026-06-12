#include <iostream>
#include "biblioteca.h"

int main() {
    int tam=0;
    FILE *f=fopen("trajectory_1.dat","rb");
    if (f==NULL) {
        std::cout<<"Error al abrir el archivo"<<std::endl;
        return 1;
    }
    fseek(f,0,SEEK_END);
    tam=ftell(f)/sizeof(double);
    tam= tam/4;
    fseek(f,0,SEEK_SET);
    dron d1(f, tam, 1);
    d1.time();
    d1.distancia();
    d1.velocidadmax();
    d1.velocidadprom();
    fclose(f);


    f=fopen("trajectory_2.dat","rb");
    if (f==NULL) {
        std::cout<<"Error al abrir el archivo"<<std::endl;
        return 1;
    }
    fseek(f,0,SEEK_END);
    tam=ftell(f)/sizeof(double);
    tam= tam/4;
    fseek(f,0,SEEK_SET);
    dron d2(f, tam, 2);
    d2.time();
    d2.distancia();
    d2.velocidadmax();
    d2.velocidadprom();
    fclose(f);

    f=fopen("trajectory_3.dat","rb");
    if (f==NULL) {
        std::cout<<"Error al abrir el archivo"<<std::endl;
        return 1;
    }
    fseek(f,0,SEEK_END);
    tam=ftell(f)/sizeof(double);
    tam= tam/4;
    fseek(f,0,SEEK_SET);
    dron d3(f, tam, 3);
    d3.time();
    d3.distancia(); 
    d3.velocidadmax();
    d3.velocidadprom();
    fclose(f);

d1.comparardistancia(d2, d3);
d2.comparardistancia(d1, d3); 
d3.comparardistancia(d1, d2);
}