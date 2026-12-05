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
    DepthBuffer=std::vector<std::vector<double>>(verRes,std::vector<double>(horRes,0));


    gaze.normalize();

}



Matrix ImageGenerator::generateCameraTransform(Camera camera1){
    
    Point3D u=crossProduct(camera1.gaze,camera1.up);
    u.normalize();
    Point3D v=crossProduct(u,camera1.gaze);
    v.normalize();
    Point3D w(-camera1.gaze.x, -camera1.gaze.y, -camera1.gaze.z);




    Matrix Transform(4,4);
    Transform.matrix[0][0]=1;
    Transform.matrix[1][1]=1;
    Transform.matrix[2][2]=1;
    Transform.matrix[3][3]=1;
    Transform.matrix[3][0]=-camera1.Position.x;
    Transform.matrix[3][1]=-camera1.Position.y;
    Transform.matrix[3][2]=-camera1.Position.z;

    Matrix Rotation(4,4);
    Rotation.matrix[3][3]=1;

    Rotation.matrix[0][0]=u.x;
    Rotation.matrix[0][1]=u.y;
    Rotation.matrix[0][2]=u.z;




    Rotation.matrix[1][0]=v.x;
    Rotation.matrix[1][1]=v.y;
    Rotation.matrix[1][2]=v.z;

    Rotation.matrix[2][0]=w.x;
    Rotation.matrix[2][1]=w.y;
    Rotation.matrix[2][2]=w.z;


    return matrixMultiply(Rotation, Transform);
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
        double vx, vy, vz;
        double ax = std::fabs(ux), ay = std::fabs(uy), az = std::fabs(uz);
        if(ax <= ay && ax <= az){
            vx = 0; vy = -uz; vz = uy;
        }
        else if(ay <= ax && ay <= az){
            vx = -uz; vy = 0; vz = ux;
        }
        else{
            vx = -uy; vy = ux; vz = 0;
        }
        double vlen = std::sqrt(vx * vx + vy * vy + vz * vz);
        vx /= vlen; vy /= vlen; vz /= vlen;

        double wx = uy * vz - uz * vy;
        double wy = uz * vx - ux * vz;
        double wz = ux * vy - uy * vx;

        Matrix B(4, 4);
        B.matrix[0][0] = ux; B.matrix[0][1] = uy; B.matrix[0][2] = uz;
        B.matrix[1][0] = vx; B.matrix[1][1] = vy; B.matrix[1][2] = vz;
        B.matrix[2][0] = wx; B.matrix[2][1] = wy; B.matrix[2][2] = wz;
        B.matrix[3][3] = 1;

        Matrix BInv(4, 4);
        for(int i = 0; i < 4; i++)
            for(int j = 0; j < 4; j++)
                BInv.matrix[i][j] = B.matrix[j][i];

        double rad = t.angle * M_PI / 180.0;
        double c = std::cos(rad), s = std::sin(rad);
        Matrix Rx(4, 4);
        Rx.matrix[0][0] = 1;
        Rx.matrix[1][1] = c; Rx.matrix[1][2] = -s;
        Rx.matrix[2][1] = s; Rx.matrix[2][2] = c;
        Rx.matrix[3][3] = 1;

        M = matrixMultiply(BInv, matrixMultiply(Rx, B));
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