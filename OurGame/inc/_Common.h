#pragma once
#include<GL/glew.h>
#include<Windows.h>
#include<iostream>
#include<gl/GL.h>
#include<time.h>
#include <math.h>
#include <fstream>
#include <stdlib.h>
#include <SOIL.h>
#include <SNDS/irrKlang.h>
#include <cstdlib>

#pragma comment(lib, "irrKlang.lib") // link dlls and libs
#define PI 3.14159
#define GLEW_STATIC
#define MAX_PARTICLES 100

#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif
#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif


namespace {
	inline float randFloat(float minVal, float maxVal) {
		return minVal + (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)) * (maxVal - minVal);
	}
}

using namespace irrklang;

typedef struct {
	GLdouble x;
	GLdouble y;
	GLdouble z;
}vec3;

typedef struct {
	float x;
	float y;
}vec2;

typedef struct {
	float r;
	float g;
	float b;
	float a;
}col4;

using namespace std;
