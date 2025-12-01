//File: Lattices of 3D objects
//  -NOT IN USE. Defines a point of array that forms the shape of objects.
//Authors: Michael Philipov
#ifndef LATTICES_H
#define LATTICES_H

#include <cmath>
#include "3dcoords.h"
#include "rotation.h"

#define GOLDEN_RATIO (1.0 + sqrt(5.0))/2.0
#define MAX_PIX_SIZE 0.05 //x100 on screen, in 3d space size here
#define _USE_MATH_DEFINES
class object {
    public:
        //Position
        pos position;
        //Extreme position from center
        int ext;
        //Transparency
        float solidity; //from 0 to 1
        //Set of points (rendering)
        point (*a);
        object() {
            a = new point[2];
            position.x=0;position.y=0;position.z = 0;
            ext = 0;
            point temp;
            temp.x = 0;
            temp.y = 0;
            temp.z = 0;
            temp.r,temp.g,temp.b,temp.a = 0;
            a[1] = temp;
            a[0].x = 1;
            a[0].y = 1;
            solidity = 0;
        }
        /*
        ~object() {
            delete a;
        }
        */
};
class sphere : public object {
    public:
        sphere(float ix, float iy, float iz // Position3
                ,int r, int g, int b, int a2 // Color4 
                ,float radius //Size1
                ,float isolidity = 1.0 //Transparency1
                ) {
            position.x = ix;
            position.y = iy;
            position.z = iz;
            ext = radius;
            //Fibonacci Lattice Circle formula
            int N = (10 * M_PI * radius * radius)/MAX_PIX_SIZE;
            //std::cout << N << std::endl;
            a = new point[2*N + 2];
            for (int i = N * (-1); i <= N; i++) {
                float lat = asin((2.0*i)/(2.0*N + 1.0));
                float lon = 2*M_PI*(i/GOLDEN_RATIO);
                float tx = cos(lat) * cos(lon) * radius;
                float ty = cos(lat) * sin(lon) * radius;
                float tz = sin(lat) * radius;
                a[i+N+1].r = r;a[i+N].g = g;a[i+N+1].b = b;a[i+N+1].a = a2;
                a[i+N+1].x = position.x + tx;
                a[i+N+1].y = position.y + ty;
                a[i+N+1].z = position.z + tz;
               // std::cout << a[i+N+1].x << " " << a[i+N+1].y << " "
               //     << a[i+N+1].z << std::endl;
            }
            a[0].x = 2*N + 1;
            a[0].y = 0.0001;
        }
};
class cube : public object {
    public:
        float anglex,angley,anglez; //angles
        cube(float ix, float iy, float iz //Center positions
            ,int r, int g, int b, int a2 //Color
            ,float size //side length
            ,float ianglex, float iangley, float ianglez
            ,float transparency = 1.0 //Transparency1
            ) {   //rotation
            position.x = ix;
            position.y = iy;
            position.z = iz;
            float pixel_size = 0.1;
            int N = static_cast<int>(size/pixel_size);
            a = new point[N*N*6+1];
            a[0].x = N*N*6; //size storage
            a[0].y = 0.005;
            pos init_corner;init_corner.x = position.x - 0.5*size;
                            init_corner.y = position.y - 0.5*size;
                            init_corner.z = position.z - 0.5*size;
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    point add;
                    add.x = init_corner.x + i * pixel_size;
                    add.y = init_corner.y;
                    add.z = init_corner.z + j * pixel_size;
                    add.r = r; add.g = g; add.b = b; add.a = a2;
                    a[i*N + j + 1] = add;
                }
            }
            int dir[12] = {0,0,1,0,-1,0,0,1,0,-1,2,0};
            for (int k = 5; k > -1; k--) {
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        point add = a[i*N + j + 1];
                        pos move;
                        move.x = a[i*N + j + 1].x;
                        move.y = a[i*N + j + 1].y; 
                        move.z = a[i*N + j + 1].z;
                        move = position + 
                            rotateZ(move-position,(M_PI/2)*dir[k*2]);
                        move = position + 
                            rotateX(move-position,(M_PI/2)*dir[k*2+1]);
                        move = position +
                            rotateY(move-position,0);
                        add.x = move.x; add.y = move.y; add.z = move.z;
                        a[k*N*N + i*N + j + 1] = add;
                    }
                }
            }
        }
};
#endif
