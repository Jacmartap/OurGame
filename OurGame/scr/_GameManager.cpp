#include "_GameManager.h"

_GameManager::_GameManager()
{
    currentState = LANDING;
    currentScreen = titlePage;
}


_GameManager::~_GameManager()
{
    //dtor
}


////////////////////////////////// BUTTON RELATED LOGIC ////////////////////////////////////////
void _GameManager::drawButtons(vector<button>& buttons)                 // The new draw buttons function - Jacob
{
    glDisable(GL_LIGHTING);
    for (int i = 0; i < menuButtons.size();i++)
    {
        if (buttons[i].screen == currentState) {
            buttons[i].sprite.pos.x = buttons[i].xPos * buttonScale.x;
            buttons[i].sprite.pos.y = buttons[i].yPos * buttonScale.y;
            buttons[i].sprite.pos.z = buttons[i].zPos;
            buttons[i].sprite.scale.x = buttons[i].width * buttonScale.x;
            buttons[i].sprite.scale.y = buttons[i].height * buttonScale.y;

            buttons[i].sprite.drawQuad();

            glColor3f(1.0, 1.0, 1.0);
        }
    }
}


bool _GameManager::buttonColliding(int index, vector<button>& buttons)  // The new button collision function - Jacob
{
    float mouseDist = sqrt((mousePos.x - buttons[index].xPos * buttonScale.x) * (mousePos.x - buttons[index].xPos * buttonScale.x) + (mousePos.y - buttons[index].yPos * buttonScale.y) * (mousePos.y - buttons[index].yPos * buttonScale.y));

    float topSide = (buttons[index].yPos * buttonScale.y) + buttons[index].height;
    float bottomSide = (buttons[index].yPos * buttonScale.y) - buttons[index].height;
    float rightSide = (buttons[index].xPos * buttonScale.x) + buttons[index].width;
    float leftSide = (buttons[index].xPos * buttonScale.x) - buttons[index].width;

    bool withinRange = (mousePos.x >= leftSide && mousePos.x <= rightSide && mousePos.y >= bottomSide && mousePos.y <= topSide);

    if (withinRange) {
        buttons[index].sprite.brightness = 0.5;
    }
    else {
        buttons[index].sprite.brightness = 1.0;
    }

    return (withinRange && buttons[index].screen == currentState);
}

//////////////////////////////////////////////////////////////////////////////////////////////





////////////////////////////////// MENU RELATED LOGIC ////////////////////////////////////////
void _GameManager::initMenu()
{
    titleScreen->initPRLX("images/TitleScreen.png");
    menuScreen->initPRLX("images/MenuScreen.png");
    levelSelectScreen->initPRLX("images/levelSelectScreen.png");
    howToPlayScreen->initPRLX("images/HowToPlayScreen.png");
    winScreen->initPRLX("images/winScreen.png");
    loseScreen->initPRLX("images/loseScreen.png");

    pausePopup->initQuad("images/PausePop_Up.png");

    menuButtons[0].sprite.initQuad("images/ButtonStart.png");
    menuButtons[0].xPos = -0.05;
    menuButtons[0].yPos = 0.6;
    menuButtons[0].zPos = 7.58002;
    menuButtons[0].width = 0.5;
    menuButtons[0].height = 0.25;
    menuButtons[0].screen = mainMenu;


    menuButtons[1].sprite.initQuad("images/ButtonHelp.png");
    menuButtons[1].xPos = -0.05;
    menuButtons[1].yPos = 0.0;
    menuButtons[1].zPos = 7.58003;
    menuButtons[1].width = 0.5;
    menuButtons[1].height = 0.25;
    menuButtons[1].screen = mainMenu;


    menuButtons[2].sprite.initQuad("images/ButtonExit.png");
    menuButtons[2].xPos = -0.05;
    menuButtons[2].yPos = -0.6;
    menuButtons[2].zPos = 7.58004;
    menuButtons[2].width = 0.5;
    menuButtons[2].height = 0.25;
    menuButtons[2].screen = mainMenu;


    selectButtons[0].sprite.initQuad("images/lvl1Button.png");
    selectButtons[0].xPos = -0.75;
    selectButtons[0].yPos = 0.0;
    selectButtons[0].zPos = 7.58002;
    selectButtons[0].width = 0.25;
    selectButtons[0].height = 0.25;
    selectButtons[0].screen = levelSelect;


    selectButtons[1].sprite.initQuad("images/lvl2Button.png");
    selectButtons[1].xPos = 0;
    selectButtons[1].yPos = 0.0;
    selectButtons[1].zPos = 7.58003;
    selectButtons[1].width = 0.25;
    selectButtons[1].height = 0.25;
    selectButtons[1].screen = levelSelect;


    selectButtons[2].sprite.initQuad("images/lvl3Button.png");
    selectButtons[2].xPos = 0.75;
    selectButtons[2].yPos = 0.0;
    selectButtons[2].zPos = 7.58004;
    selectButtons[2].width = 0.25;
    selectButtons[2].height = 0.25;
    selectButtons[2].screen = levelSelect;
}


