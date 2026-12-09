#include "_Player.h"

_Player::_Player()
{
	pos.x = 0.0;
	pos.y = 0.0;
	pos.z = 0.0;

	rot.x = 0.0;   // Initaializing rotation - Jacob
	rot.y = 180.0; //
	rot.z = 0.0;   //
}

_Player::~_Player()
{

}

void _Player::initPlayer(const char* filename, const char* skin, int trigger)
{
	myTex[trigger].loadTexture(skin);
	myPlayer[trigger].modelInit(filename, myTex[trigger].tex);
}

void _Player::initPlayer(const char* filename, const char* skin, const char* exoSkin, int trigger)
{
	myTex[trigger].loadTexture(skin);
	myExoTex[trigger].loadTexture(exoSkin);						// Extra skin texture loader - kyle

	myPlayer[trigger].modelInit(filename, myTex[trigger].tex, myExoTex[trigger].tex);
}

void _Player::drawPlayer(float deltaT)
{
    updateAction(deltaT);              // Animation Control - Kyle

	glTranslatef(pos.x, pos.y, pos.z);

	glRotatef(rot.x, 1.0, 0.0, 0.0);   // Rotation is now part of drawing the player - Jacob
	glRotatef(rot.y, 0.0, 1.0, 0.0);   //
	glRotatef(rot.z, 0.0, 0.0, 1.0);   //

	myPlayer[ActionTrigger].display(deltaT);
}

// Three action management functions under added - Kyle
void _Player::triggerAction(int action, float duration)
{
    ActionTrigger = action;
    myPlayer[action].resetAnimation();

    ActionDuration = duration;
    ActionTimer = duration;
    isActionActive = true;

    if (action == PUNCH)
    {
        punchElapsed = 0.0f;
        punchHitChecked = false;
    }
}


void _Player::updateAction(float deltaT)
{
    if (!isLive)
        return;
    if (isActionActive && ActionDuration > 0.0f)
    {
        ActionTimer -= deltaT;

        if (ActionTimer <= 0.0f)
        {
            ActionTimer = 0.0f;
            ActionDuration = 0.0f;
            isActionActive = false;

            ActionTrigger = IDLE;
        }
    }
}

void _Player::setMovementAction(int action)
{
    if (!isActionActive)
    {
        ActionTrigger = action;
    }
}

void _Player::die()
{
    if (!isLive)
        return;

    isLive = false;

    playerSounds->playSnd("sounds/Wood Hit Metal Crash.mp3");

    ActionTrigger = DEFEAT;
    ActionTimer = 0.0f;
    ActionDuration = 0.0f;
    isActionActive = true;

    myPlayer[DEFEAT].resetAnimation();

}

bool _Player::updatePunch(float deltaT)
{
    if (ActionTrigger != PUNCH || !isActionActive)
        return false;

    punchElapsed += deltaT;

    if (!punchHitChecked && punchElapsed >= punchHitTime)
    {
        punchHitChecked = true;
        return true;
    }

    return false;
}

void _Player::resetPlayer()
{
    isLive = true;

    ActionTrigger = IDLE;
    ActionTimer = 0.0f;
    ActionDuration = 0.0f;
    isActionActive = false;

    punchElapsed = 0.0f;
    punchHitChecked = false;

    myPlayer[IDLE].resetAnimation();
}