//===================================================
// ball.cpp [ボール制御]
// 
// 作成者：北村美羽　　作成日：2025/02/05
//===================================================
#include"main.h"
#include"screen.h"

#include"block.h"

#include"ball.h"
#include"collision.h"

#include"player.h"

#include"sound.h"

#include"animation.h"

#include"explosion.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define PLAYER_GRAVITY_FORCE  (0.02f)   // 重力
#define JUMP_FORCE     (-0.5f)   // ジャンプ力

#define AIR_REISTANCE  (0.98f)    // 空気抵抗
#define PLAYER_FRICTION_FORCE (0.65f)    // 摩擦力
#define SPEED_LIMIT    (1.5f)    // 制限速度

#define DIFFUSION_POWER (0.3f)

#define LEVEL_UP_SPEED (0.7f)
//===================================================
// グローバル変数
//===================================================
BALL Ball[BALL_MAX];

char HotBall[3]   = { 'H','O','T' };

int fireEffectFrame[BALL_MAX];

//===================================================
// プロトタイプ宣言
//===================================================
void UpdateBall_CollisionBlock(int n);
void UpdateBall_CollisionWall(int n);
void UpdateBall_FusionBall(int n);

void ChangeLooksBall(char _looks[8], int _n);

#pragma region ボール基本関数
//===================================================
// ボール初期化
//===================================================
void InitializeBall(void) {
    for (int n = 0; n < BALL_MAX; n++) {
        Ball[n].transform.pos = { 30.0f,3.0f };
        Ball[n].transform.oldPos = Ball[n].transform.pos;
        Ball[n].transform.size = { 3.0f,1.0f };
        Ball[n].collider.anchor = { -2.0f,0.0f };
        Ball[n].collider.size = Ball[n].transform.size;
        Ball[n].triggerCollider = Ball[n].collider;
        Ball[n].vel.x = 0.0f;
        Ball[n].vel.y = 0.1f;

        Ball[n].pOnBlock = NULL;

        Ball[n].pParentTransform = NULL;
        Ball[n].pParentReverse = NULL;

        Ball[n].ppPlayerAnim = NULL;

        Ball[n].isUse = false;
        Ball[n].attackState = -1;

        Ball[n].isSp = false;
        Ball[n].hotLv = 0;

        Ball[n].ballColor = GetColors()[COLOR_WHITE];

        fireEffectFrame[n] = 0;

        strcpy(Ball[n].ballLooks, "");
    }
}

//===================================================
// ボール更新処理
//===================================================
void UpdateBall(void) {
    for (int n = 0; n < BALL_MAX; n++) {
        if (Ball[n].isUse) {
            /* 1フレーム前の座標を格納 */
            Ball[n].transform.oldPos = Ball[n].transform.pos;

            /* 色を格納 */
            if (Ball[n].attackState >= 0) {
                COLOR_RGB ballColor = GetPlayerColor(Ball[n].attackState);
                Ball[n].ballColor = ballColor;
            }
            else {
                Ball[n].ballColor = GetColors()[COLOR_WHITE];
            }

            if (Ball[n].pParentTransform == NULL) {
                /* 縦移動 */
                Ball[n].transform.pos.x += Ball[n].vel.x;

                if (Ball[n].pOnBlock != NULL) {
                    Ball[n].vel.x *= PLAYER_FRICTION_FORCE;
                }
                else { // 空気抵抗
                    Ball[n].vel.x *= AIR_REISTANCE;
                }

                if (Ball[n].vel.x<0.01f && Ball[n].vel.x>-0.01f) {
                    Ball[n].vel.x = 0.0f;
                }

                /* 横移動 */
                Ball[n].transform.pos.y += Ball[n].vel.y;
                Ball[n].vel.y += PLAYER_GRAVITY_FORCE;

                /* ブロックに乗っている場合 */
                if (Ball[n].pOnBlock != NULL) {
                    Ball[n].transform.pos.x += Ball[n].pOnBlock->vel.x;
                }

                /* 速度制限 */
                if (Ball[n].vel.y > SPEED_LIMIT) {
                    Ball[n].vel.y = SPEED_LIMIT;
                    if (abs(Ball[n].transform.pos.x) < SCREEN_SIZE_WIDTH / 2) {
                        Ball[n].vel.x = 0.2f;
                    }
                    else {
                        Ball[n].vel.x = -0.2f;
                    }
                }

                /* ブロック処理 */
                UpdateBall_CollisionBlock(n);

                /* 壁の処理 */
                UpdateBall_CollisionWall(n);

                /* ボールがくっつく処理 */
                UpdateBall_FusionBall(n);
            }
            else {
                VECTOR2 setPos = { 0.0f,0.0f };
                ANIMATION* pAnim = *Ball[n].ppPlayerAnim;
                if (*Ball[n].pParentReverse) {
                    setPos = { -1.0f,-1.0f };
                    setPos.x -= strlen(Ball[n].ballLooks) - 1;
                    if (strcmp(pAnim->name, "PlayerCatchedAnim") == 0) {
                        setPos.x += 1.0f;
                        setPos.y -= 2.0f;
                    }
                }
                else { 
                    setPos = { 10.0f,-1.0f };
                    if (strcmp(pAnim->name, "PlayerCatchedAnim") == 0) {
                        //setPos.x -= 1.0f;
                        setPos.y -= 2.0f;
                    }
                }

                Ball[n].transform.pos.x = Ball[n].pParentTransform->pos.x + setPos.x;
                Ball[n].transform.pos.y = Ball[n].pParentTransform->pos.y + setPos.y;
            }
        }
    }
}

