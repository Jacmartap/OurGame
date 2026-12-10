#include <_KbMs.h>

_KbMs::_KbMs()
{
	isMsTranslate = false;
	isMsRotate = false;
}
 
_KbMs::~_KbMs(){}

void _KbMs::keyPressed(_Model* mdl)
{
	switch (wparam)
	{
	case VK_LEFT:
		mdl->rotate.y += 1.0;
		break;
	
	case VK_RIGHT:
		mdl->rotate.y -= 1.0;
		break;
	
	case VK_UP:
		mdl->rotate.x += 1.0;
		break;
	
	case VK_DOWN:
		mdl->rotate.x -= 1.0;
		break;
	
	default:
		break;

	}
}

void _KbMs::keyPressed(_SkyBox* sky)
{
	switch (wparam)
	{
	case VK_LEFT:
		sky->rot.y += 1.0;
		break;
	
	case VK_RIGHT:
		sky->rot.y -= 1.0;
		break;
	
	case VK_UP:
		sky->rot.x += 1.0;
		break;
	
	case VK_DOWN:
		sky->rot.x -= 1.0;
		break;
	
	default:
		break;
	}
}

/*void _KbMs::keyPressed(_Camera* cm)     // Ignoring this variant of the camera rotation for now - Jacob
{
	switch (wparam)
	{
	case 0x57: //w
		cm->MvFdBd(-1);
		break;

	case 0x53: //s
		cm->MvFdBd(1);
		break;

	case 65: //a
		cm->MvLtRt(-1);
		break;

	case 68: //d
		cm->MvLtRt(1);
		break;

	case 73:  //i
		cm->rot.y -= 1;
		cm->rotateXY();
		break;
	
	case 74:  //j
		cm->rot.x += 1;
		cm->rotateXY();
		break;
	
	case 75:  //k
		cm->rot.y += 1;
		cm->rotateXY();
		break;
	
	case 76:  //l
		cm->rot.x -= 1;
		cm->rotateXY();
		break;

	case VK_SPACE:
		//cm->camReset();
		break;
	}

}*/

void _KbMs::keyPressed(_PRLX* prlx)
{
	switch (wparam)
	{
	case VK_LEFT:
		prlx->xMin += prlx->speed;
		prlx->xMax += prlx->speed;
		break;
	
	case VK_RIGHT:
		prlx->xMin -= prlx->speed;
		prlx->xMax -= prlx->speed;
		break;
	
	case VK_UP:
		prlx->yMin -= prlx->speed;
		prlx->yMax -= prlx->speed;
		break;
	
	case VK_DOWN:
		prlx->yMin += prlx->speed;
		prlx->yMax += prlx->speed;
		break;
	
	default:
		break;
	}

}

void _KbMs::keyPressed(_Player* mdl, _Camera* cm, _GameManager* gm, float deltaT)   // Now calculates dot product for diagional collision - Jacob
{
	float yawRotation = cm->rot.x * PI / 180.0;

	float forwardX = -sin(yawRotation);
	float forwardZ = -cos(yawRotation);

	float rightX = cos(yawRotation);
	float rightZ = -sin(yawRotation);

	float xPos = 0;
	float zPos = 0;

	// Prevent movement during punch or death animations - Kyle
	if (mdl->isActionActive)
		return;

	if (forward)
	{
		xPos += forwardX;
		zPos += forwardZ;
	}

	if (backward)
	{
		xPos -= forwardX;
		zPos -= forwardZ;
	}

	if (right)
	{
		xPos += rightX;
		zPos += rightZ;
	}

	if (left)
	{
		xPos -= rightX;
		zPos -= rightZ;
	}

	float length = sqrt(pow(xPos, 2) + pow(zPos, 2));

	if (length > 0)
	{
		mdl->setMovementAction(mdl->RUN);	// Animation Control - Kyle
		
		xPos /= length;
		zPos /= length;

		// Changed movement to account for obstacle collisions - Kyle
		float speed = 4.0f;

		float moveX = xPos * deltaT * speed;
		float moveZ = zPos * deltaT * speed;

		float playerRadius = 0.35f;

		// Check X and Z movement independently
		float newX = mdl->pos.x + moveX;
		float newZ = mdl->pos.z + moveZ;

		// Calculates dot product for angled sufaces - Jacob
		vec3 resultX = gm->checkCollision(newX, mdl->pos.z, playerRadius);
		vec3 resultZ = gm->checkCollision(mdl->pos.x, newZ, playerRadius);
		vec3 result = gm->checkCollision(newX, newZ, playerRadius);

		float dotProduct = (moveX * result.x) + (moveZ * result.z);

		float slideX = moveX;
		float slideZ = moveZ;

		if (result.y == 0.0)
		{
			mdl->pos.x += moveX;
			mdl->pos.z += moveZ;
		}
		else if (result.y == 1.0 && dotProduct < 0)
		{
			slideX = moveX - (dotProduct * result.x);
			slideZ = moveZ - (dotProduct * result.z);

			float tempX = mdl->pos.x + slideX;
			float tempZ = mdl->pos.z + slideZ;

			vec3 tempCol = gm->checkCollision(tempX, tempZ, playerRadius);
			vec3 newResultX = gm->checkCollision(tempX, mdl->pos.z, playerRadius);
			vec3 newResultZ = gm->checkCollision(mdl->pos.x, tempZ, playerRadius);

			if (tempCol.y == 0.0)
			{
				mdl->pos.x += slideX;
				mdl->pos.z += slideZ;
			}
			else
			{
				if (newResultX.y == 0.0)
				{
					mdl->pos.x += slideX;
				}
				
				if (newResultZ.y == 0.0)
				{
					mdl->pos.z += slideZ;
				}
			}
		}
		else if (result.y == 1.0 && dotProduct >= 0)
		{
			mdl->pos.x += 0.0;
			mdl->pos.z += 0.0;
		}

		mdl->rot.y = atan2(xPos, zPos) * 180.0 / PI;
	}
	else
	{
		//mdl->ActionTrigger = mdl->IDLE;
		mdl->setMovementAction(mdl->IDLE);	// Animation Control
	}
}


