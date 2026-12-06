#pragma once
#include <_Common.h>
#include <_TxtLoader.h>
#include <_Anim3D.h>
#include <_Sounds.h>
#include <_Model.h>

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

	_Model* doorLeftCollision = new _Model(0.0, 0.0, 0.0, 0.23, 1.0, 0.2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);   // The Door's Collision
	_Model* doorRightCollision = new _Model(0.0, 0.0, 0.0, 0.23, 1.0, 0.2, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
	_Model* doorEnd = new _Model(0.0, 0.0, 0.0, 0.4, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
	
	bool isLive = true;
};