#pragma region ボール更新処理のサブ関数
// ブロックとの衝突処理
void UpdateBall_CollisionBlock(int n) {
    BLOCK* pBlock = GetBlock(); // ブロック実体の先頭アドレス
    Ball[n].pOnBlock = NULL;     // 乗っているブロック情報をリセット
    for (int i = 0; i < MAX_BLOCK; i++) {
        if ((pBlock + i)->isUse) {
            /* 上に乗る */
            TRANSFORM onTransform = (pBlock + i)->transform;
            onTransform.pos.y -= 1.0f;
            if (CheckBoxCollider3(Ball[n].transform, onTransform, Ball[n].collider, (pBlock + i)->collider, DIRECT_DOWN)) {
                /* 着地 */
                if (Ball[n].vel.y > 0.5f) {
                    /* 床にバウンド */
                    Ball[n].vel.y *= 0.6f;

                    SetExplosionDiffusion(Ball[n].transform.pos, DIFFUSION_POWER);

                    /* リバウンド */
                    ReboundBall(n, false, true);

                    /* ホットレベルを上げる */
                    if (abs(Ball[n].vel.y) > LEVEL_UP_SPEED) {
                        AddBallHotLevel(n, 1);
                    }

                    /* 乗っているブロック情報を格納 */
                    Ball[n].pOnBlock = (pBlock + i);

                    //PlaySound_SE(SE_BOUND);

                    break;
                }
                else if (Ball[n].vel.y > 0.0f) {
                    /* 重力が下方向なら重力リセット */
                    Ball[n].vel.y = 0.0f;

                    /* 位置をブロックの上に固定 */
                    Ball[n].transform.pos.y = (pBlock + i)->transform.pos.y - 1.0f;

                    /* 乗っているブロック情報を格納 */
                    Ball[n].pOnBlock = (pBlock + i);

                    break;
                }
            }

            /* ブロックにぶつかる */
            int colDirect = GetCollisionDirection(Ball[n].transform, (pBlock + i)->transform, Ball[n].collider, (pBlock + i)->collider);
            if (colDirect > -1) {
                switch ((DIRECT)colDirect) {
                case DIRECT_UP:
                    Ball[n].transform.pos.y = (pBlock + i)->transform.pos.y + Ball[n].transform.size.y;
                    SetExplosionDiffusion(Ball[n].transform.pos, DIFFUSION_POWER);
                    ReboundBall(n, false, true);

                    /* ホットレベルを上げる */
                    if (abs(Ball[n].vel.y) > LEVEL_UP_SPEED) {
                        AddBallHotLevel(n, 1);
                    }
                    break;
                }
                break;
            }
        }
    }
}

