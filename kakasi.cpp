//===================================================
// kakasi.cpp [かかし制御]
// 
// 作成者：北村美羽　　作成日：2025/02/27
//===================================================
#include"main.h"
#include"kakasi.h"

#include"animation.h"
#include"player.h"
#include"direction.h"

#include"sound.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// グローバル宣言（定義）
//===================================================
char kakasiIdleStr[4][6][32] = { { " ∧, , ∧",
                                   "(;`かかし)",
                                   "/       ｏ",
                                   "しー - Ｊ" },
                                 { "  ∧, , ∧",
                                   " (;`かかし)",
                                   " /      ｏ",
                                   "しー - Ｊ" },
                       
                                 { "  ∧ , ,∧",
                                   " (かかし`;)",
                                   "ｏ       L",
                                   " しー - Ｊ" },
                                {  " ∧ , ,∧",
                                   "(かかし`;)",
                                   "ｏ      L",
                                   " しー - Ｊ" }, };

char kakasiDamagedStr[4][6][32] = { { " ∧, , ∧",
                                      "(;`かかし)",
                                      "/       ｏ",
                                      "つー - つ" },
                    
                                    { " ∧ , ,∧",
                                      " (かかし`;)",
                                      "ｏ      L",
                                      " Cー - C" }, };

//===================================================
// マクロ定義
//===================================================
#define KAKASI_SPEED (0.25f)

//===================================================
// グローバル宣言（関数内で定義）
//===================================================
ANIMATION kakasiIdleAnim;
ANIMATION kakasiDamagedAnim;

//===================================================
// グローバル宣言（変数）
//===================================================
KAKASI Kakasi[KAKASI_MAX];

int KakasiScore;

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeKakasi_Anim(void);

void UpdateKakasi_Move(int n);
void UpdateKakasi_CollisionBlock(int n);
void UpdateKakasi_CollisionWall(int n);
void UpdateKakasi_Damaged(int n);
void UpdateKakasi_Animation(int n);

//===================================================
// かかし初期化
//===================================================
void InitializeKakasi(void) {
    /* アニメの初期設定 */
    InitializeKakasi_Anim();

    KakasiScore = 0;

    /* かかし構造体の初期化 */
    for (int i = 0; i < KAKASI_MAX; i++) {
        Kakasi[i].isUse = false;

        Kakasi[i].transform.pos = { 0.0f,0.0f };
        Kakasi[i].transform.oldPos = Kakasi[i].transform.pos;
        Kakasi[i].vel = { 0.0f,0.0f };
        Kakasi[i].collider.anchor = { 1.0f,0.0f };
        Kakasi[i].collider.size = { 8.0f,4.0f };
        Kakasi[i].isCollision = true;

        Kakasi[i].isReverse = false;
        Kakasi[i].pOnBlock = NULL;

        Kakasi[i].pSetAnim = &kakasiIdleAnim;
        Kakasi[i].pOldAnim = Kakasi[i].pSetAnim;
        Kakasi[i].spriteNum = 0;
        Kakasi[i].oldSpriteNum = Kakasi[i].oldSpriteNum;
        Kakasi[i].spriteFixedFrame = 0;
        Kakasi[i].cntBlinkingFrame = 0;

        Kakasi[i].hp = 0;
    }
}

#pragma region かかし初期化のサブ関数
// かかしのアニメの初期化
void InitializeKakasi_Anim(void) {
    /* Idleアニメーション設定 */
    strcpy(kakasiIdleAnim.name, "KakasiIdleAnim");
    kakasiIdleAnim.isLoop = true;
    kakasiIdleAnim.beReverse = true;
    kakasiIdleAnim.maxSprite = 2;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(kakasiIdleAnim.sprites[i].data[j], kakasiIdleStr[i][j]);
        }
    }

    /* 被ダメージアニメーション設定 */
    strcpy(kakasiDamagedAnim.name, "KakasiDamagedAnim");
    kakasiDamagedAnim.isLoop = false;
    kakasiDamagedAnim.beReverse = true;
    kakasiDamagedAnim.maxSprite = 1;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(kakasiDamagedAnim.sprites[i].data[j], kakasiDamagedStr[i][j]);
        }
    }
}


