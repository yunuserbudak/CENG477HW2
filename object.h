#ifndef OBJECT_H
#define OBJECT_H
#include <vector>
#include <array>
#include "matrix.h"
#include <stack>



class Point3D{
    public:
    double x, y, z;
    Point3D();
    Point3D(double x1, double y1, double z1);
    Point3D(const Point3D &other);
    double magnitude() const;
    void normalize();

    Point3D &operator=(const Point3D &other) = default;

};

Point3D crossProduct(Point3D vector1, Point3D vector2);



class Vertex{
    public:
    Matrix Point;


    Point3D color;

    Vertex(double x, double y ,double z, double w, double r ,double g, double b);


};


enum TransformationType{translation, scaling, rotation};

class Transformation{
    public:
    TransformationType type;
    double x, y, z;
    double angle;
};



class Object{
    public:
    std::vector<Vertex> vertices;                 
    std::vector<std::array<int,3>> triangles;     
    bool solid;                                   
    std::vector<Transformation> transformations;  
    std::stack<Matrix> modelTransform;

};





#endif