// 壁との衝突処理
void UpdateBall_CollisionWall(int n) {
    if (Ball[n].transform.pos.y > WALL_EDGE_DOWN) {     // 下の壁
        /* 下まで落ちたら上から降ってくるように */
        Ball[n].transform.pos.y = WALL_EDGE_UP;
    }
    else if (Ball[n].transform.pos.y < WALL_EDGE_UP) { // 上の壁
        Ball[n].transform.pos.y = WALL_EDGE_UP;
        if (Ball[n].vel.y < 0.0f) {
            Ball[n].vel.y = 0.05f;
        }
    }

    if (Ball[n].transform.pos.x + Ball[n].transform.size.x - 1.0f >= WALL_EDGE_RIGHT) {     // 右の壁
        Ball[n].transform.pos.x = WALL_EDGE_RIGHT - Ball[n].transform.size.x + 1.0f;

        /* 反発エフェクトの色 */
        COLOR_RGB effectColor = Ball[n].ballColor;
        effectColor.r /= 2;
        effectColor.g /= 2;
        effectColor.b /= 2;

        /* リバウンド処理 */
        SetExplosionDiffusion(Ball[n].transform.pos, DIFFUSION_POWER, effectColor);
        ReboundBall(n, true, false);

        /* 反発力 */
        if (abs(Ball[n].vel.x) < 1.0f) {
            Ball[n].vel.x += -1.0f;
            Ball[n].vel.y += -0.25f;
        }

        /* ホットレベルを上げる */
        if (abs(Ball[n].vel.x) > LEVEL_UP_SPEED * 2) {
            AddBallHotLevel(n, 1);
        }

        //PlaySound_SE(SE_BOUND);
    }
    else if (Ball[n].transform.pos.x <= WALL_EDGE_LEFT) { // 左の壁
        Ball[n].transform.pos.x = WALL_EDGE_LEFT;

        /* 反発エフェクトの色 */
        COLOR_RGB effectColor = Ball[n].ballColor;
        effectColor.r /= 2;
        effectColor.g /= 2;
        effectColor.b /= 2;

        /* リバウンド処理 */
        SetExplosionDiffusion(Ball[n].transform.pos, DIFFUSION_POWER, effectColor);
        ReboundBall(n, true, false);

        /* 反発力 */
        if (abs(Ball[n].vel.x) < 1.0f) {
            Ball[n].vel.x += 1.0f;
            Ball[n].vel.y += -0.25f;
        }

        /* ホットレベルを上げる */
        if (abs(Ball[n].vel.x) > LEVEL_UP_SPEED * 2) {
            AddBallHotLevel(n, 1);
        }

        //PlaySound_SE(SE_BOUND);
    }

    /* 速度が0なら状態を戻す */
    if (abs(Ball[n].vel.x) < 0.05f && abs(Ball[n].vel.y) < 0.05f) {
        Ball[n].attackState = -1;
    }
}

// ボール合成処理
void UpdateBall_FusionBall(int n) {
    for (int i = n + 1; i < BALL_MAX; i++) {   // 自分より番号の大きいボールとの衝突を確認
        if (Ball[i].isUse) {

            int colDirect = GetCollisionDirection(Ball[n].transform, Ball[i].transform, Ball[n].collider, Ball[i].triggerCollider);
            if (colDirect == DIRECT_NONE) {
                char aResult[8] = " ";
                char bResult[8] = " ";

                /* ボールの文字を合成 */
                FusionBall_HOT(aResult, bResult, Ball[n].ballLooks, Ball[i].ballLooks);

                if (strcmp(aResult, Ball[n].ballLooks) != 0 && strcmp(aResult, Ball[i].ballLooks)!=0) { // 変化なければ何も動かない

                    if (abs(Ball[n].vel.x) < 0.05f && abs(Ball[n].vel.y) < 0.05f) {
                        /* iの方に合わせる */
                        if (strcmp(aResult, "") != 0) {
                            ChangeLooksBall(aResult, i);
                        }

                        if (strcmp(bResult, "") != 0) {
                            ChangeLooksBall(bResult, n);
                        }
                        else {
                            AddBallHotLevel(i, Ball[n].hotLv);
                            Ball[n].isUse = false;
                        }
                    }
                    else if (abs(Ball[i].vel.x) < 0.05f && abs(Ball[i].vel.y) < 0.05f) {
                        if (strcmp(aResult, Ball[i].ballLooks) == 0 || strcmp(bResult, Ball[n].ballLooks) == 0) {
                            char tmpResult[8];
                            strcpy(tmpResult, aResult); // 入れ替える
                            strcpy(aResult, bResult);
                            strcpy(bResult, tmpResult);
                        }

                        /* nの方に合わせる */
                        if (strcmp(aResult, "") != 0) {
                            ChangeLooksBall(aResult, n);
                        }

                        if (strcmp(bResult, "") != 0) {
                            ChangeLooksBall(bResult, i);
                        }
                        else {
                            AddBallHotLevel(n, Ball[i].hotLv);
                            Ball[i].isUse = false;
                        }
                    }
                    else {
                        /* どちらも動いている */
                        if (strcmp(aResult, "") != 0 && strcmp(bResult, "") != 0) {
                            /* ボールに変化がない */
                            if (strcmp(aResult, Ball[n].ballLooks) == 0 || strcmp(bResult, Ball[i].ballLooks) == 0) {
                                char tmpResult[8];
                                strcpy(tmpResult, aResult); // 入れ替える
                                strcpy(aResult, bResult);
                                strcpy(bResult, tmpResult);
                            }

                            /* 結果ボールが２つ */
                            ChangeLooksBall(aResult, i);
                            ChangeLooksBall(bResult, n);
                            ReboundBall(i, true, false);
                            ReboundBall(n, true, false);
                            Ball[i].vel.y += -0.3f;
                            Ball[n].vel.y += -0.3f;

                            if (abs(Ball[i].vel.x) < 0.1f && abs(Ball[n].vel.x) < 0.1f) {
                                if (Ball[i].transform.pos.x < Ball[n].transform.pos.x) {
                                    Ball[i].vel.x = -2.0f;
                                    Ball[n].vel.x = 2.0f;
                                }
                                else {
                                    Ball[i].vel.x = 2.0f;
                                    Ball[n].vel.x = -2.0f;
                                }
                            }
                        }
                        else if (strcmp(aResult, "") != 0) {
                            /* 結果ボールが１つ */
                            ChangeLooksBall(aResult, i);
                            Ball[i].vel.x += Ball[n].vel.x;
                            Ball[i].vel.y += Ball[n].vel.y;

                            AddBallHotLevel(i, Ball[n].hotLv);
                            Ball[n].isUse = false;
                        }
                    }
                }
            }
        }
    }
}