#pragma endregion

//===================================================
// かかし更新処理
//===================================================
void UpdateKakasi(void) {
    for (int i = 0; i < KAKASI_MAX; i++) {
        if (Kakasi[i].isUse) {
            /* 1フレーム前の座標を格納 */
            Kakasi[i].transform.oldPos = Kakasi[i].transform.pos;

            /* フレームカウント処理 */
            Kakasi[i].cntBlinkingFrame--;

            /* 横移動 */
            Kakasi[i].transform.pos.x += Kakasi[i].vel.x;
            if (Kakasi[i].pSetAnim != &kakasiDamagedAnim) {
                Kakasi[i].vel.x *= PLAYER_FRICTION_FORCE;
            }
            if (Kakasi[i].vel.x<0.01f && Kakasi[i].vel.x>-0.01f) {
                Kakasi[i].vel.x = 0.0f;
            }

            /* 縦移動 */
            Kakasi[i].transform.pos.y += Kakasi[i].vel.y;
            Kakasi[i].vel.y += PLAYER_GRAVITY_FORCE;

            /* かかしの動き */
            UpdateKakasi_Move(i);

            /* 当たり判定 */
            UpdateKakasi_CollisionBlock(i);
            UpdateKakasi_CollisionWall(i);

            /* 被ダメージ処理 */
            UpdateKakasi_Damaged(i);

            /* アニメーション更新処理 */
            UpdateKakasi_Animation(i);

            /* HPが少なくなったら点滅 */
            if (Kakasi[i].hp <= 1 && Kakasi[i].cntBlinkingFrame <= 0) {
                Kakasi[i].cntBlinkingFrame = 80;
            }
        }
    }
}

#pragma region かかし更新のサブ関数
// かかしが左右に歩く
void UpdateKakasi_Move(int n) {
    float speed = KAKASI_SPEED;

    if (Kakasi[n].isReverse)speed *= -1.0f;

    COLLIDER stepCol;
    stepCol.anchor = { 0.0f,1.0f };
    stepCol.size = { 1.0f,1.0f };
    if (!Kakasi[n].isReverse) {
        stepCol.anchor.x = Kakasi[n].collider.anchor.x + Kakasi[n].collider.size.x + 1.0f;
    }
    else {
        stepCol.anchor.x = Kakasi[n].collider.anchor.x - 1.0f;
    }

    if (Kakasi[n].pOnBlock != NULL) {
        if (GetCollisionDirection(Kakasi[n].transform, Kakasi[n].pOnBlock->transform, stepCol, Kakasi[n].pOnBlock->collider)
            == DIRECT_NONE) {
            Kakasi[n].vel.x = speed;
        }
        else {
            Kakasi[n].isReverse = !Kakasi[n].isReverse;
        }
    }
}

// ブロックとの当たり判定
void UpdateKakasi_CollisionBlock(int n) {
    BLOCK* pBlock = GetBlock(); // ブロック実体の先頭アドレス
    Kakasi[n].pOnBlock = NULL;

    if (Kakasi[n].isCollision) {
        for (int i = 0; i < MAX_BLOCK; i++) {
            if ((pBlock + i)->isUse) {
                /* 上に乗る */
                COLLIDER onCollider = (pBlock + i)->collider;
                onCollider.size.y += 1.0f;
                if (CheckBoxCollider3(Kakasi[n].transform, (pBlock + i)->transform, Kakasi[n].collider, onCollider, DIRECT_DOWN)&& Kakasi[n].vel.y > 0.0f) {
                    /* 重力が下方向なら重力リセット */
                    Kakasi[n].vel.y = 0.0f;

                    /* 位置をブロックの上に固定 */
                    Kakasi[n].transform.pos.y = (pBlock + i)->transform.pos.y - (pBlock + i)->transform.size.y;

                    Kakasi[n].pOnBlock = (pBlock + i);
                    break;
                }
            }
        }
    }
}

