//===================================================
// ball.h [ボール]
// 
// 作成者：北村美羽　　作成日：2025/02/05
//===================================================
#ifndef _BALL_H_    // インクルードガード
#define _BALL_H_

#include"main.h"
#include"screen.h"
#include"collision.h"
#include"block.h"

#include"animation.h"

//===================================================
// マクロ定義
//===================================================
#define BALL_MAX (10)
#define HOT_LEVEL_MAX (7)

#define SP_RATE_MAX (5)

//===================================================
// 構造体宣言
//===================================================
struct BALL {               // ボール構造体
    bool isUse;

    /* 物体情報 */
    TRANSFORM transform;
    VECTOR2 vel;
    COLLIDER collider;
    COLLIDER triggerCollider;

    BLOCK* pOnBlock;        // 乗っているブロック情報

    /* 見た目情報 */
    char ballLooks[8];
    COLOR_RGB ballColor;

    /* プレイヤー情報 */
    TRANSFORM* pParentTransform;
    bool* pParentReverse;
    ANIMATION** ppPlayerAnim;

    int attackState;  // 攻撃状態（-1なら通常、0,1ならプレイヤーの攻撃状態）
    bool isSp;
    int hotLv;
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeBall(void);  // ボール初期化
void UpdateBall(void);      // ボール更新処理
void WriteBall(void);        // ボール描画処理
void FinalizeBall(void);    // ボール終了処理

void SetBall(VECTOR2 _pos, VECTOR2 _vel, char _looks[8]);
BALL* GetBall(void);      // ボール取得関数
void AddForceBall(int _n, int _directX, int _directY);
void SetParentBall(int _n, TRANSFORM* _parent, bool* _reverse = NULL, ANIMATION** _ppPlayerAnim = NULL);
void ReboundBall(int _n, bool _rebX, bool _rebY);
void SetAttackState(int _n, int _attackState);

void FusionBall_HOT(char _aResult[8], char _bResult[8], char _aBallLooks[8], char _bBallLooks[8]);
void AddBallHotLevel(int _n, int _add);
#endif