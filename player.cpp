//===================================================
// player.cpp [プレイヤー制御]
// 
// 作成者：北村美羽　　作成日：2024/12/11
//===================================================
#include"main.h"
#include"screen.h"

#include"block.h"

#include"player.h"
#include"collision.h"

#include"animation.h"

#include"ball.h"

#include"explosion.h"

#include"direction.h"

#include"sound.h"

#include"kakasi.h"

#include"ui.h"

#include"score.h"

#include"manager.h"
#include"game.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define JUMP_FORCE     (-0.5f)   // ジャンプ力
#define ACCEL_FORCE    (0.5f)    // 加速力
#define SPEED_LIMIT    (0.5f)    // 制限速度

#define DAMAGE_BLINKING_FRAME (5)   // 被ダメージ時の点滅感覚

//===================================================
// グローバル変数
//===================================================
bool IsPlayerPlaying;

PLAYER Player[PLAYER_MAX];

bool isPlayerJumpTrigger[PLAYER_MAX];   // ジャンプキーを押している
bool isPlayerThrowTrigger[PLAYER_MAX];

int keyUp[PLAYER_MAX] = { PK_W,PK_UP };
int keyDown[PLAYER_MAX] = { PK_S,PK_DOWN };
int keyLeft[PLAYER_MAX] = { PK_A,PK_LEFT };
int keyRight[PLAYER_MAX] = { PK_D,PK_RIGHT };
int keyBallThrow[PLAYER_MAX] = { PK_C,PK_M };

int controlX[PLAYER_MAX] = { PJ1_XPOS,PJ2_XPOS };
int controlY[PLAYER_MAX] = { PJ1_YPOS,PJ2_YPOS };
int controlButton[PLAYER_MAX] = { PJ1_BTNS,PJ2_BTNS };

int catchFrame[PLAYER_MAX] = { 0,0 };
int respawnFrame[PLAYER_MAX] = { 0,0 };

int SpriteFixedFrame[PLAYER_MAX] = { 0,0 };

bool InOperation[PLAYER_MAX];

COLOR_RGB PlayerColor[PLAYER_MAX];

ANIMATION playerIdleAnim;
ANIMATION playerSquatAnim;
ANIMATION playerWalkAnim;
ANIMATION playerDamagedAnim;
ANIMATION playerCatchedAnim;

ANIMATION playerSpHotAnim;

ANIMATION playerOpeAnim;

int PlayerScore[PLAYER_MAX][SCORE_TYPE_MAX];

int PlayerReadySpEffectNum[PLAYER_MAX];

/* スペシャルが当たる時間 */
int SpCollisionFrame[PLAYER_MAX];
TRANSFORM SpCollisionTrandform[PLAYER_MAX];

char idleAnim[4][6][32] = { { " ∧, , ∧",
                              "(;`・ω・)",
                              "/       ｏ",
                              "しー - Ｊ" },
                            { "  ∧, , ∧",
                              " (;`・ω・)",
                              " /      ｏ",
                              "しー - Ｊ" },

                            { "  ∧ , ,∧",
                              " (・ω・`;)",
                              "ｏ       L",
                              " しー - Ｊ" },
                           {  " ∧ , ,∧",
                              "(・ω・`;)",
                              "ｏ      L",
                              " しー - Ｊ" }, };

char opeAnim[4][6][32] = { {  " ∧, , ∧",
                              "(;`ーωー)",
                              "/       ◇",
                              "しー - Ｊ" },
                            { "  ∧, , ∧",
                              " (;`ーωー)",
                              " /      ◇",
                              "しー - Ｊ" },

                            { "  ∧ , ,∧",
                              " (ーωー`;)",
                              "◇       L",
                              " しー - Ｊ" },
                           {  " ∧ , ,∧",
                              "(ーωー`;)",
                              "◇      L",
                              " しー - Ｊ" }, };

char squatAnim[4][6][32] = { { " ∧, , ∧",
                               "(;`・ω・)",
                               "しー - Ｊｏ" },
                             { "  ∧, , ∧",
                               " (;`・ω・)",
                               "しー - Ｊｏ" },
     
                             { "  ∧ , ,∧",
                               " (・ω・`;)",
                               "ｏしー - Ｊ" },
                            {  " ∧ , ,∧",
                               "(・ω・`;)",
                               "ｏしー - Ｊ" }, };

char walkAnim[4][6][32] = { { "  ∧, ,∧",
                              " ( ;`・ω)",
                              "/       ｏ",
                              "しー - Ｊ" },
                            { "   ∧, ,∧",
                              "  ( ;`・ω)",
                              "/       ｏ",
                              "しー - Ｊ" },

                            { "  ∧, ,∧",
                              " (ω・`; )",
                              "ｏ      L",
                              "  しー - Ｊ" },
                           {  " ∧, ,∧",
                              "(ω・`; )",
                              "ｏ      L",
                              "  しー - Ｊ" }, };