void _KbMs::keyPressed(_Camera* cm, float deltaT)   // Old camera function kept the same - Jacob
{
	float speed = 3.5;

	if (forward)
	{
		cm->MvFdBd(-1, deltaT * speed);
	}

	if (right)
	{
		cm->MvLtRt(1, deltaT * speed);
	}

	if (backward)
	{
		cm->MvFdBd(1, deltaT * speed);
	}

	if (left)
	{
		cm->MvLtRt(-1, deltaT * speed);
	}

}

void _KbMs::keyUp(){
	switch (wparam)
	{
		default: break;
	}
}


void _KbMs::mouseEventDown(_Player* mdl, _GameManager* gm, double x, double y)		// Player mouse controls - Kyle
{
	prevMx = x;
	prevMy = y;

	switch (wparam)
	{
	case MK_LBUTTON:
		break;

	case MK_RBUTTON:								// Note: moved punch to right click - Kyle
		if (mdl->isLive && !mdl->isActionActive)					// If no active animation and player alive, then player punch animation
		{
			//mdl->playerSounds->playSnd("sounds/Wood Hit Metal Crash.mp3");
			//mdl->triggerAction(mdl->DEFEAT, 1.85f);

			mdl->playerSounds->playSnd("sounds/Punch_Swoosh.mp3");
			mdl->triggerAction(mdl->PUNCH, 0.75f);	// Takes time input, currently 0.8f

		}
		break;

	case MK_MBUTTON:
		break;

	default:
		break;
	}
}


void _KbMs::mouseEventDown(_Model* mdl, double x, double y)
{
	prevMx = x;
	prevMy = y;

	switch (wparam)
	{
	case MK_LBUTTON:
		isMsRotate = true;
		break;
	
	case MK_RBUTTON:
		isMsTranslate = true;
		break;
	
	case MK_MBUTTON:
		 break;
	
	default:
		break;
	}
}



void _KbMs::mouseEventDown(_Camera* cm, double x, double y)
{
	prevMx = x;
	prevMy = y;

	switch (wparam)
	{
	case MK_LBUTTON:
		isMsRotate = true;
		_KbMs::needsReset = TRUE;
		break;

	case MK_RBUTTON:
		isMsTranslate = true;
		break;

	case MK_MBUTTON:
		break;

	default:
		break;
	}

	if (isMsRotate)
	{
		HWND Window = GetActiveWindow();
		RECT windowCoords;
		
		GetClientRect(Window, &windowCoords);

		POINT windowCenter = { windowCoords.right / 2, windowCoords.bottom / 2 };
		
		ClientToScreen(Window, &windowCenter);
		
		SetCursorPos(windowCenter.x, windowCenter.y);

		lastCentX = windowCenter.x;
		lastCentY = windowCenter.y;
	}
}

void _KbMs::mouseEventUp()
{
	isMsTranslate = false;
	isMsRotate = false;
}