#pragma endregion

//===================================================
// ボール描画処理
//===================================================
void WriteBall(void) {
    COLOR_RGB* pColors = GetColors();
    for (int n = 0; n < BALL_MAX; n++) {
        if (Ball[n].isUse) {
            /* 色を変更 */
            SetColor(COLOR_TYPE_TEXT, Ball[n].ballColor);

            float t = (float)Ball[n].hotLv / (float)HOT_LEVEL_MAX;
            if (Ball[n].hotLv == 0)t = 0.0f;
            SetColor(COLOR_TYPE_BG, GetColorGradient({ 50,50,50 }, pColors[COLOR_DARK_RED], t));

            /* ボール実体の描画 */
            SetScreen(Ball[n].transform.pos.x, Ball[n].transform.pos.y, Ball[n].ballLooks);

            /* 色を元に戻す */
            SetColor(COLOR_TYPE_TEXT, pColors[COLOR_WHITE]);
            SetColor(COLOR_TYPE_BG, pColors[COLOR_BG]);

            if (Ball[n].hotLv > 0) {
                /* 炎エフェクトをセット */
                fireEffectFrame[n]++;
                if (fireEffectFrame[n] == 50 * (1.1f - t)) {
                    SetExplosion({ Ball[n].transform.pos.x,Ball[n].transform.pos.y }, { 0.0f,-0.1f }, pColors[COLOR_FIRE_RED], 15);

                    //PlaySound_SE(SE_FIRE);
                }
                if (fireEffectFrame[n] >= 100 * (1.1f - t)) {
                    SetExplosion({ Ball[n].transform.pos.x,Ball[n].transform.pos.y }, { 0.0f,-0.1f }, pColors[COLOR_FIRE_ORANGE], 15);
                    fireEffectFrame[n] = 0;

                    //PlaySound_SE(SE_FIRE);
                }
            }

            /* 軌跡をセット */
            if (Ball[n].pParentTransform == NULL && !(abs(Ball[n].vel.x) < 0.01f && abs(Ball[n].vel.y) < 0.01f)) { // 持たれていないとき
                COLOR_RGB traceColor = Ball[n].ballColor;
                traceColor.r /= 3;
                traceColor.g /= 3;
                traceColor.b /= 3;
                SetExplosion(Ball[n].transform.oldPos, { 0.0f,0.0f }, traceColor);
            }
        }
    }
}

//===================================================
// ボール終了処理
//===================================================
void FinalizeBall(void) {

}
#pragma endregion