char damagedAnim[4][6][32] = { { " ∧, , ∧",
                                 "(;`＞ω＜)",
                                 "/       ｏ",
                                 "つー - つ" },

                               { " ∧ , ,∧",
                                 " (＞ω＜`;)",
                                 "ｏ      L",
                                 " Cー - C" },};

char catchedAnim[4][6][32] = { { "∧, , ∧",
                                 "(;`＞ω・)ｏ",
                                 "/     ",
                                 "Uー - つ" },

                               { "　 ∧ , ,∧",
                                 "ｏ(・ω＜`;)",
                                 "          L",
                                 "   C ー - U" }, };

char spHotAnim[4][6][32] = { { "   ∧ ,, ∧",
                               "ｏ（`・ω・`）ｏ",
                               "  /      L",
                               "  しー -  Ｊ" }, };

//===================================================
// プロトタイプ宣言
//===================================================
void InitializePlayerAnimation(void);

void UpdatePlayer_SetInput(int n);
void UpdatePlayer_CollisionBlock(int n);
void UpdatePlayer_CollisionWall(int n);
void UpdatePlayer_ThrowBall(int n);
void UpdatePlayer_Animation(int n);

void UpdatePlayer_Sp(int n);
void UpdatePlayer_SpArea(int n);

#pragma region プレイヤー基本関数
//===================================================
// プレイヤー初期化
//===================================================
void InitializePlayer(void) {
    
    InitializePlayerAnimation();

    IsPlayerPlaying = false;

    for (int n = 0; n < PLAYER_MAX; n++) {
        /* プレイヤー構造体の初期化 */
        switch (n) {
        case 0:
            Player[n].transform.pos = { 20.0f,-3.0f };
            Player[n].isReverse = false;
            break;
        case 1:
            Player[n].transform.pos = { 48.0f,-3.0f };
            Player[n].isReverse = true;
            break;
        }
        Player[n].transform.oldPos = Player[n].transform.pos;
        Player[n].transform.size = { 8.0f,4.0f };

        Player[n].collider.anchor = { 1.0f,0.0f };
        Player[n].normalSize = { 8.0f,4.0f };
        Player[n].squatSize = { 8.0f,3.0f };
        Player[n].collider.size = Player[n].normalSize;
        Player[n].triggerCollider.anchor = { -4.0f,2.0f };
        Player[n].triggerCollider.size = { 8.0f + 12.0f,6.0f };

        Player[n].vel.x = 0.0f;
        Player[n].vel.y = 0.1f;
        Player[n].isJump = false;

        Player[n].pOnBlock = NULL;
        Player[n].catchBallNum = -1;
        Player[n].pCathBall = NULL;

        Player[n].cntDamageFrame = -1;
        Player[n].point = 0;

        Player[n].cntBlinkingFrame = -1;

        Player[n].spPoint = 0;

        Player[n].isCollision = true;

        Player[n].spAreaCollider.anchor = { -2.0f,0.0f };
        Player[n].spAreaCollider.size = { strlen("/       ｏ") + 4.0f,30.0f };

        Player[n].isRespawn = false;

        Player[n].isUse = false;

        SetAddress_PlayerHp(n, &Player[n]);

        SpCollisionFrame[n] = 0;
        SpCollisionTrandform[n] = Player[n].transform;

        /* 入力トリガーの初期化 */
        isPlayerJumpTrigger[n] = false;
        isPlayerThrowTrigger[n] = false;

        /* 入力判定の初期化 */
        Player[n].input.inputPlayerLeft = false;
        Player[n].input.inputPlayerRight = false;
        Player[n].input.inputPlayerUp = false;
        Player[n].input.inputPlayerDown = false;
        Player[n].input.inputPlayerAction = false;
        Player[n].input.inputPlayerJump = false;

        /* ボールを投げる方向の初期化 */
        Player[n].throwDirection = 0.0f;

        /* アニメーションを設定 */
        Player[n].pSetAnim = &playerIdleAnim;
        Player[n].spriteNum = 0;
        Player[n].oldSpriteNum = Player[n].spriteNum;

        SpriteFixedFrame[n] = 0;

        InOperation[n] = false;

        for (int i = 0; i < SCORE_TYPE_MAX; i++) {
            PlayerScore[n][i] = 0;
        }

        Player[n].isChargeSp = false;

        PlayerReadySpEffectNum[n] = -1;
    }
}

void SetPlayerColor(int _playerNum,COLOR_RGB _color) {
    PlayerColor[_playerNum] = _color;
}

COLOR_RGB GetPlayerColor(int _playerNum) {
    return PlayerColor[_playerNum];
}

