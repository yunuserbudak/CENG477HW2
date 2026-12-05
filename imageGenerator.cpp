#define _USE_MATH_DEFINES
#include <cmath>
#include "imageGenerator.h"





Camera::Camera(CameraType type1, Point3D Position1, Point3D gaze1,
               Point3D up1, double left1, double right1, double bottom1,
               double top1, double near1, double far1, int horRes1, int verRes1)
{
    type = type1;
    Position = Position1;
    gaze = gaze1;
    up = up1;

    left = left1;
    right = right1;
    bottom = bottom1;
    top = top1;
    near = near1;
    far = far1;

    horRes = horRes1;
    verRes = verRes1;
    Image=std::vector<std::vector<Point3D>>(verRes,std::vector<Point3D>(horRes));
    DepthBuffer=std::vector<std::vector<double>>(verRes,std::vector<double>(horRes,0)); // TODO: initial depth value
}

Matrix ImageGenerator::generateTransformMatrix(Transformation t){
    Matrix M(4, 4);
    for(int i = 0; i < 4; i++) M.matrix[i][i] = 1;

    if(t.type == translation){
        M.matrix[0][3] = t.x;
        M.matrix[1][3] = t.y;
        M.matrix[2][3] = t.z;
    }
    if(t.type == scaling){
        M.matrix[0][0] = t.x;
        M.matrix[1][1] = t.y;
        M.matrix[2][2] = t.z;
    }
    if(t.type == rotation){
        double len = std::sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
        if(len == 0) return M;
        double ux = t.x / len, uy = t.y / len, uz = t.z / len;
        double rad = t.angle * M_PI / 180.0;
        double c = std::cos(rad), s = std::sin(rad), k = 1 - c;
        
        M.matrix[0][0] = c + ux * ux * k;
        M.matrix[0][1] = ux * uy * k - uz * s;
        M.matrix[0][2] = ux * uz * k + uy * s;
        M.matrix[1][0] = uy * ux * k + uz * s;
        M.matrix[1][1] = c + uy * uy * k;
        M.matrix[1][2] = uy * uz * k - ux * s;
        M.matrix[2][0] = uz * ux * k - uy * s;
        M.matrix[2][1] = uz * uy * k + ux * s;
        M.matrix[2][2] = c + uz * uz * k;
    }

    return M;
}

Matrix ImageGenerator::generateModelTransform(Object obj){
    Matrix M(4, 4);
    for(int i = 0; i < 4; i++) M.matrix[i][i] = 1;

    for(const Transformation &t : obj.transformations){
        M = matrixMultiply(generateTransformMatrix(t), M);
    }

    return M;
}