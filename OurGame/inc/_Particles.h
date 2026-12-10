#pragma once

#include<_Common.h>
#include<_Quad.h>
#include<_LoadShader.h>

class _Particles : public _Quad
{
public:
	_Particles();
	~_Particles();

	int numDrops = 0;
	int newDrops = 0;

	float timer;

	typedef struct
	{
		bool islive;  // check is it live
		vec3 pos;     // position of the movement
		vec3 scale;   // set size
		vec3 dir;     // direction of the movement
		col4 color;   // color of the particle
		vec3 vel;     // velocity
		float alpha;  // to fading color for life time
		float mass;   // mass for physics
		float radius; // inner radius of movement
		float ExpRadius; //outer radius
		float theta;  // angle of direction
		float t;      // for parametic movements
	} prts;

	prts drops[MAX_PARTICLES];
	void drawParticles();
	void lifeTime(float);
	void genPrts(vec3);
	void initPrts(const char*);
	void drawQuads(vec3);

	_LoadShader* shd = new _LoadShader();
};

