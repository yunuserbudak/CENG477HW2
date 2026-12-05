#include "object.h"
#include <cmath>

Vertex::Vertex(double x, double y ,double z, double w, double r ,double g, double b){
        Point=Matrix(4,1);
        Point[0][0]=x, Point[1][0]=y, Point[2][0]=z, Point[3][0]=w;
        color.x=r, color.y=g, color.z=b;  


}


Point3D::Point3D(x1,y1,z1){
    x=x1;
    y=y1;
    z=z1;
}

Point3D::Point3D(const Point3D &other){
    x=other.x;
    y=other.y;
    z=other.z;



}


double Point3D::magnitude() const {
        return std::sqrt(x*x + y*y + z*z);
}


void Point3D::normalize() {
    double mag = magnitude();

        if (mag == 0.0)
            return;

        x /= mag;
        y /= mag;
        z /= mag;
}

Point3D crossProduct(Point3D vector1, Point3D vector2){
    return Point3D(
        vector1.y * vector2.z - vector1.z * vector2.y,
        vector1.z * vector2.x - vector1.x * vector2.z,
        vector1.x * vector2.y - vector1.y * vector2.x
    );


}