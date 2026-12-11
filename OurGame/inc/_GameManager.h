#ifndef _MENU_H
#define _MENU_H

#include <_PRLX.h>
#include <_Player.h>
#include <_Enemy.h>
#include <_Model.h>
#include <_Quad.h>
#include <_SkyBox.h>
#include <_Sounds.h>
#include <_Camera.h>
#include <_EndDoor.h>
#include <vector>

#define numEnms 10

class _GameManager
{
    public:
        _GameManager();
        virtual ~_GameManager();

        _PRLX* titleScreen = new _PRLX();
        _PRLX* menuScreen = new _PRLX();
        _PRLX* levelSelectScreen = new _PRLX();
        _PRLX* howToPlayScreen = new _PRLX();
        _PRLX* gameBgScreen = new _PRLX();
        _PRLX* winScreen = new _PRLX();
        _PRLX* loseScreen = new _PRLX();
        
        _Quad* pausePopup = new _Quad(0, 0, 7.58001, 0, 0, 0, 0.45, 0.25, 0.0, 1.0);

        _Player* exoMan = new _Player();           // The Player
        _Enemy myEnms[numEnms];                    // The Enemies
        
        _EndDoor* myDoor = new _EndDoor();         // The End Door
        _EndDoor* myDoor2 = new _EndDoor();         // The End Door
        _EndDoor* myDoor3 = new _EndDoor();         // The End Door
        bool doorEntered = false;

        _SkyBox* mySky = new _SkyBox();
        _SkyBox* mySky2 = new _SkyBox();
        _SkyBox* mySky3 = new _SkyBox();

        _Sounds* audio = new _Sounds();    // Plays click sounds on every button - Jacob

        void initMenu();
        void activateMenu(float, float, float);
        void doGameplay(float);
        
        void update(_Camera*);

        // Two collision functions - Kyle
        vec3 checkCollision(float x, float z, float radius);        // Checks all obstacles in a level, altered to handle angled stuff - Jacob
        vec3 checkObstacleCollision(_Model* obstacle, float x, float z, float radius);  // Checks individual obstacles, altered to handle angled stuff - Jacob
        
        void playerPunch(_Player* player);

        void resetEnemyPositions();
        void resetPlayerPosition();     // Resets player at every level beginning - Jacob
        void resetDoorPosition();
        
        void placeCameraBack(_Camera*);     // Places camera back at every level beginning - Jacob

        bool checkEnemyCollision(_Enemy* current, float x, float z, float minDistance);
        bool gameActive = true;

        enum {titlePage, mainMenu, levelSelect, howToPlay, paused, gameBG, beatLevel, lostLevel};
        enum {LANDING, MAIN_MENU, LEVEL_SELECT, HOW_TO_PLAY, PAUSED_GAME, IN_GAME, BEAT_LEVEL, LOST_LEVEL};

        int currentScreen;
        int currentState;

        float deathScreenTimer = 0.0f;
        float deathScreenDelay = 1.85f; // Must match player's death animation length - Kyle
        bool deathScreenStarted = false;

        struct button
        {
            _Quad sprite;

            float xPos = -1;
            float yPos = -1;
            float zPos = -1;

            float width = -1;
            float height = -1;
            
            int screen = -1;
        };

        button startButton;
        button helpButton;
        button exitButton;

        button lvl1Button;
        button lvl2Button;
        button lvl3Button;

        vector<button> menuButtons = { startButton, helpButton, exitButton };   // New Gamw, Help, Exit - Jacob
        vector<button> selectButtons = { lvl1Button, lvl2Button, lvl3Button };  // 1, 2, 3 - Jacob

        void drawButtons(vector<button>& buttons);                      // Both of these now take in different button vectors so we can make as many as we want - Jacob
        bool buttonColliding(int index, vector<button>& buttons);       // 

        vec2 buttonScale = { 1.0, 1.0 };
        vec2 mousePos;

        bool mouseClicked = false;

        int levelID = 1;    // Determines what objects to use and where to place them - Jacob

