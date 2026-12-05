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