void _GameManager::activateMenu(float x, float y, float deltaT)     // Altered to use the new button collision - Jacob
{
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    switch (currentState)
    {
    case LANDING:
        gameActive = false;
        titleScreen->drawBkGrnd(x, y);
        break;

    case MAIN_MENU:
        gameActive = false;
        menuScreen->drawBkGrnd(x, y);
        drawButtons(menuButtons);
        break;

    case LEVEL_SELECT:
        gameActive = false;
        levelSelectScreen->drawBkGrnd(x, y);
        drawButtons(selectButtons);
        break;

    case HOW_TO_PLAY:
        gameActive = false;
        howToPlayScreen->drawBkGrnd(x, y);
        break;

    case PAUSED_GAME:
        gameActive = false;
        doGameplay(deltaT);

        glMatrixMode(GL_PROJECTION);

        glPushMatrix();
        glLoadIdentity();
        glOrtho(-x / y, x / y, -1.0, 1.0, -20.0, 20.0);
        glMatrixMode(GL_MODELVIEW);
        
        glPushMatrix();
        glLoadIdentity();
        pausePopup->drawQuad();
        glPopMatrix();
        
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();

        glMatrixMode(GL_MODELVIEW);
        break;

    case IN_GAME:
        gameActive = true;
        doGameplay(deltaT);
        break;

    case BEAT_LEVEL:
        gameActive = false;
        winScreen->drawBkGrnd(x, y);
        break;

    case LOST_LEVEL:
        gameActive = false;
        loseScreen->drawBkGrnd(x, y);
        break;
    }

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}