// 壁との当たり判定
void UpdateKakasi_CollisionWall(int n) {
    if (Kakasi[n].transform.pos.y > WALL_EDGE_DOWN) {     // 下の壁
        if (Kakasi[n].isCollision) {
            /* ダメージフレーム処理 */
            Kakasi[n].spriteFixedFrame = 40;
            Kakasi[n].pSetAnim = &kakasiDamagedAnim;

            Kakasi[n].vel.x = 0.0f;
            Kakasi[n].vel.y = -0.4f;

            /* 撃墜エフェクト */
            SetDirection({ Kakasi[n].transform.pos.x,0.0f }, DIRECTION_TYPE_SHOOTDOWN);

            Kakasi[n].isCollision = false;

            /* 効果音を鳴らす */
            PlaySound_SE(SE_DOWN);
        }
        else {
            // かかしはここでおしまい
            if (Kakasi[n].spriteFixedFrame <= 0) {
                // ポイントを加える
                GetPlayer()[0].spPoint += 1;
                GetPlayer()[1].spPoint += 1;
                KakasiScore += 1;

                // かかしの終了処理とセット処理
                Kakasi[n].isUse = false;
                SetKakasi(5, { 36.0f,0.0f });
            }
        }
    }

    /* 左右の壁との衝突判定 */
    for (int i = 0; i < MAX_BLOCK; i++) {
        if (GetBlock()[i].isUse && GetBlock()[i].type == BLOCK_TYPE_WALL) {
            if (GetCollisionDirection(Kakasi[n].transform, GetBlock()[i].transform, Kakasi[n].collider, GetBlock()[i].collider) == 0) {
                if (Kakasi[n].transform.pos.x + Kakasi[n].collider.anchor.x + Kakasi[n].collider.size.x > WALL_EDGE_RIGHT) { // 右の壁
                    Kakasi[n].transform.pos.x = WALL_EDGE_RIGHT - Kakasi[n].collider.size.x - Kakasi[n].collider.anchor.x;

                    Kakasi[n].isReverse = true;
                }
                else if (Kakasi[n].transform.pos.x < WALL_EDGE_LEFT) { // 左の壁
                    Kakasi[n].transform.pos.x = WALL_EDGE_LEFT;

                    Kakasi[n].isReverse = false;
                }
            }
        }
    }
}

// 被ダメージ処理
void UpdateKakasi_Damaged(int n) {
    if (Kakasi[n].pSetAnim != &kakasiDamagedAnim) {
        for (int i = 0; i < BALL_MAX; i++) {
            BALL* pBall = GetBall();

            if ((pBall + i)->isUse && (pBall + i)->attackState != -1 && (pBall + i)->pParentTransform == NULL) {
                if (GetCollisionDirection(Kakasi[n].transform, (pBall + i)->transform, Kakasi[n].collider, (pBall + i)->collider) > -1) {
                    /* ダメージフレーム処理 */
                    Kakasi[n].spriteFixedFrame = 40;
                    Kakasi[n].cntBlinkingFrame = 40;
                    Kakasi[n].pSetAnim = &kakasiDamagedAnim;


                    /* ポイントを加算 */
                    GetPlayer()[(pBall + i)->attackState].spPoint++;

                    /* プレイヤーが飛ばされる */
                    VECTOR2 blownDirect = { 0.3f ,-0.4f };
                    if ((pBall + i)->vel.x < 0)blownDirect.x *= -1.0f;
                    Kakasi[n].vel = blownDirect;

                    /* 効果音を鳴らす */
                    PlaySound_SE(SE_DAMAGE);

                    /* HP処理 */
                    Kakasi[n].hp -= 1;
                    if (Kakasi[n].hp <= 0) {
                        Kakasi[n].isCollision = false;
                    }
                }
            }
        }
    }
}

