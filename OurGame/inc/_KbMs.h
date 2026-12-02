#pragma once

#include <_Common.h>
#include <_Model.h>
#include <_SkyBox.h>
#include <_Camera.h>
#include <_PRLX.h>
#include <_Player.h>
#include <_GameManager.h>

class _KbMs
{
public:
	_KbMs();
	virtual ~_KbMs();

	void keyPressed(_Model *);
	void keyPressed(_SkyBox*);
	void keyPressed(_Camera*);
	void keyPressed(_PRLX*);
	//void keyPressed(_Player*, _Camera*, float);   // Altered one last time - Jacob
	void keyPressed(_Player*, _Camera*, _GameManager*, float);	// Altered for collision - Kyle
	void keyPressed(_Camera* cm, float deltaT);
	void keyPressed(_GameManager* m);
	void keyUp();

	void mouseEventDown(_Model*, double, double);
	void mouseEventDown(_Camera*, double, double);
	void mouseEventDown(_Player*, _GameManager*, double, double);	// Added mouse button function to control player - Kyle
	void mouseEventUp();

	void mouseMove(_Model*, double, double);
	void mouseWheel(_Model*, double);

	void mouseMove(_SkyBox*, double, double);
	void mouseMove(_Camera*, double, double);

	double prevMx;
	double prevMy;

	bool isMsTranslate;
	bool isMsRotate;

	WPARAM wparam;

	bool forward = false;		// New booleans to register movement - Jacob
	bool backward = false;      //
	bool left = false;          //
	bool right = false;         //

	bool needsReset = FALSE;

	float lastCentX;
	float lastCentY;

private:

protected:

};