//===================================================
// プレイヤー更新処理
//===================================================
void UpdatePlayer(void) {
    for (int n = 0; n < PLAYER_MAX; n++) {
        if (Player[n].isUse) {
            /* 1フレーム前の座標を格納 */
            Player[n].transform.oldPos = Player[n].transform.pos;

            /* 投げ方向を真っすぐに近づける */
            if (Player[n].throwDirection > 0.1f)Player[n].throwDirection -= 0.05f;
            if (Player[n].throwDirection < -0.1f)Player[n].throwDirection += 0.05f;

            /* フレームカウント処理 */
            Player[n].cntDamageFrame--;
            Player[n].cntBlinkingFrame--;
            catchFrame[n]--;
            respawnFrame[n]--;
            SpCollisionFrame[n]--;

            /* SPポイント処理 */
            if (Player[n].spPoint > SP_RATE_MAX) {
                Player[n].spPoint = SP_RATE_MAX;
            }
            if (Player[n].spPoint < 0) {
                Player[n].spPoint = 0;
            }

            /* リスボーン設定 */
            if (respawnFrame[n] < 0 && Player[n].isRespawn) {
                Player[n].isRespawn = false;
            }

            /* 縦移動 */
            Player[n].transform.pos.x += Player[n].vel.x;
            if (Player[n].cntDamageFrame < 0) {
                Player[n].vel.x *= PLAYER_FRICTION_FORCE;
            }
            if (Player[n].vel.x<0.01f && Player[n].vel.x>-0.01f) {
                Player[n].vel.x = 0.0f;
            }

            /* 横移動 */
            Player[n].transform.pos.y += Player[n].vel.y;
            Player[n].vel.y += PLAYER_GRAVITY_FORCE;

            /* ブロックに乗っている場合 */
            if (Player[n].pOnBlock != NULL) {
                Player[n].transform.pos.x += Player[n].pOnBlock->vel.x;
            }

            /* 入力確認処理 */
            UpdatePlayer_SetInput(n);

            if (IsPlayerPlaying && !InOperation[n]) {
                if ((Player[n].cntDamageFrame < 0 && !Player[n].isRespawn) || (respawnFrame[n] < 240 && Player[n].isRespawn)) {
                    /* ジャンプ */
                    if (Player[n].input.inputPlayerUp || Player[n].input.inputPlayerJump) {
                        if (!isPlayerJumpTrigger[n]) { // Triggerの挙動
                            isPlayerJumpTrigger[n] = true;

                            if (!Player[n].isJump) {
                                Player[n].vel.y = JUMP_FORCE;
                                Player[n].isJump = true;
                            }
                        }
                        Player[n].throwDirection = -1.0f; // 投げ方向を上に
                    }
                    else {
                        isPlayerJumpTrigger[n] = false;
                    }

                    /* 下入力 */
                    if (Player[n].input.inputPlayerDown) {
                        Player[n].throwDirection = 1.0f; // 投げ方向を
                        Player[n].collider.size = Player[n].squatSize; // コライダーを小さく

                        /* HOTボールをチャージする */
                        if (Player[n].pCathBall != NULL) {
                            if (Player[n].spPoint >= SP_RATE_MAX && Player[n].pCathBall->isSp) {
                                Player[n].isChargeSp = true;

                                /* SPポイントを０に戻す */
                                Player[n].spPoint = 0;

                                /* ボールは消す */
                                Player[n].pCathBall->isUse = false;

                                /* お互い情報をNULLに */
                                SetParentBall(Player[n].catchBallNum, NULL);
                                Player[n].catchBallNum = -1;
                                Player[n].pCathBall = NULL;

                                /* エフェクトを消す */
                                GetDirection()[PlayerReadySpEffectNum[n]].isUse = false;
                                PlayerReadySpEffectNum[n] = -1;

                                PlaySound_SE(SE_CHARGE);
                            }
                        }
                    }
                    else {
                        Player[n].collider.size = Player[n].normalSize;
                    }

                    /* SPゲージがたまっているよ！！ */
                    if (Player[n].spPoint >= SP_RATE_MAX) {
                        if (PlayerReadySpEffectNum[n] == -1) {
                            PlayerReadySpEffectNum[n] = SetDirection(Player[n].transform.pos, DIRECTION_TYPE_SP_READY);
                        }
                        else {
                            GetDirection()[PlayerReadySpEffectNum[n]].basePos = Player[n].transform.pos;
                        }
                        PlaySound_SE(SE_FULL_POWER);
                    }

                    /* x座標の移動 */
                    Player[n].isMoving = false;
                    if (!Player[n].input.inputPlayerDown) {
                        if (Player[n].input.inputPlayerRight) {         // 右移動→
                            Player[n].vel.x += ACCEL_FORCE;
                            Player[n].isReverse = false;
                            Player[n].isMoving = true;
                        }
                        else if (Player[n].input.inputPlayerLeft) {    // 左移動←
                            Player[n].vel.x -= ACCEL_FORCE;
                            Player[n].isReverse = true;
                            Player[n].isMoving = true;
                        }

                    }
                }
            }

            /* 速度制限 */
            if (Player[n].vel.x > SPEED_LIMIT) {
                Player[n].vel.x = SPEED_LIMIT;
            }
            else if (Player[n].vel.x < -SPEED_LIMIT) {
                Player[n].vel.x = -SPEED_LIMIT;
            }

            /* ブロック処理 */
            UpdatePlayer_CollisionBlock(n);

            /* 壁の処理 */
            UpdatePlayer_CollisionWall(n);

            if (IsPlayerPlaying && !InOperation[n]) {
                /* ボールを投げる */
                UpdatePlayer_ThrowBall(n);
            }

            /* 被ダメージ処理 */
            if (Player[n].cntDamageFrame < 0 && !InOperation[n]) {
                for (int i = 0; i < BALL_MAX; i++) {
                    BALL* pBall = GetBall();
                    if ((pBall + i)->isUse && (pBall + i)->attackState != -1 && (pBall + i)->pParentTransform == NULL && !Player[n].isRespawn) {
                        if (GetCollisionDirection(Player[n].transform, (pBall + i)->transform, Player[n].collider, (pBall + i)->collider) > -1
                            && (pBall + i)->attackState != n) {
                            /* ダメージフレーム処理 */
                            Player[n].cntDamageFrame = 40;
                            Player[n].cntBlinkingFrame = 40;

                            /* 相手のポイントに加算 */
                            Player[abs(n - 1)].spPoint += 1;
                            Player[abs(n - 1)].point += SCORE_POINT_BALL;
                            PlayerScore[abs(n - 1)][SCORE_TYPE_BALL]++;

                            /* プレイヤーが飛ばされる */
                            VECTOR2 blownDirect = { 0.3f ,-0.4f };
                            if ((pBall + i)->vel.x < 0)blownDirect.x *= -1.0f;
                            Player[n].vel = blownDirect;

                            /* 効果音を鳴らす */
                            PlaySound_SE(SE_DAMAGE);
                        }
                    }
                }
            }

            /* SPダメージ処理 */
            if (SpCollisionFrame[n] > 0) {
                UpdatePlayer_SpArea(n);
            }

            /* アニメーションの更新 */
            UpdatePlayer_Animation(n);
        }
    }
}

