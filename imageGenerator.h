#ifndef IMAGE_H
#define IMAGE_H

#include <vector>
#include <string>
#include "object.h"
#include "matrix.h"

enum CameraType{perspective,orthographic};


class Camera{
    public:
    CameraType type;
    Point3D Position;
    Point3D gaze;
    Point3D up;
    double left,right,bottom,top,near,far;
    int horRes, verRes;
    std::string outputName;
    std::vector<std::vector<Point3D>>  Image;        
    std::vector<std::vector<double>>  DepthBuffer;   

    Camera(CameraType type1,Point3D Position1,Point3D gaze1,Point3D up1,double left, double right, double bottom, double top, double near, double far, int horRes, int verRes);


};


class ImageGenerator{
    public:
    std::vector<Camera> CameraList;
    std::vector<Object> objects;
    Point3D backgroundColor;
    bool cullingEnabled;

    
    bool loadScene(const std::string &fileName);
    bool writePPM(const Camera &camera1);

<<<<<<< HEAD
    Matrix generateCameraTransform(Camera camera1);
=======
    Matrix generateTransformMatrix(Transformation t);  
    Matrix generateModelTransform(Object obj);          
    Matrix generateCamereTransform(Camera camera1);
>>>>>>> origin/main
    Matrix generateOrtTransform(Camera camera1);
    Matrix generatePerTransform(Camera camera1);
    Matrix generateViewTransform(Camera camera1);
    bool LiangBarsky(Point3D &P1, Point3D &P2,double xmin, double ymin, double zmin,double xmax, double ymax, double zmax);
    std::vector<Object>SutherlandHodgeman(Object Obj1,double xmin, double ymin, double zmin,double xmax, double ymax, double zmax);




};






















#endif