void _KbMs::mouseMove(_Model* mdl, double x, double y) {
	if (isMsRotate)
	{

		mdl->rotate.y += (x - prevMx) / 3.0;
		mdl->rotate.x += (prevMy-y) / 3.0;
	}

	if (isMsTranslate)
	{

		mdl->pos.x += (x - prevMx) / 100.0;
		mdl->pos.y += (prevMy-y) / 100.0;
	}
	
	prevMx = x;
	prevMy = y;
}

void _KbMs::mouseWheel(_Model* mdl, double delta)
{
	mdl->pos.z += delta / 100.0;
}

void _KbMs::mouseMove(_SkyBox* mdl, double x, double y)
{
	if (isMsRotate) {

		mdl->rot.y += (x - prevMx) / 3.0;
		mdl->rot.x += (prevMy - y) / 3.0;
	}

	if (isMsTranslate) {

		mdl->pos.x += (x - prevMx) / 100.0;
		mdl->pos.y += (prevMy - y) / 100.0;
	}
	
	prevMx = x;
	prevMy = y;
}

void _KbMs::mouseMove(_Camera* cm, double x, double y)   // The new version of mouse camera control function - Jacob
{
	if (isMsRotate)
	{
		if (needsReset == TRUE)
		{
			SetCursorPos(lastCentX, lastCentY);
			needsReset = FALSE;
		}
		else {
			HWND Window = GetActiveWindow();   // To interact with the window - Jacob
			RECT WindowCoords;                 // To determine the edges of the window - Jacob

			GetClientRect(Window, &WindowCoords);

			int lastMx = WindowCoords.right / 2;
			int lastMy = WindowCoords.bottom / 2;

			cm->rot.x -= (x - lastMx) / 10;
			cm->rot.y += (y - lastMy) / 10;

			if (cm->rot.y < 0)
			{
				cm->rot.y = 0;
			}

			if (cm->rot.y > 85)
			{
				cm->rot.y = 85;
			}

			cm->rotateXY();

			POINT windowCenter = { lastMx, lastMy };

			ClientToScreen(Window, &windowCenter);

			SetCursorPos(windowCenter.x, windowCenter.y);

			lastCentX = windowCenter.x;
			lastCentY = windowCenter.y;
		}
	}
}


void _KbMs::keyPressed(_GameManager* m)
{
	switch (wparam)
	{
	case VK_RETURN:
		if (m->currentState == m->LANDING)
		{
			m->audio->stopMusic(m->lastTrack);

			m->currentState = m->MAIN_MENU;
			m->currentScreen = m->mainMenu;

			m->audio->engine->setSoundVolume(0.4);
			m->audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
			m->lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
		}
		else if (m->currentState == m->PAUSED_GAME)
		{
			m->audio->stopMusic(m->lastTrack);
			
			m->currentState = m->MAIN_MENU;
			m->currentScreen = m->mainMenu;

			m->audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
			m->lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
		}
		else if (m->currentState == m->BEAT_LEVEL)
		{
			m->currentState = m->MAIN_MENU;
			m->currentScreen = m->mainMenu;

			m->audio->engine->setSoundVolume(0.4);
			m->audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
			m->lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
		}
		else if (m->currentState == m->LOST_LEVEL)
		{
			m->currentState = m->MAIN_MENU;
			m->currentScreen = m->mainMenu;

			m->audio->engine->setSoundVolume(0.4);
			m->audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
			m->lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
		}

		break;


	case VK_ESCAPE:
		if (m->currentState == m->LANDING)
		{
			exit(0);
		}
		else if (m->currentState == m->MAIN_MENU)
		{
			m->audio->stopMusic(m->lastTrack);

			m->currentState = m->LANDING;
			m->currentScreen = m->titlePage;

			m->lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
		}
		else if (m->currentState == m->HOW_TO_PLAY)
		{
			m->currentState = m->MAIN_MENU;
			m->currentScreen = m->mainMenu;
		}
		else if (m->currentState == m->LEVEL_SELECT)
		{
			m->currentState = m->MAIN_MENU;
			m->currentScreen = m->mainMenu;
		}
		else if (m->currentState == m->IN_GAME)
		{
			m->audio->playSnd("sounds/Pause.mp3");

			m->currentState = m->PAUSED_GAME;
			m->currentScreen = m->paused;
		}
		else if (m->currentState == m->PAUSED_GAME)
		{
			m->audio->playSnd("sounds/Unpause.mp3");

			m->currentState = m->IN_GAME;
			m->currentScreen = m->gameBG;
		}

		break;
	}
}