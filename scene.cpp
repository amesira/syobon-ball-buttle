//===================================================
// scene.cpp [シーン制御]
// 
// 作成者：北村美羽　　作成日：2025/02/19
//===================================================
#include"main.h"
#include"screen.h"

#include"player.h"

#include"sound.h"

//===================================================
// マクロ定義
//===================================================
#define SCENE_WINDOW_SPEED (1.5f)
#define CLOSED_FRAME (120)

//===================================================
// グローバル宣言
//===================================================
bool IsSceneMovement = false;
bool IsClose;
float WindowPosX;
int ClosedFrame;
SCENE MovementScene;

//===================================================
// シーン遷移初期化処理
//===================================================
void InitializeSceneMovement() {
    IsSceneMovement = false;
    IsClose = false;
    WindowPosX = 0.0f;
    ClosedFrame = -1;
    MovementScene = SCENE_TITLE;
}

//===================================================
// シーン遷移更新処理
//===================================================
void UpdateSceneMovement() {
    if (IsSceneMovement) {
        
        if (ClosedFrame > 0) {
            ClosedFrame--;
            WindowPosX = 40.0f;
        }
        else if (IsClose) {
            WindowPosX += SCENE_WINDOW_SPEED;
            if (WindowPosX >= 40.0f) {
                WindowPosX = 40.0f;
                ClosedFrame = CLOSED_FRAME;
                IsClose = false;

                /* シーン遷移 */
                SetScene(MovementScene);
            }
        }
        else {
            if (abs(WindowPosX - 40.0f) < 0.02f) {
                PlaySound_SE(SE_OPEN_DOOR);
            }

            WindowPosX -= SCENE_WINDOW_SPEED;
            if (!IsClose && WindowPosX <= 0.0f) {
                IsSceneMovement = false;
            }

            
        }
    }
}

//===================================================
// シーン遷移書き込み処理
//===================================================
void WriteSceneMovement() {
    for (int i = 0; i < SCREEN_SIZE_HEIGHT; i++) {
        if (i == 0 || i >= SCREEN_SIZE_HEIGHT - 2) {
            SetColor(COLOR_TYPE_BG,GetColors()[COLOR_BLOCK_ORANGE]);
        }
        else {
            SetColor(COLOR_TYPE_BG, { 20,20,20 });
        }

        for (int j = 0; j < (int)WindowPosX; j++) {
            if (j >= (int)WindowPosX - 2) {
                SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BLOCK_ORANGE]);
            }

            SetScreen(j, i, " ");
            SetScreen(SCREEN_SIZE_WIDTH - j - 1, i, " ");
        }
    }
}

//===================================================
// シーン遷移設定処理
//===================================================
void SetSceneMovement(SCENE _scene) {
    IsSceneMovement = true;
    IsClose = true;
    WindowPosX = 0.0f;
    ClosedFrame = -1;
    MovementScene = _scene;
}