        ///////////////////////////////////////// Level 1 /////////////////////////////////////////////////
        _Model* lv1floor = new _Model(0.0, -3.0, -9.0, 10.0, 3.0, 10.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv1crate1 = new _Model(0.0, 1.0, -5.0, 1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv1crate2 = new _Model(-5.0, 1.0, -12.0, 1.0, 1.0, 1.0, 0.0, 45.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv1crate3 = new _Model(5.0, 1.0, -12.0, 1.0, 1.0, 1.0, 0.0, -45.0, 0.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv1InvWall1 = new _Model(0.0, 0.0, 1.0, 10.0, 0.1, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv1InvWall2 = new _Model(0.0, 0.0, -19.0, 10.0, 0.1, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv1InvWall3 = new _Model(-10.0, 0.0, -9.0, 10.0, 0.1, 0.0, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv1InvWall4 = new _Model(10.0, 0.0, -9.0, 10.0, 0.1, 0.0, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        ///////////////////////////////////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////// Level 2 /////////////////////////////////////////////////
        _Model* lv2floor = new _Model(0.0, -3.0, -9.0, 12.0, 3.0, 12.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv2wall1 = new _Model(3.0, 1.5, -5.0, 9.0, 1.5, 0.8, 0.0, 0.0, 180.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2wall2 = new _Model(-3.0, 1.5, -12.0, 9.0, 1.5, 0.8, 0.0, 0.0, 180.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2wall3 = new _Model(3.0, 1.5, -20.0, 9.0, 1.5, 0.8, 0.0, 0.0, 180.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv2crate1 = new _Model(-7.0, 0.8, -0.75, 0.8, 0.8, 0.8, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2crate2 = new _Model(5.0, 1.0, -7.5, 1.0, 1.0, 1.0, 0.0, 30.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2crate3 = new _Model(-3.0, 0.6, -16.0, 0.6, 0.6, 1.0, 0.0, 30.0, 0.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv2InvWall1 = new _Model(0.0, 0.0, 3.0, 12.0, 0.1, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2InvWall2 = new _Model(0.0, 0.0, -21.0, 12.0, 0.1, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2InvWall3 = new _Model(-12.0, 0.0, -9.0, 12.0, 0.1, 0.0, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv2InvWall4 = new _Model(12.0, 0.0, -9.0, 12.0, 0.1, 0.0, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        ///////////////////////////////////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////// Level 3 /////////////////////////////////////////////////
        _Model* lv3floor = new _Model(0.0, -3.0, -9.0, 13.0, 3.0, 13.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv3wall1 = new _Model(5.3, 1.5, -6.0, 10.0, 1.5, 0.8, 0.0, 90.0, 180.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3wall2 = new _Model(-1.5, 1.5, -11.0, 6.0, 1.5, 0.8, 0.0, 0.0, 180.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3wall3 = new _Model(0.0, 1.5, -21.2, 13.0, 1.5, 0.8, 0.0, 0.0, 180.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv3crate1 = new _Model(-9.0, 1.25, 1.0, 1.25, 1.25, 1.25, 0.0, 55.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3crate2 = new _Model(-1.0, 1.25, -5.5, 1.25, 1.25, 1.25, 0.0, 30.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3crate3 = new _Model(-5.0, 0.6, -14.5, 0.6, 0.6, 1.0, 0.0, -30.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3crate4 = new _Model(1.0, 0.6, -17.5, 0.6, 0.6, 0.6, 0.0, 30.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3crate5 = new _Model(9.5, 0.6, -8.0, 5.0, 0.6, 0.6, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);

        _Model* lv3InvWall1 = new _Model(0.0, 0.0, 4.0, 13.0, 0.1, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3InvWall2 = new _Model(0.0, 0.0, -22.0, 13.0, 0.1, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3InvWall3 = new _Model(-13.0, 0.0, -9.0, 13.0, 0.1, 0.0, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        _Model* lv3InvWall4 = new _Model(13.0, 0.0, -9.0, 13.0, 0.1, 0.0, 0.0, 90.0, 0.0, 1.0, 1.0, 1.0, 1.0);
        ///////////////////////////////////////////////////////////////////////////////////////////////////

        const char* lastTrack = "sounds/Dead Wrong - Jeremy Blake.mp3";

    protected:

    private:
};

#endif // _MENU_H
