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

void _Enemy::beginDeath()
{
    if (isDead)
        return;

    isDead = true;
    isAttacking = false;
    hasDealtDamage = false;
    attackTimer = 0.0f;

    deathTimer = 0.0f;
    actionTrigger = DIE;

    Enms[DIE].resetAnimation();
}

void _Enemy::update(float deltaT, vec3& playerPos, _GameManager* gm) // Filled in enemy update code - kyle
{
    if (!active)
        return;

    // Keep the zombie visible while its death animation plays.
    if (isDead)
    {
        deathTimer += deltaT;

        if (deathTimer >= deathDuration)
            active = false;

        return;
    }

    // Stop pursuing or attacking after player dies.
    if (!gm->exoMan->isLive)
    {
        isAttacking = false;

        if (actionTrigger != IDLE)
        {
            actionTrigger = IDLE;
            Enms[IDLE].resetAnimation();
        }

        return;
    }

    float attackDistance = 1.0f;
    float moveSpeed = 2.0f;

    // ---------------------------------
    // CURRENT ATTACK
    // ---------------------------------

    if (isAttacking)
    {
        attackTimer += deltaT;

        // Check for the attack's damage moment.
        if (!hasDealtDamage && attackTimer >= attackHitTime)
        {
            hasDealtDamage = true;

            // Recalculate distance at the exact damage moment.
            float hitDX = playerPos.x - pos.x;
            float hitDZ = playerPos.z - pos.z;

            float hitDistance =
                sqrtf(hitDX * hitDX + hitDZ * hitDZ);

            // Only damage if zombie is alive and player is still in range.
            if (active && !isDead &&
                gm->exoMan->isLive &&
                hitDistance <= attackDistance)
            {
                gm->exoMan->die();
            }
        }

        // Finish the attack animation before starting another action.
        if (attackTimer < attackDuration)
            return;

        isAttacking = false;
        attackTimer = 0.0f;
        hasDealtDamage = false;
    }

    // Recalculate distance to player.
    float dx = playerPos.x - pos.x;
    float dz = playerPos.z - pos.z;
    float distance = sqrtf(dx * dx + dz * dz);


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
    // START ATTACK
    // ---------------------------------
    if (distance <= attackDistance) // Start attacking when in attack distance range
    {
        isAttacking = true;
        attackTimer = 0.0f;
        hasDealtDamage = false;

        actionTrigger = ATTACK;
        Enms[ATTACK].resetAnimation();

        gm->audio->playSnd("sounds/Zombie_Attacking.mp3");
        //gm->exoMan->die();

        return;
    }


    // ---------------------------------
    // CHASE PLAYER
    // ---------------------------------

    // Switch to running animation
    if (actionTrigger != RUN)
    {
        actionTrigger = RUN;
        gm->audio->playSnd("sounds/Zombie_Roar.mp3");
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

        if (other != this && other->active && !other->isDead)   // Ignore dead enemies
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

        if (!gm->checkCollision(newX, pos.z, 0.5f).y &&
            !gm->checkEnemyCollision(this, newX, pos.z, 0.9f))
        {
            pos.x = newX;
        }

        float newZ = pos.z + moveZ;

        if (!gm->checkCollision(pos.x, newZ, 0.5f).y &&
            !gm->checkEnemyCollision(this, pos.x, newZ, 0.9f))
        {
            pos.z = newZ;
        }
    }
    else
    {
        float newZ = pos.z + moveZ;

        if (!gm->checkCollision(pos.x, newZ, 0.5f).y &&
            !gm->checkEnemyCollision(this, pos.x, newZ, 0.9f))
        {
            pos.z = newZ;
        }

        float newX = pos.x + moveX;

        if (!gm->checkCollision(newX, pos.z, 0.5f).y &&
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