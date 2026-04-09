//===================================================
// direction.cpp [演出制御]
// 
// 作成者：北村美羽　　作成日：2025/02/18
//===================================================
#include"main.h"
#include "screen.h"

#include"direction.h"

#include"explosion.h"

#include"sound.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// グローバル宣言（変数）
//===================================================
DIRECTION Direction[DIRECTION_MAX];

#pragma region 演出基本処理
//===================================================
// 演出初期化処理
//===================================================
void InitializeDirection() {
    for (int i = 0; i < DIRECTION_MAX; i++) {
        /* パラメータ初期化 */
        Direction[i].basePos = { 0.0f,0.0f };
        Direction[i].type = DIRECTION_TYPE_SHOOTDOWN;
        Direction[i].frameCnt = 0;
        Direction[i].effectSpawn = 0;
        Direction[i].isFixedDisplay = false;

        Direction[i].aColor = GetColors()[COLOR_WHITE];
        Direction[i].bColor = GetColors()[COLOR_WHITE];

        Direction[i].isFixedLooks = false;
        strcpy(Direction[i].directionLooks, "");

        Direction[i].isUse = false;
    }
}

//===================================================
// 演出更新処理
//===================================================
void UpdateDirection() {
    for (int i = 0; i < DIRECTION_MAX; i++) {
        if (Direction[i].isUse) {
            Direction[i].frameCnt++;

            if (Direction[i].frameCnt >= Direction[i].displayCnt && !Direction[i].isFixedDisplay) {
                Direction[i].isUse = false;
            }
            else {
                switch (Direction[i].type) {
                case DIRECTION_TYPE_SP_HOT:
                    PlaySound_SE(SE_BEEP_1);
                    break;
                }
            }
        }
    }
}

//===================================================
// 演出書き込み処理
//===================================================
void WriteDirection() {
    for (int i = 0; i < DIRECTION_MAX; i++) {
        if (Direction[i].isUse) {
            if (Direction[i].frameCnt % Direction[i].effectSpawn < (Direction[i].effectSpawn + 1) / 2) {
                /* 固定変数 */
                float speed = 1.5f;
                int spawn = 15;
                VECTOR2 vel = { 0.0f,-0.5f };

                /* 設定 */
                int length = Direction[i].length;
                COLOR_RGB color;

                /* パラパラのエフェクトをセット */
                int r = rand() % length;
                if (r < 1) {
                    color = Direction[i].aColor;
                }
                else if (r < 2) {
                    r += 1;
                    color = Direction[i].bColor;
                }
                else if (r < length - 3) {
                    r += 1;
                    color = Direction[i].aColor;
                }
                else if (r < length - 2) {
                    r += 1;
                    color = Direction[i].bColor;
                }
                else {
                    r += 2;
                    color = Direction[i].aColor;
                }

                if (abs(vel.y) > abs(vel.x)) {
                    SetExplosion({ (float)(Direction[i].basePos.x + r), Direction[i].basePos.y }, vel, color, spawn,
                        Direction[i].isFixedLooks,Direction[i].directionLooks);
                }
                else {
                    SetExplosion({ Direction[i].basePos.x , (float)(Direction[i].basePos.y + r) }, vel, color, spawn,
                        Direction[i].isFixedLooks, Direction[i].directionLooks);
                }
            }
        }
    }
}

void FinalizeDirection(void) {

}

#pragma endregion

//===================================================
// ゲッター
//===================================================
DIRECTION* GetDirection() {
    return Direction;
}

//===================================================
// 演出設定関数（セッター）
//===================================================
int SetDirection(VECTOR2 _basePos, DIRECTION_TYPE _type,int _length) {
    for (int i = 0; i < DIRECTION_MAX; i++) {
        if (!Direction[i].isUse) {
            Direction[i].isUse = true;

            /* パラメータ初期化 */
            Direction[i].basePos = _basePos;
            Direction[i].type = _type;
            Direction[i].frameCnt = 0;

            /* 設定 */
            Direction[i].length = _length;
            Direction[i].effectSpawn = 1;
            Direction[i].displayCnt = 80;
            Direction[i].isFixedDisplay = false;
            Direction[i].aColor = GetColors()[COLOR_WHITE];
            Direction[i].bColor = GetColors()[COLOR_WHITE];

            Direction[i].isFixedLooks = false;
            strcpy(Direction[i].directionLooks, "");
            
            /* 演出タイプによっての設定 */
            switch (_type) {
            case DIRECTION_TYPE_SHOOTDOWN:
                Direction[i].aColor = { 200,200,200 };
                Direction[i].bColor = { 0,200,200 };
                Direction[i].basePos.y = SCREEN_SIZE_HEIGHT;
                Direction[i].isFixedLooks = true;
                strcpy(Direction[i].directionLooks, "｜");
                break;
            case DIRECTION_TYPE_SP_HOT:
                Direction[i].aColor = GetColors()[COLOR_FIRE_RED];
                Direction[i].bColor = GetColors()[COLOR_FIRE_ORANGE];
                break;
            case DIRECTION_TYPE_SP_READY:
                Direction[i].aColor = GetColors()[COLOR_YELLOW];
                Direction[i].bColor = GetColors()[COLOR_CYAN];
                Direction[i].displayCnt = 0;
                Direction[i].isFixedDisplay = true;
                break;
            }

            return i;
        }
    }
    return -1;
}