//===================================================
// ボールの設定関数（セッター）
// 引数：出現位置,横幅,速度
//===================================================
void SetBall(VECTOR2 _pos, VECTOR2 _vel,char _looks[8]) {
    for (int i = 0; i < BALL_MAX; i++) {
        if (!Ball[i].isUse) {     // 未使用のブロックなら
            /* 発射するブロックのパラメータを設定 */
            Ball[i].transform.pos = _pos;
            Ball[i].transform.oldPos = Ball[i].transform.pos;
            Ball[i].transform.size = { (float)strlen(_looks) + 2.0f,1.0f };
            Ball[i].collider.anchor = { -1.0f,0.0f };
            Ball[i].collider.size = Ball[i].transform.size;
            Ball[i].triggerCollider.anchor = { -2.0f,1.0f };
            Ball[i].triggerCollider.size = { Ball[i].collider.size.x + 4.0f,3.0f };

            Ball[i].vel = _vel;

            strcpy(Ball[i].ballLooks, _looks);

            if (strcmp(Ball[i].ballLooks, HotBall) == 0) {
                Ball[i].isSp = true;
            }
            else {
                Ball[i].isSp = false;
            }

            Ball[i].isUse = true; // 使用中に変更

            Ball[i].hotLv = 0;

            break; // 発射するブロックは1回の呼び出しにつき1つなので、ここでループ終わり
        }
    }
}

//===================================================
// ボールの実体のアドレス取得関数（ゲッター）
//===================================================
BALL* GetBall(void) {
    return Ball;
}

//===================================================
// ボールに力を加える
//===================================================
void AddForceBall(int _n, int _directX,int _directY) {
    VECTOR2 force = { 3.0f,0.0f };

    float t = (float)Ball[_n].hotLv / (float)HOT_LEVEL_MAX;
    if (Ball[_n].hotLv == 0)t = 0.0f;

    force.x += 2.0f * t;
    force.y += 0.4 * t;

    if (_directY != 0) {
        force.x *= 0.6f;
        force.y += 0.5f;
        force.y *= _directY;
    }

    /* 反転 */
    force.x *= _directX;

    Ball[_n].vel = force;
    Ball[_n].pOnBlock = NULL;
}

//===================================================
// ボールの親を設定
//===================================================
void SetParentBall(int _n, TRANSFORM* _parent, bool* _reverse, ANIMATION** _ppPlayerAnim) {
    Ball[_n].pParentTransform = _parent;
    Ball[_n].pParentReverse = _reverse;
    Ball[_n].ppPlayerAnim = _ppPlayerAnim;
}

//===================================================
// ボールの力を反転
//===================================================
void ReboundBall(int _n, bool _rebX, bool _rebY) {
    if (_rebX)Ball[_n].vel.x *= -1;
    if (_rebY)Ball[_n].vel.y *= -1;
}

//===================================================
// ボールの攻撃状態を設定
//===================================================
void SetAttackState(int _n, int _attackState) {
    Ball[_n].attackState = _attackState;
}

//===================================================
// ボールを合成
//===================================================
void FusionBall_HOT(char _aResult[8], char _bResult[8], char _aBallLooks[8], char _bBallLooks[8]) {
    int h = 0, o = 0, t = 0;

    /* まず、HOTが完成するか */
    for (int i = 0; i < strlen(_aBallLooks); i++) {
        switch (_aBallLooks[i]) {
        case 'H':
            h++;
            break;
        case 'O':
            o++;
            break;
        case 'T':
            t++;
            break;
        }
    }

    for (int i = 0; i < strlen(_bBallLooks); i++) {
        switch (_bBallLooks[i]) {
        case 'H':
            h++;
            break;
        case 'O':
            o++;
            break;
        case 'T':
            t++;
            break;
        }
    }

    char result[2][8];
    for (int i = 0; i < 2; i++) {
        strcpy(result[i], "");
        if (i < h) {
            strcat(result[i], "H");
        }
        if (i < o) {
            strcat(result[i], "O");
        }
        if (i < t) {
            strcat(result[i], "T");
        }
    }

    strcpy(_aResult, result[0]);
    strcpy(_bResult, result[1]);
    return;
}

void ChangeLooksBall(char _looks[8],int _n) {
    /* 発射するブロックのパラメータを設定 */
    Ball[_n].transform.size = { (float)strlen(_looks),1.0f };
    Ball[_n].collider.anchor = { 0.0f,0.0f };
    Ball[_n].collider.size = Ball[_n].transform.size;
    Ball[_n].triggerCollider.anchor = { -2.0f,1.0f };
    Ball[_n].triggerCollider.size = { Ball[_n].collider.size.x + 4.0f,3.0f };

    strcpy(Ball[_n].ballLooks, _looks);

    if (strcmp(Ball[_n].ballLooks, HotBall) == 0) {
        Ball[_n].isSp = true;
    }
    else {
        Ball[_n].isSp = false;
    }
}

void AddBallHotLevel(int _n,int _add) {
    Ball[_n].hotLv += _add;

    if (Ball[_n].hotLv > HOT_LEVEL_MAX) {
        Ball[_n].hotLv = HOT_LEVEL_MAX;
    }
}