void _GameManager::update(_Camera* c)     // Altered to use the new button collision, also takes cam now - Jacob
{
    for (int i = 0; i < menuButtons.size(); i++)
    {
        if (menuButtons[i].screen == currentState)
        {
            buttonColliding(i, menuButtons);   // updates brightness every frame
        }
        else
        {
            menuButtons[i].sprite.brightness = 1.0f;
        }
    }

    for (int i = 0; i < menuButtons.size();i++) {
        if (mouseClicked && buttonColliding(i, menuButtons))
        {
            audio->playSnd("sounds/Click.mp3");
        }
    }

    for (int i = 0; i < selectButtons.size(); i++)
    {
        if (selectButtons[i].screen == currentState)
        {
            buttonColliding(i, selectButtons);   // updates brightness every frame
        }
        else
        {
            selectButtons[i].sprite.brightness = 1.0f;
        }
    }

    for (int i = 0; i < selectButtons.size();i++) {
        if (mouseClicked && buttonColliding(i, selectButtons))
        {
            audio->playSnd("sounds/Click.mp3");
        }
    }

    switch (currentState)
    {
    case LANDING:
        if (mouseClicked)
        {
            audio->stopMusic(lastTrack);

            currentState = MAIN_MENU;
            currentScreen = mainMenu;

            audio->engine->setSoundVolume(0.4);
            audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
            lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
        }

        mouseClicked = false;

        break;

    case MAIN_MENU:
        if (mouseClicked && buttonColliding(0, menuButtons))
        {
            currentState = LEVEL_SELECT;
            currentScreen = levelSelect;
        }
        else if (mouseClicked && buttonColliding(1, menuButtons))
        {
            currentState = HOW_TO_PLAY;
            currentScreen = howToPlay;
        }
        else if (mouseClicked && buttonColliding(2, menuButtons))
        {
            exit(0);
        }

        mouseClicked = false;

        break;

    case LEVEL_SELECT:                                              // Resets happen here now - Jacob
        if (mouseClicked && buttonColliding(0, selectButtons))
        {
            audio->stopMusic(lastTrack);

            levelID = 1;
            currentState = IN_GAME;

            resetPlayerPosition();
            resetEnemyPositions();
            resetDoorPosition();

            placeCameraBack(c);

            audio->engine->setSoundVolume(0.4);
            audio->playMusic("sounds/Apocalyptic Echoes - Jimena Contreras.mp3");
            lastTrack = "sounds/Apocalyptic Echoes - Jimena Contreras.mp3";
        }
        else if (mouseClicked && buttonColliding(1, selectButtons))
        {
            audio->stopMusic(lastTrack);

            levelID = 2;
            currentState = IN_GAME;

            resetPlayerPosition();
            resetEnemyPositions();
            resetDoorPosition();

            placeCameraBack(c);

            audio->engine->setSoundVolume(0.4);
            audio->playMusic("sounds/Surface of the Moon - John Patitucci.mp3");
            lastTrack = "sounds/Surface of the Moon - John Patitucci.mp3";
        }
        else if (mouseClicked && buttonColliding(2, selectButtons))
        {
            audio->stopMusic(lastTrack);

            levelID = 3;
            currentState = IN_GAME;

            resetPlayerPosition();
            resetEnemyPositions();
            resetDoorPosition();

            placeCameraBack(c);

            audio->engine->setSoundVolume(0.4);
            audio->playMusic("sounds/Final Boss Battle - Rod Kim.mp3");
            lastTrack = "sounds/Final Boss Battle - Rod Kim.mp3";
        }

        mouseClicked = false;

        break;

    case BEAT_LEVEL:
        if (mouseClicked)
        {
            currentState = MAIN_MENU;
            currentScreen = mainMenu;

            audio->engine->setSoundVolume(0.4);
            audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
            lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
        }

        mouseClicked = false;

        break;

    case LOST_LEVEL:
        if (mouseClicked)
        {
            currentState = MAIN_MENU;
            currentScreen = mainMenu;

            audio->engine->setSoundVolume(0.4);
            audio->playMusic("sounds/Dead Wrong - Jeremy Blake.mp3");
            lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";
        }

        mouseClicked = false;

        break;

    default:

        break;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////





////////////////////////////////// GAMEPLAY RELATED LOGIC ////////////////////////////////////
void _GameManager::resetEnemyPositions() //Note: needs to be above doGameplay(); - Kyle
{
    // Disable all enemies first
    for (int i = 0; i < numEnms; i++)
    {
        myEnms[i].active = false;
        myEnms[i].actionTrigger = myEnms[i].IDLE;
        myEnms[i].isDead = false;
        myEnms[i].deathTimer = 0.0f;
        myEnms[i].isAttacking = false;
        myEnms[i].attackTimer = 0.0f;
        exoMan->resetPlayer();  // Also resets player now
    }

    if (levelID == 1)
    {
        myEnms[0].pos = { -3.0, 0.0, -7.5 };
        myEnms[1].pos = { 3.0, 0.0, -7.5 };
        myEnms[2].pos = { 0.0, 0.0, -12.0 };
        myEnms[3].pos = { -8.0, 0.0, -15.0 };
        myEnms[4].pos = { 8.0, 0.0, -15.0 };

        myEnms[0].setZombieType(myEnms[0].REGULAR);
        myEnms[1].setZombieType(myEnms[1].REGULAR);
        myEnms[2].setZombieType(myEnms[2].FAST);
        myEnms[3].setZombieType(myEnms[3].REGULAR);
        myEnms[4].setZombieType(myEnms[4].REGULAR);

        for (int i = 0; i < 5; i++)
        {
            myEnms[i].active = true;
        }
    }
    else if (levelID == 2)
    {
        myEnms[0].pos = { 10.0, 0.0, -1.0 };
        myEnms[1].pos = { -2.0, 0.0, -9.5 };
        myEnms[2].pos = { 5.0, 0.0, -16.0 };
        myEnms[3].pos = { -7.0, 0.0, -17.0 };
        myEnms[4].pos = { -9.0, 0.0, -4.0 };
        myEnms[5].pos = { -8.0, 0.0, -6.0 };
        myEnms[6].pos = { -2.0, 0.0, -8.5 };

        myEnms[0].setZombieType(myEnms[0].FAST);
        myEnms[1].setZombieType(myEnms[1].QUICK_ATTACK);
        myEnms[2].setZombieType(myEnms[2].QUICK_ATTACK);
        myEnms[3].setZombieType(myEnms[3].LONG_RANGE);
        myEnms[4].setZombieType(myEnms[4].REGULAR);
        myEnms[5].setZombieType(myEnms[5].FAST);
        myEnms[6].setZombieType(myEnms[6].QUICK_ATTACK);

        for (int i = 0; i < 7; i++)
        {
            myEnms[i].active = true;
        }
    }
    else if (levelID == 3)
    {
        myEnms[0].pos = { -6.0, 0.0, -2.0 };
        myEnms[1].pos = { -4.0, 0.0, -5.0 };
        myEnms[2].pos = { 0.0, 0.0, -14.0 };
        myEnms[3].pos = { -6.0, 0.0, -18.0 };
        myEnms[4].pos = { 11.5, 0.0, 1.0 };
        myEnms[5].pos = { -8.0, 0.0, -2.0 };
        myEnms[6].pos = { 2.0, 0.0, -6.0 };
        myEnms[7].pos = { 12.5, 0.0, 0.0 };
        myEnms[8].pos = { 10.5, 0.0, 0.0 };
        myEnms[9].pos = { 11.5, 0.0, 0.0 };

        myEnms[0].setZombieType(myEnms[0].QUICK_ATTACK);
        myEnms[1].setZombieType(myEnms[1].QUICK_ATTACK);
        myEnms[2].setZombieType(myEnms[2].LONG_RANGE);
        myEnms[3].setZombieType(myEnms[3].FAST);
        myEnms[4].setZombieType(myEnms[4].LONG_RANGE);
        myEnms[5].setZombieType(myEnms[5].REGULAR);
        myEnms[6].setZombieType(myEnms[6].FAST);
        myEnms[7].setZombieType(myEnms[7].LONG_RANGE);
        myEnms[8].setZombieType(myEnms[8].LONG_RANGE);
        myEnms[9].setZombieType(myEnms[9].FAST);

        for (int i = 0; i < 10; i++)
        {
            myEnms[i].active = true;
        }
    }

    // Reset enemy animations and rotations
    for (int i = 0; i < numEnms; i++)
    {
        myEnms[i].rot.y = 0.0f;
        myEnms[i].Enms[myEnms[i].IDLE].resetAnimation();
    }
}


void _GameManager::resetPlayerPosition()    // Also should be above doGameplay() - Jacob
{
    exoMan->ActionTrigger = exoMan->IDLE;

    exoMan->pos = { 0.0, 0.0, 0.0 };
    exoMan->rot = { 0.0, 180.0, 0.0 };

    exoMan->ActionTrigger = 0;

    exoMan->ActionTimer = 0.0f;
    exoMan->ActionDuration = 0.0f;

    exoMan->isActionActive = false;

    deathScreenStarted = false;         // Needed for death screen delay - Kyle
    deathScreenTimer = 0.0f;
}

void _GameManager::resetDoorPosition()
{
    doorEntered = false;

    if (levelID == 1)
    {
        myDoor->pos = { 0.0, 0.0, -18.5 };
        myDoor->doorLeftCollision->pos = { -0.8, 0.0, -18.5 };
        myDoor->doorRightCollision->pos = { 0.8, 0.0, -18.5 };
        myDoor->doorEnd->pos = { 0.0, 0.0, -18.7 };
    }
    else if (levelID == 2)
    {
        myDoor2->pos = { -9.0, 0.0, -20.5 };
        myDoor2->doorLeftCollision->pos = { -9.8, 0.0, -20.5 };
        myDoor2->doorRightCollision->pos = { -8.2, 0.0, -20.5 };
        myDoor2->doorEnd->pos = { -9.0, 0.0, -20.7 };
    }
    else if (levelID == 3)
    {
        myDoor3->pos = { 9.5, 0.0, 3.5 };
        myDoor3->doorLeftCollision->pos = { 8.7, 0.0, 3.5 };
        myDoor3->doorRightCollision->pos = { 10.3, 0.0, 3.5 };
        myDoor3->doorEnd->pos = { 9.5, 0.0, 3.7 };
    }
}


void _GameManager::placeCameraBack(_Camera* c)    // Also should be above doGameplay() - Jacob
{
    c->camReset();

    c->des = exoMan->pos;
    c->des.y += 2.0;
}


void _GameManager::doGameplay(float deltaT)     // Now displays the appropiate level selected in the select menu - Jacob
{
    if (gameActive == true)
    {
        if (exoMan->updatePunch(deltaT))
        {
            playerPunch(exoMan);
        }

        for (int i = 0; i < numEnms; i++)
        {
            if (myEnms[i].active)
            {
                myEnms[i].update(deltaT, exoMan->pos, this);
            }
        }

        if (doorEntered)
        {
            audio->stopMusic(lastTrack);
            audio->engine->setSoundVolume(1.0);
            audio->playSnd("sounds/Win.mp3");
            currentState = BEAT_LEVEL;
        }

        if (!exoMan->isLive && !deathScreenStarted)     // manually delay death screen so player death animation plays out - Kyle
        {
            deathScreenStarted = true;
            deathScreenTimer = 0.0f;
        }

        if (deathScreenStarted)
        {
            deathScreenTimer += deltaT;                 // lose game after player is dead - Kyle

            if (deathScreenTimer >= deathScreenDelay)
            {
                audio->stopMusic(lastTrack);
                audio->engine->setSoundVolume(1.0);
                audio->playSnd("sounds/Lose.mp3");
                
                currentState = LOST_LEVEL;
                currentScreen = lostLevel;

                deathScreenStarted = false;
                deathScreenTimer = 0.0f;
            }
        }

    }



    // Put appropiate skybox - Jacob
    if (levelID == 1)
    {
        mySky->drawSkyBox();
    }
    else if (levelID == 2)
    {
        mySky2->drawSkyBox();
    }
    else if (levelID == 3)
    {
        mySky3->drawSkyBox();
    }


    glPushMatrix();                         // Start grouping matrix
    if (currentState == PAUSED_GAME)
    {
        exoMan->drawPlayer(0);
    }
    else
    {
        exoMan->drawPlayer(deltaT);
    }
    glPopMatrix();                          // End grouping matrix

    // Draw the selected level
    if (levelID == 1)
    {
        glPushMatrix();
        if (currentState == PAUSED_GAME)
        {
            myDoor->drawDoor(0);
        }
        else
        {
            myDoor->drawDoor(deltaT);
        }
        glPopMatrix();


        glPushMatrix();
        lv1floor->drawModel();
        lv1crate1->drawModel();
        lv1crate2->drawModel();
        lv1crate3->drawModel();
        glPopMatrix();
    }
    else if (levelID == 2)
    {
        glPushMatrix();
        if (currentState == PAUSED_GAME)
        {
            myDoor2->drawDoor(0);
        }
        else
        {
            myDoor2->drawDoor(deltaT);
        }
        glPopMatrix();


        glPushMatrix();
        lv2floor->drawModel();
        lv2wall1->drawModel();
        lv2wall2->drawModel();
        lv2wall3->drawModel();
        lv2crate1->drawModel();
        lv2crate2->drawModel();
        lv2crate3->drawModel();
        glPopMatrix();
    }
    else if (levelID == 3)
    {
        glPushMatrix();
        if (currentState == PAUSED_GAME)
        {
            myDoor3->drawDoor(0);
        }
        else
        {
            myDoor3->drawDoor(deltaT);
        }
        glPopMatrix();


        glPushMatrix();
        lv3floor->drawModel();
        lv3wall1->drawModel();
        lv3wall2->drawModel();
        lv3wall3->drawModel();
        lv3crate1->drawModel();
        lv3crate2->drawModel();
        lv3crate3->drawModel();
        lv3crate4->drawModel();
        lv3crate5->drawModel();
        glPopMatrix();
    }

    for (int i = 0; i < numEnms; i++)
    {
        if (myEnms[i].active)
        {
            glPushMatrix();
            if (currentState == PAUSED_GAME)
            {
                myEnms[i].drawEnms(0);
            }
            else
            {
                myEnms[i].drawEnms(deltaT);
            }
            glPopMatrix();
        }
    }

}
//////////////////////////////////////////////////////////////////////////////////////////////








////////////////////////////////// COLLISION RELATED LOGIC ////////////////////////////////////
vec3 _GameManager::checkObstacleCollision(_Model* obstacle, float x, float z, float radius)     // Returns the boolean AND movement vectors for later usage - Jacob
{
    float angle = obstacle->rotate.y * PI / 180.0f;

    float cosA = cosf(angle);
    float sinA = sinf(angle);

    // Difference between player and crate positions
    float dx = x - obstacle->pos.x;
    float dz = z - obstacle->pos.z;

    // Transform player position into crate's local coordinate system
    float localX = dx * cosA - dz * sinA;
    float localZ = dx * sinA + dz * cosA;

    // Find closest point on the crate's unrotated box
    float closestX = fmaxf(-obstacle->scale.x, fminf(localX, obstacle->scale.x));
    float closestZ = fmaxf(-obstacle->scale.z, fminf(localZ, obstacle->scale.z));

    float diffX = localX - closestX;
    float diffZ = localZ - closestZ;


    float diffLength = sqrt(pow(diffX, 2) + pow(diffZ, 2));

    float normalX;
    float normalZ;

    if (diffLength != 0.0)
    {
        normalX = diffX / diffLength;
        normalZ = diffZ / diffLength;
    }
    else
    {
        float leftDist = localX + obstacle->scale.x;
        float rightDist = obstacle->scale.x - localX;
        float frontDist = localZ + obstacle->scale.z;
        float backDist = obstacle->scale.z - localZ;

        float lowest = min(min(leftDist, rightDist), min(frontDist, backDist));

        if (lowest == leftDist)
        {
            normalX = -1.0;
            normalZ = 0.0;
        }
        else if (lowest == rightDist)
        {
            normalX = 1.0;
            normalZ = 0.0;
        }
        else if (lowest == frontDist)
        {
            normalX = 0.0;
            normalZ = -1.0;
        }
        else if (lowest == backDist)
        {
            normalX = 0.0;
            normalZ = 1.0;
        }
    }

    float worldNormalX = normalX * cosA + normalZ * sinA;
    float worldNormalZ = normalZ * cosA - normalX * sinA;

    bool collided = (diffX * diffX + diffZ * diffZ) < (radius * radius);

    vec3 finalValue = { worldNormalX, collided, worldNormalZ };

    // Circle versus rotated box collision
    return finalValue;
}


vec3 _GameManager::checkCollision(float x, float z, float radius)      // Altered to work with changed checkObstacleCollision() - Jacob
{
    if (levelID == 1)
    {
        if (checkObstacleCollision(lv1crate1, x, z, radius).y == 1.0) return checkObstacleCollision(lv1crate1, x, z, radius);
        if (checkObstacleCollision(lv1crate2, x, z, radius).y == 1.0) return checkObstacleCollision(lv1crate2, x, z, radius);
        if (checkObstacleCollision(lv1crate3, x, z, radius).y == 1.0) return  checkObstacleCollision(lv1crate3, x, z, radius);

        if (checkObstacleCollision(lv1InvWall1, x, z, radius).y == 1.0) return checkObstacleCollision(lv1InvWall1, x, z, radius);
        if (checkObstacleCollision(lv1InvWall2, x, z, radius).y == 1.0) return checkObstacleCollision(lv1InvWall2, x, z, radius);
        if (checkObstacleCollision(lv1InvWall3, x, z, radius).y == 1.0) return checkObstacleCollision(lv1InvWall3, x, z, radius);
        if (checkObstacleCollision(lv1InvWall4, x, z, radius).y == 1.0) return checkObstacleCollision(lv1InvWall4, x, z, radius);

        if (checkObstacleCollision(myDoor->doorLeftCollision, x, z, radius).y == 1.0) return checkObstacleCollision(myDoor->doorLeftCollision, x, z, radius);
        if (checkObstacleCollision(myDoor->doorRightCollision, x, z, radius).y == 1.0) return checkObstacleCollision(myDoor->doorRightCollision, x, z, radius);

        if (checkObstacleCollision(myDoor->doorEnd, x, z, radius).y == 1.0)
        {
            doorEntered = true;
            return checkObstacleCollision(myDoor->doorEnd, x, z, radius);
        }
    }
    else if (levelID == 2)
    {
        if (checkObstacleCollision(lv2wall1, x, z, radius).y == 1.0) return checkObstacleCollision(lv2wall1, x, z, radius);
        if (checkObstacleCollision(lv2wall2, x, z, radius).y == 1.0) return checkObstacleCollision(lv2wall2, x, z, radius);
        if (checkObstacleCollision(lv2wall3, x, z, radius).y == 1.0) return checkObstacleCollision(lv2wall3, x, z, radius);

        if (checkObstacleCollision(lv2crate1, x, z, radius).y == 1.0) return checkObstacleCollision(lv2crate1, x, z, radius);
        if (checkObstacleCollision(lv2crate2, x, z, radius).y == 1.0) return checkObstacleCollision(lv2crate2, x, z, radius);
        if (checkObstacleCollision(lv2crate3, x, z, radius).y == 1.0) return checkObstacleCollision(lv2crate3, x, z, radius);

        if (checkObstacleCollision(lv2InvWall1, x, z, radius).y == 1.0) return checkObstacleCollision(lv2InvWall1, x, z, radius);
        if (checkObstacleCollision(lv2InvWall2, x, z, radius).y == 1.0) return checkObstacleCollision(lv2InvWall2, x, z, radius);
        if (checkObstacleCollision(lv2InvWall3, x, z, radius).y == 1.0) return checkObstacleCollision(lv2InvWall3, x, z, radius);
        if (checkObstacleCollision(lv2InvWall4, x, z, radius).y == 1.0) return checkObstacleCollision(lv2InvWall4, x, z, radius);

        if (checkObstacleCollision(myDoor2->doorLeftCollision, x, z, radius).y == 1.0) return checkObstacleCollision(myDoor2->doorLeftCollision, x, z, radius);
        if (checkObstacleCollision(myDoor2->doorRightCollision, x, z, radius).y == 1.0) return checkObstacleCollision(myDoor2->doorRightCollision, x, z, radius);

        if (checkObstacleCollision(myDoor2->doorEnd, x, z, radius).y == 1.0)
        {
            doorEntered = true;
            return checkObstacleCollision(myDoor2->doorEnd, x, z, radius);
        }
    }
    else if (levelID == 3)
    {
        if (checkObstacleCollision(lv3wall1, x, z, radius).y == 1.0) return checkObstacleCollision(lv3wall1, x, z, radius);
        if (checkObstacleCollision(lv3wall2, x, z, radius).y == 1.0) return checkObstacleCollision(lv3wall2, x, z, radius);
        if (checkObstacleCollision(lv3wall3, x, z, radius).y == 1.0) return checkObstacleCollision(lv3wall3, x, z, radius);

        if (checkObstacleCollision(lv3crate1, x, z, radius).y == 1.0) return checkObstacleCollision(lv3crate1, x, z, radius);
        if (checkObstacleCollision(lv3crate2, x, z, radius).y == 1.0) return checkObstacleCollision(lv3crate2, x, z, radius);
        if (checkObstacleCollision(lv3crate3, x, z, radius).y == 1.0) return checkObstacleCollision(lv3crate3, x, z, radius);
        if (checkObstacleCollision(lv3crate4, x, z, radius).y == 1.0) return checkObstacleCollision(lv3crate4, x, z, radius);
        if (checkObstacleCollision(lv3crate5, x, z, radius).y == 1.0) return checkObstacleCollision(lv3crate5, x, z, radius);

        if (checkObstacleCollision(lv3InvWall1, x, z, radius).y == 1.0) return checkObstacleCollision(lv3InvWall1, x, z, radius);
        if (checkObstacleCollision(lv3InvWall2, x, z, radius).y == 1.0) return checkObstacleCollision(lv3InvWall2, x, z, radius);
        if (checkObstacleCollision(lv3InvWall3, x, z, radius).y == 1.0) return checkObstacleCollision(lv3InvWall3, x, z, radius);
        if (checkObstacleCollision(lv3InvWall4, x, z, radius).y == 1.0) return checkObstacleCollision(lv3InvWall4, x, z, radius);

        if (checkObstacleCollision(myDoor3->doorLeftCollision, x, z, radius).y == 1.0) return checkObstacleCollision(myDoor3->doorLeftCollision, x, z, radius);
        if (checkObstacleCollision(myDoor3->doorRightCollision, x, z, radius).y == 1.0) return checkObstacleCollision(myDoor3->doorRightCollision, x, z, radius);

        if (checkObstacleCollision(myDoor3->doorEnd, x, z, radius).y == 1.0)
        {
            doorEntered = true;
            return checkObstacleCollision(myDoor3->doorEnd, x, z, radius);
        }
    }

    vec3 blank = { 0.0, 0.0, 0.0 };

    return blank;
}

bool _GameManager::checkEnemyCollision(_Enemy* current, float x, float z, float minDistance)
{
    for (int i = 0; i < numEnms; i++)
    {
        if (&myEnms[i] != current && myEnms[i].active && !myEnms[i].isDead) // Allows enemies to walk through dead enemies
        {
            float dx = x - myEnms[i].pos.x;
            float dz = z - myEnms[i].pos.z;

            float distanceSquared = dx * dx + dz * dz;

            if (distanceSquared < minDistance * minDistance)
            {
                return true;
            }
        }
    }

    return false;
}

void _GameManager::playerPunch(_Player* player) // Player punch collision
{
    if (!player->isLive) return;

    float angle = player->rot.y * PI / 180.0f;
    float forwardX = sinf(angle);
    float forwardZ = cosf(angle);

    float punchRange = 1.25f;
    float minimumDot = 0.5f;

    for (int i = 0; i < numEnms; i++)
    {
        _Enemy* enemy = &myEnms[i];

        if (!enemy->active || enemy->isDead)
            continue;

        float dx = enemy->pos.x - player->pos.x;
        float dz = enemy->pos.z - player->pos.z;

        float distance = sqrtf(dx * dx + dz * dz);

        if (distance <= punchRange && distance > 0.001f)
        {
            float dot = (dx * forwardX + dz * forwardZ) / distance;

            if (dot >= minimumDot)
            {
                enemy->beginDeath();
                audio->playSnd("sounds/Impact_Punch.mp3");
                audio->playSnd("sounds/Zombie_Defeat.mp3");
            }
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////