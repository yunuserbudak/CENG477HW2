#ifndef OBJECT_H
#define OBJECT_H
#include <vector>
#include "matrix.h"




class Vertex{
    public:
    Matrix Point;


    double color[3];

    Vertex(double x, double y ,double z, double w, double r ,double g, double b);


};












#endif