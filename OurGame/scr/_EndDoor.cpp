#include "_EndDoor.h"

_EndDoor::_EndDoor()
{
	pos.x = 0.0;
	pos.y = 0.0;
	pos.z = 0.0;

	rot.x = 0.0;
	rot.y = 0.0;
	rot.z = 0.0;

	scale.x = 2.0;
	scale.y = 2.0;
	scale.z = 2.0;
}

_EndDoor::~_EndDoor()
{

}

void _EndDoor::initDoor(const char* filename, const char* tex)
{
	doorTex.loadTexture(tex);

	myDoor.modelInit(filename, doorTex.tex);

	doorLeftCollision->initModel("images/crate.png");
	doorRightCollision->initModel("images/crate.png");
	doorEnd->initModel("images/crate.png");

	doorLeftCollision->pos = { pos.x - 0.8, pos.y, pos.z };
	doorRightCollision->pos = { pos.x + 0.8, pos.y, pos.z };
	doorEnd->pos = { pos.x, pos.y, pos.z - 0.2 };
}

void _EndDoor::drawDoor(float deltaT)
{
	glTranslatef(pos.x, pos.y, pos.z);

	glRotatef(rot.x, 1.0, 0.0, 0.0);
	glRotatef(rot.y, 0.0, 1.0, 0.0);
	glRotatef(rot.z, 0.0, 0.0, 1.0);

	glScalef(scale.x, scale.y, scale.z);

	myDoor.display(deltaT);
}