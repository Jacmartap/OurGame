#pragma once

#include <_Common.h>
#include <_Anim3D.h>
#include <_TxtLoader.h>

#define numActions 4

class _GameManager;

class _Enemy
{
public:
	_Enemy();
	~_Enemy();

	void initEnms(const char*, const char*, int); // Model Path, Skin Path Trigger
	//void update(float, vec3&, vec3&);		  // Timer, Pos, Player Pos
	void update(float deltaT, vec3& playerPos, _GameManager* gm);	// Changed update enemy for enemy logic - Kyle
	void drawEnms(float);						  // Timer

	_Anim3D Enms[numActions];
	_TxtLoader myTex[numActions];

	enum EnemyState {IDLE, RUN, ATTACK, DIE};

	vec3 pos;	// Position
	vec3 rot;   // Rotate
	vec3 eSize; // Size
		
	bool active = false;

	int actionTrigger = IDLE;

	// Attack duration controls for enemies - Kyle
	float attackTimer = 0.0f;
	float attackDuration = 4.0f;
	bool isAttacking = false;
	float attackHitTime = 1.7f;  // When the attack can damage the player
	bool hasDealtDamage = false; // damage dealt check

	float aggroDistance = 8.0f; // Distance that enemies will start chasing player

	// Enemy death
	void beginDeath();
	bool isDead = false;
	float deathTimer = 0.0f;
	float deathDuration = 2.0f;
};