void UpdatePlayer_SetInput(int n) {
    // iが０ならjoystick、１ならキーボードだけ
    // ゲームパッドを繋げずに値を使おうとするとめちゃめちゃ重くなるので気を付ける
    if (GetConnectGamepadState()) {
        Player[n].input.inputPlayerLeft = inport(keyLeft[n]) || (abs(inport(controlX[n]) - JOYSTICK_POS_MIN) < 30 && inport(controlX[n]) != -1);
        Player[n].input.inputPlayerRight = inport(keyRight[n]) || (abs(inport(controlX[n]) - JOYSTICK_POS_MAX) < 30 && inport(controlX[n]) != -1);
        Player[n].input.inputPlayerUp = inport(keyUp[n]) || (abs(inport(controlY[n]) - JOYSTICK_POS_MIN) < 30 && inport(controlY[n]) != -1);
        Player[n].input.inputPlayerDown = inport(keyDown[n]) || (abs(inport(controlY[n]) - JOYSTICK_POS_MAX) < 30 && inport(controlY[n]) != -1);

        Player[n].input.inputPlayerAction = inport(keyBallThrow[n]) || inport(controlButton[n]) == JOYSTICK_BTNS_B;
        Player[n].input.inputPlayerJump = inport(controlButton[n]) == JOYSTICK_BTNS_A;
    }
    else {
        Player[n].input.inputPlayerLeft = inport(keyLeft[n]);
        Player[n].input.inputPlayerRight = inport(keyRight[n]);

        Player[n].input.inputPlayerUp = inport(keyUp[n]);
        Player[n].input.inputPlayerDown = inport(keyDown[n]);

        Player[n].input.inputPlayerAction = inport(keyBallThrow[n]);
        Player[n].input.inputPlayerJump = inport(keyUp[n]);
    }
}

