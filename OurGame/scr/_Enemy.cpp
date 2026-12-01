#include "_Enemy.h"
#include "_GameManager.h"
#include <cmath>

_Enemy::_Enemy()
{
	pos.x = 0.0;
	pos.y = 0.0;
	pos.z = 0.0;

	eSize.x = 1.0;
	eSize.y = 1.0;
	eSize.z = 1.0;

	rot.x = 0.0;
	rot.y = 0.0;
	rot.z = 0.0;
}

_Enemy::~_Enemy()
{

}

void _Enemy::initEnms(const char* filename, const char* skin, int trigger)
{
	myTex[trigger].loadTexture(skin);
	
	Enms[trigger].modelInit(filename, myTex[trigger].tex);
}

void _Enemy::update(float deltaT, vec3& playerPos, _GameManager* gm) // Filled in enemy update code - kyle
{
    if (!active)
        return;

    float dx = playerPos.x - pos.x;
    float dz = playerPos.z - pos.z;
    float distance = sqrtf(dx * dx + dz * dz);

    float attackDistance = 1.5f;
    float moveSpeed = 2.0f;

    // Finish an attack before changing behavior
    if (isAttacking)
    {
        attackTimer += deltaT;

        if (attackTimer >= attackDuration)
        {
            isAttacking = false;
        }
        else
        {
            return;
        }
    }


    // ---------------------------------
    // AGGRO CHECK
    // ---------------------------------

    if (distance > aggroDistance)   // No aggro if player is out of aggro distance
    {
        if (actionTrigger != IDLE)
        {
            actionTrigger = IDLE;
            Enms[IDLE].resetAnimation();
        }

        return;
    }


    // ---------------------------------
    // ATTACK PLAYER
    // ---------------------------------
    if (distance <= attackDistance) // Start attacking when in attack distance range
    {
        isAttacking = true;
        attackTimer = 0.0f;

        actionTrigger = ATTACK;
        Enms[ATTACK].resetAnimation();

        return;
    }

    // ---------------------------------
    // CHASE PLAYER
    // ---------------------------------

    // Switch to running animation
    if (actionTrigger != RUN)
    {
        actionTrigger = RUN;
        Enms[RUN].resetAnimation();
    }

    if (distance <= 0.001f)
        return;

    // Face the player
    rot.y = atan2f(dx, dz) * 180.0f / PI;

    // ---------------------------------
    // ENEMY SEPARATION (so enemies can't walk inside eachother)
    // ---------------------------------

    float avoidX = 0.0f;
    float avoidZ = 0.0f;

    float separationRadius = 1.5f;

    for (int i = 0; i < numEnms; i++)
    {
        _Enemy* other = &gm->myEnms[i];

        if (other != this && other->active)
        {
            float awayX = pos.x - other->pos.x;
            float awayZ = pos.z - other->pos.z;

            float otherDistance =
                sqrtf(awayX * awayX + awayZ * awayZ);

            if (otherDistance > 0.001f &&
                otherDistance < separationRadius)
            {
                float strength =
                    (separationRadius - otherDistance) / separationRadius;

                avoidX += (awayX / otherDistance) * strength;
                avoidZ += (awayZ / otherDistance) * strength;
            }
        }
    }

    // Combine chasing direction with separation direction
    float dirX = dx / distance;
    float dirZ = dz / distance;

    dirX += avoidX * 1.5f;
    dirZ += avoidZ * 1.5f;

    float directionLength =
        sqrtf(dirX * dirX + dirZ * dirZ);

    if (directionLength > 0.001f)
    {
        dirX /= directionLength;
        dirZ /= directionLength;
    }

    float moveAmount = moveSpeed * deltaT;

    float moveX = dirX * moveAmount;
    float moveZ = dirZ * moveAmount;

    // ---------------------------------
    // OBSTACLE AND ENEMY COLLISION
    // ---------------------------------

    // Try the axis with the greater movement first.
    if (fabsf(moveX) >= fabsf(moveZ))
    {
        float newX = pos.x + moveX;

        if (!gm->checkCollision(newX, pos.z, 0.5f) &&
            !gm->checkEnemyCollision(this, newX, pos.z, 0.9f))
        {
            pos.x = newX;
        }

        float newZ = pos.z + moveZ;

        if (!gm->checkCollision(pos.x, newZ, 0.5f) &&
            !gm->checkEnemyCollision(this, pos.x, newZ, 0.9f))
        {
            pos.z = newZ;
        }
    }
    else
    {
        float newZ = pos.z + moveZ;

        if (!gm->checkCollision(pos.x, newZ, 0.5f) &&
            !gm->checkEnemyCollision(this, pos.x, newZ, 0.9f))
        {
            pos.z = newZ;
        }

        float newX = pos.x + moveX;

        if (!gm->checkCollision(newX, pos.z, 0.5f) &&
            !gm->checkEnemyCollision(this, newX, pos.z, 0.9f))
        {
            pos.x = newX;
        }
    }
}


void _Enemy::drawEnms(float deltaT)
{
	glTranslatef(pos.x, pos.y, pos.z);

	glRotatef(rot.x, 1.0, 0.0, 0.0);
	glRotatef(rot.y, 0.0, 1.0, 0.0);
	glRotatef(rot.z, 0.0, 0.0, 1.0);

	glScalef(eSize.x, eSize.y, eSize.z);

	Enms[actionTrigger].display(deltaT);
}