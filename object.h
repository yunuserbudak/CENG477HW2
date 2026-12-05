#ifndef OBJECT_H
#define OBJECT_H
#include <vector>
#include "matrix.h"
#include <stack>



class Point3D{
    public:
    double x, y, z;
    Point3D(x1,y1,z1);
    Point3D(const Point3D &other);
    double magnitude() const;
    void normalize();
}

Point3D crossProduct(Point3D vector1, Point3D vector2);



class Vertex{
    public:
    Matrix Point;


    Point3D color;

    Vertex(double x, double y ,double z, double w, double r ,double g, double b);


};






class Object{
    public:
    std::vector<Vertex> vertices;
    std::stack<Matrix> modelTransform;

}





#endif