void UpdatePlayer_CollisionBlock(int n) {
    BLOCK* pBlock = GetBlock(); // ブロック実体の先頭アドレス
    Player[n].pOnBlock = NULL;     // 乗っているブロック情報をリセット
    if (Player[n].isCollision) {
        for (int i = 0; i < MAX_BLOCK; i++) {
            if ((pBlock + i)->isUse) {
                /* 上に乗る */
                COLLIDER onCollider = (pBlock + i)->collider;
                onCollider.size.y += 1.0f;
                if (CheckBoxCollider3(Player[n].transform, (pBlock + i)->transform, Player[n].collider, onCollider, DIRECT_DOWN)) {
                    /* 着地 */
                    if (Player[n].vel.y > 0.0f) {
                        if (Player[n].input.inputPlayerDown && IsPlayerPlaying && (pBlock + i)->type == BLOCK_TYPE_PLATFORM) { // すり抜け

                        }
                        else {
                            /* 重力が下方向なら重力リセット */
                            Player[n].vel.y = 0.0f;
                            Player[n].isJump = false;

                            /* 位置をブロックの上に固定 */
                            Player[n].transform.pos.y = (pBlock + i)->transform.pos.y - (pBlock + i)->transform.size.y;

                            /* 乗っているブロック情報を格納 */
                            Player[n].pOnBlock = (pBlock + i);
                        }
                        break;
                    }
                }
            }
        }
    }
}

void UpdatePlayer_CollisionWall(int n) {
    if (Player[n].transform.pos.y > WALL_EDGE_DOWN) {     // 下の壁
        if (!Player[n].isRespawn) {
            if (Player[n].isCollision) {
                /* 相手のスコアに加算 */
                Player[abs(n - 1)].point += SCORE_POINT_FALL;
                PlayerScore[abs(n-1)][SCORE_TYPE_FALL]++;

                /* フレーム処理 */
                Player[n].cntDamageFrame = 40;
                Player[n].cntBlinkingFrame = 480;

                /* 少し浮く */
                Player[n].vel.x = 0.0f;
                Player[n].vel.y = -0.4f;
                
                /* 撃墜エフェクト */
                SetDirection({ Player[n].transform.pos.x,0.0f }, DIRECTION_TYPE_SHOOTDOWN);
                PlaySound_SE(SE_DOWN);
            }
            else {
                Player[abs(n - 1)].point += SCORE_POINT_SP;
                PlayerScore[abs(n - 1)][SCORE_TYPE_SP]++;
            }

            /* エフェクトを消す */
            if (PlayerReadySpEffectNum[n] != -1) {
                GetDirection()[PlayerReadySpEffectNum[n]].isUse = false;
                PlayerReadySpEffectNum[n] = -1;
            }

            Player[abs(n - 1)].spPoint += 1;

            /* プレイヤーのスペシャルをリセット */
            Player[n].spPoint -= 3;
            if (Player[n].spPoint < 0) {
                Player[n].spPoint = 0;
            }
            Player[n].isChargeSp = false;

            /* お互い情報をNULLに */
            SetParentBall(Player[n].catchBallNum, NULL);
            Player[n].catchBallNum = -1;
            Player[n].pCathBall = NULL;

            respawnFrame[n] = 240;
            Player[n].isCollision = false;
            Player[n].isRespawn = true;
        }
        else if (respawnFrame[n] < 240-80) {
            Player[n].vel = { 0.0f,0.0f };
            Player[n].transform.pos.x = 40.0f - 6.0f;
            Player[n].transform.pos.y = WALL_EDGE_UP - 2.0f;
            SetBlock({ 40.0f - 6.0f,WALL_EDGE_UP - 1.0f }, { 12.0f,1.0f }, BLOCK_TYPE_RESPAWN, 0, { 0.0f,0.15f });

            Player[n].cntBlinkingFrame = 180;
            Player[n].isCollision = true;
        }
    }
    else if (Player[n].transform.pos.y < WALL_EDGE_UP) { // 上の壁

    }

    for (int i = 0; i < MAX_BLOCK; i++) {
        if (GetBlock()[i].isUse && GetBlock()[i].type == BLOCK_TYPE_WALL) {
            if (GetCollisionDirection(Player[n].transform, GetBlock()[i].transform, Player[n].collider, GetBlock()[i].collider) == 0) {
                if (Player[n].transform.pos.x + Player[n].collider.anchor.x + Player[n].collider.size.x > WALL_EDGE_RIGHT) {
                    Player[n].transform.pos.x = WALL_EDGE_RIGHT - Player[n].collider.size.x - Player[n].collider.anchor.x;
                }
                else if (Player[n].transform.pos.x < WALL_EDGE_LEFT) { // 左の壁
                    Player[n].transform.pos.x = WALL_EDGE_LEFT;
                }
            }
        }
    }
}

