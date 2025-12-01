//File: Planar Calculations
//  -Provides the math for the intersection of the screen and objects.
//  -Stores the data for the observer object, the point from which one observes.
//Authors: Michael Philipov
#ifndef Plane_Calculations
#define Plane_Calculations

#include <cmath>
#include <vector>
#include <iostream>
#include "render.hpp"
#include "forms.h"
#include "3dcoords.h"
#include "rotation.h"

/*Screen is 1280 by 800; scaled down by 100. 12.8 by 8.00*/
#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 800
#define _USE_MATH_DEFINES
#define HORIZONTAL_ANGLE ( /*EDIT*/ 90 /*DEGREES*/ * M_PI/180.0) // FOV
//#define VERTICAL_ANGLE 2*(asin(1/((8/5)*(1/sin(HORIZONTAL_ANGLE/2)))))
#define VERTICAL_ANGLE 2*std::asin((10.0/16.0)*std::sin(HORIZONTAL_ANGLE/2))
#define OBS_TO_RECT_VERTEX (6.4/std::sin(HORIZONTAL_ANGLE/2))
//#define HALF_DIAGONAL 7.547184905645283 
#define HALF_DIAGONAL (SCREEN_WIDTH/200/std::sin(std::atan(SCREEN_WIDTH/SCREEN_HEIGHT)))
#define OBS_TO_RECT_CENTER std::sqrt((OBS_TO_RECT_VERTEX*OBS_TO_RECT_VERTEX)-(HALF_DIAGONAL*HALF_DIAGONAL))
#define RENDER_DISTANCE 20 //in chunks


class observer {
    class projection { //Projected screen
        pos A,B,C,D; //Top Left, Top Right, Bottom Right, Bottom Left
        public:
            projection() { //NOT IN USE, DOESN'T WORK RIGHT. BETTER METHOD DISCOVERED
                pos p;
                p.x = 0; p.y = 0; p.z = 0;
                A = p; B = p; C = p; D = p;
            }
            projection(pos obs) {
                pos start;
                start.y = OBS_TO_RECT_VERTEX; start.x = 0; start.z = 0;
                A = start; B = start; C = start; D = start;
                A = obs + rotateX(A-obs,VERTICAL_ANGLE/2); 
                A.y = OBS_TO_RECT_VERTEX;
                A = obs + rotateZ(A-obs,HORIZONTAL_ANGLE/2); 
                A.y = OBS_TO_RECT_CENTER;
                B = A;
                B.x += 12.8;
                C = B;
                C.z -= 8;
                D = C;
                D.x -= 12.8;
            }
            pos gA() {
                return A;
            }
            pos gB() {
                return B;
            }
            pos gC() {
                return C;
            }
            pos gD() {
                return D;
            }
            void rotZ(float rad, pos ref /*reference point*/) {
                A = ref + rotateZ(A-ref,rad);
                B = ref + rotateZ(B-ref,rad);
                C = ref + rotateZ(C-ref,rad);
                D = ref + rotateZ(D-ref,rad);
            }
            void rotX(float rad, pos ref /*reference point*/) {
                A = ref + rotateX(A-ref,rad);
                B = ref + rotateX(B-ref,rad);
                C = ref + rotateX(C-ref,rad);
                D = ref + rotateX(D-ref,rad);
            }
            void rotY(float rad, pos ref /*reference point*/) {
                A = ref + rotateY(A-ref,rad);
                B = ref + rotateY(B-ref,rad);
                C = ref + rotateY(C-ref,rad);
                D = ref + rotateY(D-ref,rad);
            }
            void operator=(const projection& proj) {
                this->A = proj.A;
                this->B = proj.B;
                this->C = proj.C;
                this->D = proj.D;
            }
    };
    public:
        //Position
        pos position;
        projection screen;
        //View
        float anglex,angley,anglez;//angle
        float speedF,speedS,speedV;//speed forward, sideways, vertical
        observer(float ix = 0, float iy = 0, float iz = 0,
                float ianglex = 0, float iangley = 0, float ianglez = 0) {
            position.x = ix;
            position.y = iy;
            position.z = iz;
            anglex = 0;
            angley = 0;
            anglez = 0;
            screen = projection(position);
        }
        spot intersect(pos point) {
            float targetx = 0; //target angle for anglex to be
            float targety = 0;
            float targetz = 0;
            point = rotateX(point-position,targetx-anglex);
            point = rotateY(point-position,targety-angley);
            point = rotateZ(point-position,targetz-anglez);
            if (point.y > 0) {
                point.x = point.x * (OBS_TO_RECT_CENTER/point.y);
                point.z = point.z * (OBS_TO_RECT_CENTER/point.y);
                point.x = (6.4 - point.x) * 100;
                point.z = (4.0 - point.z) * 100;
            } else {
                point.x = 100000;
                point.z = 100000;
            }
            spot ret;
            ret.x = static_cast<int>(point.x);
            ret.y = static_cast<int>(point.z);
            return ret;
        }
        void moveX(float val) { //Move left in right to where you are facing
            position.x = position.x + val;
        }
        void moveY(float val) {
            position.y = position.y + val;
        }
        void moveZ(float val) {
            position.z = position.z + val;
        }
        void turnX(float rad) {
            anglex = anglex + rad;
        }
        void turnY(float rad) {
            angley = angley + rad;
        }
        void turnZ(float rad) {
            anglez = anglez + rad;
        }
};
float dist(float x1, float y1, float z1
        ,float x2 = 0, float y2 = 0, float z2 = 0) {
    return std::sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2) + (z1-z2)*(z1-z2));
}

//NO LONGER IN USE. FOR THE RENDERING OF POINT ARRAYS
/*
std::vector<point> renderLattice(object ob,float resolution,observer ref) {
    //Resolution from best passed
    std::vector<point> ret;
    int i = 1;
    float k = 1;
    float cen_dist = dist(ob.position.x,ob.position.y,ob.position.z,
            ref.position.x,ref.position.y,ref.position.z);
    float disp_factor = ob.a[0].y;
    while (i < ob.a[0].x) { 
        float distance = dist(ob.a[i].x,ob.a[i].y,ob.a[i].z,
                ref.position.x,ref.position.y,ref.position.z);
        if (distance > OBS_TO_RECT_CENTER) {
               if (distance != 10.0) {
               ob.a[i].size = std::max(1,
               static_cast<int>(100/(distance-10.0)));
               } else {
                        ob.a[i].size = 10;
                        }   
            //std::cout << "dist: " << (distance) <<
            //     " size: " << ob.a[i].size << std::endl;
            
            ret.push_back(ob.a[i]);
        }
        k += ((cen_dist-OBS_TO_RECT_CENTER)/50) * disp_factor;
        i += static_cast<int>(k);
    }
    //returns vector that is in reference to a point. 
    //You have to add them to reference point.
    return ret;
}
*/
#endif
