//File: Rotation File
//  -Provides methods of rotation along the X, Y, and Z axis of points. Returned in "pos", a coordinate struct defined in 3dCoords.h 
//Authors: Michael Philipov
#ifndef ROTATION_H
#define ROTATION_H

#include "3dcoords.h"

//////////////
///Rotation///
//////////////
//Involves matrix multiplication
pos rotateX(pos p, float rad) {
    //float rad = deg * M_PI/180.0;
    float matrix[3][3]; //Matrix for rotation around X-axis
    matrix[0][0] = 1;matrix[0][1] = 0;matrix[0][2] = 0;
    matrix[1][0] = 0;matrix[1][1] = cos(rad);matrix[1][2] = 0-sin(rad);
    matrix[2][0] = 0;matrix[2][1] = sin(rad);matrix[2][2] = cos(rad);
    float inp[3]; //input position
    inp[0] = p.x; inp[1] = p.y; inp[2] = p.z;
    float ret[3] = {0,0,0}; //Return position (x, y, z)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ret[i] += matrix[i][j] * inp[j];
        }
    }
    pos end; //return point
    end.x = ret[0];
    end.y = ret[1];
    end.z = ret[2];
    return end;
}
pos rotateY(pos p, float rad) {
   // float rad = deg * M_PI/180.0;
    float matrix[3][3]; //Matrix for rotation around X-axis
    matrix[0][0] = cos(rad);matrix[0][1] = 0;matrix[0][2] = sin(rad);
    matrix[1][0] = 0;matrix[1][1] = 1;matrix[1][2] = 0;
    matrix[2][0] = 0-sin(rad);matrix[2][1] = 0;matrix[2][2] = cos(rad);
    float inp[3]; //input position
    inp[0] = p.x; inp[1] = p.y; inp[2] = p.z;
    float ret[3] = {0,0,0}; //Return position (x, y, z)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ret[i] += matrix[i][j] * inp[j];
        }
    }
    pos end; //return point
    end.x = ret[0];
    end.y = ret[1];
    end.z = ret[2];
    return end;
}
pos rotateZ(pos p, float rad) {
    //float rad = deg * M_PI/180.0;
    float matrix[3][3]; //Matrix for rotation around X-axis
    matrix[0][0] = cos(rad);matrix[0][1] = 0-sin(rad);matrix[0][2] = 0;
    matrix[1][0] = sin(rad);matrix[1][1] = cos(rad);matrix[1][2] = 0;
    matrix[2][0] = 0;matrix[2][1] = 0;matrix[2][2] = 1;
    float inp[3]; //input position
    inp[0] = p.x; inp[1] = p.y; inp[2] = p.z;
    float ret[3] = {0,0,0}; //Return position (x, y, z)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ret[i] += matrix[i][j] * inp[j];
        }
    }
    pos end; //return point
    end.x = ret[0];
    end.y = ret[1];
    end.z = ret[2];
    return end;
}

#endif