void UpdatePlayer_ThrowBall(int n) {
    BALL* pBall = GetBall();

    /* 投げる処理 */
    if (Player[n].input.inputPlayerAction) {
        if (!isPlayerThrowTrigger[n]) {
            isPlayerThrowTrigger[n] = true;

            if (Player[n].isChargeSp) {
                Player[n].isChargeSp = false;
                UpdatePlayer_Sp(n);
            }
            else if (Player[n].pCathBall == NULL) { // ボールを持っていないのでキャッチの動き
                for (int i = 0; i < BALL_MAX; i++) {
                    if ((pBall + i)->isUse && (pBall + i)->pParentTransform == NULL) {
                        if (GetCollisionDirection(Player[n].transform, (pBall + i)->transform, Player[n].triggerCollider, (pBall + i)->collider) > -1) {
                            /* 相手が投げたボールをキャッチできた */
                            if ((pBall + i)->attackState == abs(n - 1)) {
                                Player[n].cntDamageFrame = -1;  // ダメージ状態を解除
                                Player[n].spPoint += 3; // SPを一気にもらえる

                                catchFrame[n] = 40;
                                Player[n].vel.y = -0.5f;

                                /* ボールを燃やす */
                                AddBallHotLevel(i, 2);

                                /* エフェクト */
                                if (Player[n].isReverse) {
                                    SetExplosionDiffusion({ Player[n].transform.pos.x - 1.0f,Player[n].transform.pos.y - 7.0f }, 0.5f, { 200,200,0 });
                                }
                                else {
                                    SetExplosionDiffusion({ Player[n].transform.pos.x + 10.0f,Player[n].transform.pos.y - 7.0f }, 0.5f, { 200,200,0 });
                                }

                                PlaySound_SE(SE_CATCH);
                            }
                            else { // 普通に拾う
                                PlaySound_SE(SE_CATCH);
                            }

                            /* ボール情報を取得 */
                            Player[n].catchBallNum = i;
                            Player[n].pCathBall = (pBall + i);

                            /* ボールをペアレント */
                            SetParentBall(Player[n].catchBallNum, &Player[n].transform, &Player[n].isReverse, &Player[n].pSetAnim);
                            SetAttackState(Player[n].catchBallNum, n);

                            break;  // １個ボールを持ったらおしまい
                        }
                    }
                }
            }
            else {
                /* 投げエフェクトをセット */
                SetExplosionDiffusion((pBall + Player[n].catchBallNum)->transform.pos, 0.3f);

                /* 力を加える */
                int directX = 1.0f;
                if (Player[n].isReverse)directX *= -1;

                int arrow = 0;
                if (Player[n].throwDirection < -0.1f)arrow = -1;
                if (Player[n].throwDirection > 0.1f)arrow = 1;

                /* ボールを投げる */
                AddForceBall(Player[n].catchBallNum, directX, arrow);
                SetAttackState(Player[n].catchBallNum, n);

                /* 矢印の残像を消す */
                VECTOR2 ballSidePos = Player[n].pCathBall->transform.pos;
                SetScreen(ballSidePos.x, ballSidePos.y + arrow, "  ");

                /* お互い情報をNULLに */
                SetParentBall(Player[n].catchBallNum, NULL);
                Player[n].catchBallNum = -1;
                Player[n].pCathBall = NULL;

                /* 効果音を鳴らす */
                PlaySound_SE(SE_THROW);
            }
        }
    }
    else isPlayerThrowTrigger[n] = false;
}

void UpdatePlayer_Sp(int n) {
    /* アニメーション設定 */
    Player[n].pSetAnim = &playerSpHotAnim;
    SpriteFixedFrame[n] = 50;

    /* 攻撃の演出 */
    VECTOR2 basePos = { Player[n].transform.pos.x + Player[n].spAreaCollider.anchor.x ,
        Player[n].transform.pos.y + Player[n].spAreaCollider.anchor.y };
    SetDirection(basePos, DIRECTION_TYPE_SP_HOT, Player[n].spAreaCollider.size.x);

    /* スペシャル判定があるフレーム */
    SpCollisionFrame[n] = 40;
    SpCollisionTrandform[n] = Player[n].transform;

    PlaySound_SE(SE_FIRE);
}

// スペシャルの攻撃判定
void UpdatePlayer_SpArea(int n) {
    /* 相手に当たったかの判定 */
    if (GetCollisionDirection(SpCollisionTrandform[n], Player[abs(n - 1)].transform, Player[n].spAreaCollider, Player[abs(n - 1)].collider) == DIRECT_NONE
        && !Player[abs(n - 1)].isRespawn && Player[abs(n - 1)].isCollision) {

        Player[abs(n - 1)].cntDamageFrame = 80;
        Player[abs(n - 1)].cntBlinkingFrame = 80;
        Player[abs(n - 1)].vel.y = -0.4f;
        Player[abs(n - 1)].isCollision = false;
    }

    KAKASI* pKakasi = GetKakasiAddress();
    for (int i = 0; i < KAKASI_MAX; i++) {
        if (pKakasi[i].isUse && pKakasi[i].isCollision) {
            if (GetCollisionDirection(SpCollisionTrandform[n], pKakasi[i].transform, Player[n].spAreaCollider, pKakasi[i].collider)
                == DIRECT_NONE) {

                pKakasi[i].cntBlinkingFrame = 80;
                pKakasi[i].vel.y = -0.4f;
                pKakasi[i].isCollision = false;
            }
        }
    }
}

