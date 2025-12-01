//File: Forms of 3D figures
//  -Defines the location and structure of the triangle faces of shapes.
//Authors: Michael Philipov
#ifndef OBJECT_FORMS_H
#define OBJECT_FORMS_H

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
        //the Size of the array of triangles
        int size;
        //Transparency
        float solidity; //from 0 to 1
        //array of faces (rendering)
        triangle (*a);
        object() {
            position.x=0;position.y=0;position.z = 0;
            size = 0;
            solidity = 0;
        }
        //destructor doubles frees
        /*
        ~object() {
            delete a;
        }
        */
};
class spherical : public object {
    public:
        spherical(float ix, float iy, float iz // Position3
                ,int r, int g, int b, int a2 // Color4 
                ,float width,float depth, float height //Size3
                ,float anglex = 0.0, float angley= 0.0, float anglez= 0.0 //Angle3
                ,float resolution = 1.0 //Resolution1
                ,float isolidity = 1.0 //Transparency1
                ) {
            std::vector<std::vector<vertex>> vertices; 
            position.x = ix; position.y = iy; position.z = iz;
            for (float lat = 0.0; lat < 2*M_PI; lat+=(0.2/resolution)) {
                std::vector<vertex> layer;
                for (float lon = 0.0; lon < 2*M_PI; lon+=(0.2/resolution)) {
                    vertex v; 
                    v.position.x = width * cos(lon) * cos(lat) + position.x;
                    v.position.y = depth * sin(lon) * cos(lat) + position.y;
                    v.position.z = height * sin(lat) + position.z;
                    v.position = position +
                        rotateX(v.position-position,anglex);
                    v.position = position +
                        rotateY(v.position-position,angley);
                    v.position = position +
                        rotateZ(v.position-position,anglez);
                    v.r = r; v.g = g; v.b = b; v.a = a2;
                    layer.push_back(v);
                }
                vertices.push_back(layer);
            }
            int index = 0;
            int n_layers = vertices.size();
            int layer_sz = vertices[0].size();
            a = new triangle[((vertices.size()-1)*vertices[0].size()) * 2];
            size = (vertices.size()-1)*vertices[0].size() * 2; //size of the array
            for (int i = 0; i < n_layers- 1; i++) {
                std::vector<vertex> c1 = vertices[i];
                std::vector<vertex> c2 = vertices[i+1];
                for (int j = 0; j < layer_sz; j++) {
                    triangle a1 = {.vertices={c1[j], c1[(j+1)%layer_sz], c2[j]}};
                    triangle a2 = {.vertices={c2[j], c2[(j+1)%layer_sz], c1[(j+1)%layer_sz]}};
                    a[index] = a1;
                    a[index+1] = a2;
                    index += 2;
                }
            }
        }
};
class rectangular_prism : public object {
    public:
        float anglex,angley,anglez; //angles
        rectangular_prism(float ix, float iy, float iz //Center positions
            ,int r, int g, int b, int a2 //Color
            ,float width, float depth, float height //side length3 x, y, z
            ,float ianglex, float iangley, float ianglez  //rotation3
            ,float transparency = 1.0 //Transparency1
            ,float resolution = 1.0  //Resolution1: unused
            ) {  
            position.x = ix;
            position.y = iy;
            position.z = iz;
            anglex = ianglex;angley = iangley;anglez = ianglez; //setting angles
            vertex vertices[8];
            a = new triangle[12];
            size = 12;
            //front left, front right, back right, back left, top, then bottom
            int dirX[8] = { 1,-1,-1, 1, 1,-1,-1, 1};
            int dirY[8] = { 1, 1,-1,-1, 1, 1,-1,-1};
            int dirZ[8] = { 1, 1, 1, 1,-1,-1,-1,-1};
            for (int i = 0; i < 8; i++) {
                vertices[i].position.x = ix + (width/2)*dirX[i];
                vertices[i].position.y = iy + (depth/2)*dirY[i];
                vertices[i].position.z = iz + (height/2)*dirZ[i];
                vertices[i].position = position +
                    rotateX(vertices[i].position-position,anglex);
                vertices[i].position = position +
                    rotateY(vertices[i].position-position,angley);
                vertices[i].position = position +
                    rotateZ(vertices[i].position-position,anglez);
                vertices[i].r = r; 
                vertices[i].g = g; 
                vertices[i].b = b; 
                vertices[i].a = a2; 
            }
            int side_verts[4] = {0,3,4,7}; //I can't find a pattern, so I'll just 
                                           //traverse this array
            for (int j = 0; j < 2; j++) {
                //top and bottom faces
                for (int k = 0; k < 2; k++) {
                    for (int l = 0; l < 3; l++) {
                        a[j*6 + k].vertices[l] = vertices[(l+k*2)%4+j*4];
                    }
                }
                //front and back faces
                for (int k = 0; k < 2; k++) {
                    for (int l = 4; l < 7; l++) {
                        a[j*6+2+k].vertices[l-4] = vertices[(l+k)%(6)+j*2];
                    }
                }
                //left and right faces
                for (int k = 0; k < 2; k++) {
                    for (int l = 0; l < 3; l++) {
                        a[j*6+4+k].vertices[l] = 
                            vertices[(side_verts[l+k]+j*4)%8];
                    }
                }
            }
        }
};
#endif
