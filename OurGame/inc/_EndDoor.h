#pragma once
#include <_Common.h>
#include <_TxtLoader.h>
#include <_Anim3D.h>
#include <_Sounds.h>

class _EndDoor
{
public:
	_EndDoor();
	~_EndDoor();

	void initDoor(const char* filename, const char* tex);
	void drawDoor(float);

	_Anim3D myDoor;
	_TxtLoader doorTex;

	vec3 pos;
	vec3 rot;
	vec3 scale;
	
	bool isLive = true;
};

