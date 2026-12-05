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
    Image=std::vector<std::vector<Point3D>>(verRes,std::vector<Point3D>(0,horRes));
    DepthBuffer=std::vector<std::vector<double>>(verRes,std::vector<double>(0,horRes));


    gaze.normalize();

}



Matrix generateCameraTransform(Camera camera1){
    
    Point3D u=crossProduct(camera1.gaze,camera1.up);
    u.normalize();
    Point3D v=crossProduct(u,camera1.gaze);
    v.normalize;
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
    Image=std::vector<std::vector<Point3D>>(verRes,std::vector<Point3D>(horRes));
    DepthBuffer=std::vector<std::vector<double>>(verRes,std::vector<double>(horRes,0)); // TODO: initial depth value
}