void UpdatePlayer_Animation(int n) {
    /* 1個前のスプライト情報を保存 */
    Player[n].pOldAnim = Player[n].pSetAnim;
    Player[n].oldSpriteNum = Player[n].spriteNum;

    /* アニメーションの変更 */
    SpriteFixedFrame[n]--;
    if (SpriteFixedFrame[n] <= 0) {
        if (InOperation[n]) {
            Player[n].pSetAnim = &playerOpeAnim;
        }
        else if (catchFrame[n] >= 0) {
            Player[n].pSetAnim = &playerCatchedAnim;
        }
        else if (Player[n].cntDamageFrame >= 0) {
            Player[n].pSetAnim = &playerDamagedAnim;
        }
        else if (Player[n].isMoving) {
            Player[n].pSetAnim = &playerWalkAnim;
        }
        else if (Player[n].input.inputPlayerDown) {
            Player[n].pSetAnim = &playerSquatAnim;
        }
        else {
            Player[n].pSetAnim = &playerIdleAnim;
        }
    }

    /* スプライト反転処理 */
    if (Player[n].pSetAnim->beReverse) {
        if (Player[n].isReverse && Player[n].spriteNum < Player[n].pSetAnim->maxSprite) {
            // 現在左向きだが、スプライト番号が右向き
            Player[n].spriteNum += Player[n].pSetAnim->maxSprite;
        }
        else if (!Player[n].isReverse && Player[n].spriteNum > Player[n].pSetAnim->maxSprite - 1) {
            // 現在右向きだが、スプライト番号が左向き
            Player[n].spriteNum -= Player[n].pSetAnim->maxSprite;
        }
    }

    /* スプライトを更新 */
    Player[n].cntAnimFrame++;
    if (Player[n].cntAnimFrame > 7) {
        Player[n].cntAnimFrame = 0;
        Player[n].spriteNum++;

        /* 左右の向きでリセット値と最大値を設定 */
        int resetNum = 0;
        int maxNum = Player[n].pSetAnim->maxSprite;
        if (Player[n].isReverse && Player[n].pSetAnim->beReverse) {
            maxNum += Player[n].pSetAnim->maxSprite;
            resetNum += Player[n].pSetAnim->maxSprite;
        }

        /* 最大値以上なら値をリセット */
        if (Player[n].spriteNum > maxNum - 1) {
            if (Player[n].pSetAnim->isLoop) {
                Player[n].spriteNum = resetNum;
            }
            else {
                Player[n].spriteNum = maxNum - 1;
            }
        }
    }
}

//===================================================
// プレイヤー描画処理
//===================================================
void WritePlayer(void) {
    COLOR_RGB* pColors = GetColors();

    for (int n = 0; n < PLAYER_MAX; n++) {
        if (Player[n].isUse) {
            /* プレイヤーの色変え */
            SetColor(COLOR_TYPE_TEXT, PlayerColor[n]);
            if (InOperation[n]) {
                // 色を薄く
                SetColor(COLOR_TYPE_TEXT, { PlayerColor[n].r / 2,PlayerColor[n].g / 2,PlayerColor[n].b / 2 });
            }

            /* プレイヤー実体の描画 */
            if (Player[n].cntBlinkingFrame >= 0 && Player[n].cntBlinkingFrame % (DAMAGE_BLINKING_FRAME * 2) < DAMAGE_BLINKING_FRAME) {
                // 描画しない
            }
            else {
                WriteSprite(Player[n].transform.pos, Player[n].pSetAnim->sprites[Player[n].spriteNum]);
            }

            if (Player[n].isChargeSp) { // SPの範囲を書く
                VECTOR2 basePos = Player[n].transform.pos;

                for (int i = 0; i < Player[n].spAreaCollider.size.y; i++) {
                    for (int j = 0; j < Player[n].spAreaCollider.size.x; j++) {
                        SetColorArea(basePos.x + Player[n].spAreaCollider.anchor.x + j, basePos.y + Player[n].spAreaCollider.anchor.y - i, COLOR_TYPE_BG, { 60,0,0 });
                    }
                }
            }
            else if (Player[n].pCathBall != NULL) {
                int arrow = 0;
                if (Player[n].throwDirection < -0.1f)arrow = -1;
                if (Player[n].throwDirection > 0.1f)arrow = 1;

                char arrowStr[16] = "";
                VECTOR2 ballSidePos = Player[n].pCathBall->transform.pos;

                if (!Player[n].isReverse) {
                    switch ((int)arrow) {
                    case 0:
                        strcpy(arrowStr, "→");
                        break;
                    case -1:
                        strcpy(arrowStr, "／");
                        break;
                    case 1:
                        strcpy(arrowStr, "＼");
                        break;
                    }
                    ballSidePos.x += strlen(Player[n].pCathBall->ballLooks);
                }
                else {
                    switch ((int)arrow) {
                    case 0:
                        strcpy(arrowStr, "←");
                        break;
                    case -1:
                        strcpy(arrowStr, "＼");
                        break;
                    case 1:
                        strcpy(arrowStr, "／");
                        break;
                    }
                    ballSidePos.x -= 2.0f;
                }

                SetScreen(ballSidePos.x, ballSidePos.y + arrow, arrowStr);
            }

            /* 色を元に戻す */
            SetColor(COLOR_TYPE_TEXT, pColors[COLOR_WHITE]);
            SetColor(COLOR_TYPE_BG, pColors[COLOR_BG]);
        }
    }
}

