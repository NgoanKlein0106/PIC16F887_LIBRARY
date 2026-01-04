/*
 * File:   myMath.c
 * Author: DELL
 *
 * Created on December 30, 2025, 9:17 AM
 */


#include "myMath.h"
float myAtan(float x)
{
    int invert = 0;

    //|x| <= 1
    if (x > 1.0) {
        x = 1.0 / x;
        invert = 1;
    }
    else if (x < -1.0) {
        x = 1.0 / x;
        invert = -1;
    }

    // Taylor: atan(x)
//    float term = x;
//    float result = x;
//    float x2 = x * x;
//
//    for (int n = 1; n <= 7; n++) {
//        term *= -x2;
//        result += term / (2 * n + 1);
//    }
    
    // pa dé formula
    float result = x / (1.0f + 0.28f * x * x);


       if (invert == 1)
        return (PI / 2.0f) - result;
    else if (invert == -1)
        return -(PI / 2.0f) - result;
    else
        return result;
}
float myAtan2(float y, float x) {
    if (x > 0) {
        return myAtan(y / x);
    } else if (x < 0 && y >= 0) {
        return myAtan(y / x) + PI;
    } else if (x < 0 && y < 0) {
        return myAtan(y / x) - PI;
    } else if (x == 0 && y > 0) {
        return PI / 2;
    } else if (x == 0 && y < 0) {
        return -PI / 2;
    } else {
        return 0.0;
    }
}
//find c: n = c*c;

float mySqrt(float n) {
    float x = n;
    float y = 1;
    float e = 0.0001;
    while (x - y > e) {
        x = (x + y) / 2;
        y = n / x;
    }
    return x; 
}

