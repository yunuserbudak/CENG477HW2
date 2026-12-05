include "object.h"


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