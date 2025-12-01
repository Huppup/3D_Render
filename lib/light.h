//File: Light file
//  -Creates the light object and manges the math for light.
//Authors: Michael Philipov
#ifndef LIGHT_CALC
#define LIGHT_CALC

#include "planeCalc.hpp"
#include "rotation.h"

class light : public object {
    float strength;
    public:
        light(float ix = 0, float iy = 0, float iz = 0,
                float istrength = 0 //light strength
                ) {
            position.x = ix;
            position.y = iy;
            position.z = iz;
            strength = istrength;
        }
        float brightness(float distance) {
            if (distance > 1) {
                return strength / (distance * distance);
            }
            return strength;
        }
};

#endif
