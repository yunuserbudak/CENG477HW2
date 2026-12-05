#include "object.h"


Vertex::Vertex(double x, double y ,double z, double w, double r ,double g, double b) : Point(4,1){
        Point.matrix[0][0]=x, Point.matrix[1][0]=y, Point.matrix[2][0]=z, Point.matrix[3][0]=w;
        color.x=r, color.y=g, color.z=b;


}


Point3D::Point3D(){
    x=0;
    y=0;
    z=0;
}

Point3D::Point3D(double x1, double y1, double z1){
    x=x1;
    y=y1;
    z=z1;
}

Point3D::Point3D(const Point3D &other){
    x=other.x;
    y=other.y;
    z=other.z;



}