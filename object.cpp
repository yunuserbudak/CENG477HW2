include "object.h"


Vertex::Vertex(double x, double y ,double z, double w, double r ,double g, double b){
        Point=Matrix(4,1);
        Point[0][0]=x, Point[1][0]=y, Point[2][0]=z, Point[3][0]=w;
        color[0]=r, color[1]=g, color[2]=b;  


}