//===================================================
// プレイヤー終了処理
//===================================================
void FinalizePlayer(void) {
    for (int n = 0; n < PLAYER_MAX; n++) {
        if (Player[n].isUse) {
            /* スコアをセット */
            SetScore(SCORE_TYPE_BALL, n, PlayerScore[n][SCORE_TYPE_BALL]);
            SetScore(SCORE_TYPE_FALL, n, PlayerScore[n][SCORE_TYPE_FALL]);
            SetScore(SCORE_TYPE_SP, n, PlayerScore[n][SCORE_TYPE_SP]);
            SetScore(SCORE_TYPE_TOTAL, n, Player[n].point);
        }
    }
}
#pragma endregion

//===================================================
// プレイヤーの実体のアドレス取得関数（ゲッター）
//===================================================
PLAYER* GetPlayer(void) {
    return Player;
}

//===================================================
// プレイヤーアニメーションの初期化
//===================================================
void InitializePlayerAnimation(void) {
    /* Idleアニメーション設定 */
    strcpy(playerIdleAnim.name, "PlayerIdleAnim");
    playerIdleAnim.isLoop = true;
    playerIdleAnim.beReverse = true;
    playerIdleAnim.maxSprite = 2;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerIdleAnim.sprites[i].data[j], idleAnim[i][j]);
        }
    }

    /* Opeアニメーション設定 */
    strcpy(playerOpeAnim.name, "PlayerOpeAnim");
    playerOpeAnim.isLoop = true;
    playerOpeAnim.beReverse = true;
    playerOpeAnim.maxSprite = 2;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerOpeAnim.sprites[i].data[j], opeAnim[i][j]);
        }
    }

    /* Squatアニメーション設定 */
    strcpy(playerSquatAnim.name, "PlayerSquatAnim");
    playerSquatAnim.isLoop = true;
    playerSquatAnim.beReverse = true;
    playerSquatAnim.maxSprite = 2;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerSquatAnim.sprites[i].data[j], squatAnim[i][j]);
        }
    }

    /* Walkアニメーション設定 */
    strcpy(playerWalkAnim.name, "PlayerWalkAnim");
    playerWalkAnim.isLoop = true;
    playerWalkAnim.beReverse = true;
    playerWalkAnim.maxSprite = 2;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerWalkAnim.sprites[i].data[j], walkAnim[i][j]);
        }
    }

    /* 被ダメージアニメーション設定 */
    strcpy(playerDamagedAnim.name, "PlayerDamagedAnim");
    playerDamagedAnim.isLoop = false;
    playerDamagedAnim.beReverse = true;
    playerDamagedAnim.maxSprite = 1;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerDamagedAnim.sprites[i].data[j], damagedAnim[i][j]);
        }
    }

    /* キャッチアニメーション設定 */
    strcpy(playerCatchedAnim.name, "PlayerCatchedAnim");
    playerCatchedAnim.isLoop = false;
    playerCatchedAnim.beReverse = true;
    playerCatchedAnim.maxSprite = 1;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerCatchedAnim.sprites[i].data[j], catchedAnim[i][j]);
        }
    }

    /* SPアニメーション設定 */
    strcpy(playerSpHotAnim.name, "PlayerSpHotAnim");
    playerSpHotAnim.isLoop = false;
    playerSpHotAnim.beReverse = false;
    playerSpHotAnim.maxSprite = 1;
    for (int i = 0; i < 1; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(playerSpHotAnim.sprites[i].data[j], spHotAnim[i][j]);
        }
    }
}

void SetPlayerPlaying(bool _set) {
    IsPlayerPlaying = _set;
}

bool GetPlayerPlaying(void) {
    return IsPlayerPlaying;
}

bool* GetOperationState(int _playerNum) {
    return &InOperation[_playerNum];
}

PLAYER_INPUT GetPlayerInput(int _playerNum) {
    return Player[_playerNum].input;
}

void SetPlayerCnt(int _cnt) {
    if (_cnt < PLAYER_MAX) {
        Player[GetGameNumber()].isUse = true;
    }
    else {
        for (int i = 0; i < PLAYER_MAX; i++) {
            Player[i].isUse = true;
        }
    }
}