// アニメーション更新処理
void UpdateKakasi_Animation(int n) {
    /* 1個前のスプライト情報を保存 */
    Kakasi[n].pOldAnim = Kakasi[n].pSetAnim;
    Kakasi[n].oldSpriteNum = Kakasi[n].spriteNum;

    /* アニメーションの変更 */
    Kakasi[n].spriteFixedFrame--;
    if (Kakasi[n].spriteFixedFrame <= 0) { // アニメーションが変更可能
        // idleのみ
        Kakasi[n].pSetAnim = &kakasiIdleAnim;
    }

    /* スプライト反転処理 */
    if (Kakasi[n].pSetAnim->beReverse) {
        if (Kakasi[n].isReverse && Kakasi[n].spriteNum < Kakasi[n].pSetAnim->maxSprite) {
            // 現在左向きだが、スプライト番号が右向き
            Kakasi[n].spriteNum += Kakasi[n].pSetAnim->maxSprite;
        }
        else if (!Kakasi[n].isReverse && Kakasi[n].spriteNum > Kakasi[n].pSetAnim->maxSprite - 1) {
            // 現在右向きだが、スプライト番号が左向き
            Kakasi[n].spriteNum -= Kakasi[n].pSetAnim->maxSprite;
        }
    }

    /* スプライトを更新 */
    Kakasi[n].cntAnimFrame++;
    if (Kakasi[n].cntAnimFrame > 7) {
        Kakasi[n].cntAnimFrame = 0;
        Kakasi[n].spriteNum++;

        /* 左右の向きでリセット値と最大値を設定 */
        int resetNum = 0;
        int maxNum = Kakasi[n].pSetAnim->maxSprite;
        if (Kakasi[n].isReverse && Kakasi[n].pSetAnim->beReverse) {
            maxNum += Kakasi[n].pSetAnim->maxSprite;
            resetNum += Kakasi[n].pSetAnim->maxSprite;
        }

        /* 最大値以上なら値をリセット */
        if (Kakasi[n].spriteNum > maxNum - 1) {
            if (Kakasi[n].pSetAnim->isLoop) {
                Kakasi[n].spriteNum = resetNum;
            }
            else {
                Kakasi[n].spriteNum = maxNum - 1;
            }
        }
    }
}

#pragma endregion

//===================================================
// かかし書き込み
//===================================================
void WriteKakasi(void) {
    COLOR_RGB* pColors = GetColors();

    for (int i = 0; i < KAKASI_MAX; i++) {
        if (Kakasi[i].isUse) {
            /* かかしの色変え */
            SetColor(COLOR_TYPE_TEXT, pColors[COLOR_YELLOW]);

            /* プレイヤー実体の描画 */
            if ((Kakasi[i].cntBlinkingFrame <= 0) || (Kakasi[i].cntBlinkingFrame % (5 * 2) < 5 && Kakasi[i].cntBlinkingFrame > 0)) {
                WriteSprite(Kakasi[i].transform.pos, Kakasi[i].pSetAnim->sprites[Kakasi[i].spriteNum]);
            }

            /* 色を元に戻す */
            SetColor(COLOR_TYPE_TEXT, pColors[COLOR_WHITE]);
            SetColor(COLOR_TYPE_BG, pColors[COLOR_BG]);
        }
    }
}

void FinalizeKakasi(void) {

}

//===================================================
// かかしセッター
//===================================================
int SetKakasi(int _hp, VECTOR2 _pos) {
    for (int i = 0; i < KAKASI_MAX; i++) {
        if (!Kakasi[i].isUse) {
            Kakasi[i].isUse = true;

            Kakasi[i].transform.pos = _pos;
            Kakasi[i].transform.oldPos = Kakasi[i].transform.pos;

            Kakasi[i].isCollision = true;
            Kakasi[i].pOnBlock = NULL;

            Kakasi[i].pSetAnim = &kakasiIdleAnim;
            Kakasi[i].pOldAnim = Kakasi[i].pSetAnim;
            Kakasi[i].spriteNum = 0;
            Kakasi[i].oldSpriteNum = Kakasi[i].oldSpriteNum;

            Kakasi[i].hp = _hp;

            return i;
        }
    }

    return -1;
}

//===================================================
// かかしゲッター
//===================================================
KAKASI* GetKakasiAddress(void) {
    return Kakasi;
}

int GetKakasiScore(void) {
    return KakasiScore;
}