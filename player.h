//===================================================
// player.h [プレイヤー]
// 
// 作成者：北村美羽　　作成日：2024/12/11
//===================================================
#ifndef _PLAYER_H_    // インクルードガード
#define _PLAYER_H_

#include"main.h"
#include"animation.h"
#include"ball.h"
#include"block.h"

#include"collision.h"

//===================================================
// マクロ定義
//===================================================
#define PLAYER_MAX (2)

#define PLAYER_GRAVITY_FORCE  (0.02f)   // 重力
#define PLAYER_FRICTION_FORCE (0.4f)    // 摩擦力

//===================================================
// 構造体宣言
//===================================================
struct PLAYER_INPUT {
    bool inputPlayerLeft;
    bool inputPlayerRight;
    bool inputPlayerUp;
    bool inputPlayerDown;

    bool inputPlayerAction;
    bool inputPlayerJump;
};

struct PLAYER {         // プレイヤー構造体
    TRANSFORM transform;
    VECTOR2 vel;

    COLLIDER collider;  // 当たり判定コライダー
    VECTOR2 normalSize, squatSize;
    COLLIDER triggerCollider;   // トリガー用コライダー

    bool isMoving;
    bool isReverse;     // 左向きならtrue
    bool isJump;        // ジャンプフラグ
    BLOCK* pOnBlock;    // 乗っているブロック情報

    ANIMATION* pSetAnim;    // 設定されているアニメーション
    ANIMATION* pOldAnim;    // 1個前に設定されていたアニメーション
    int spriteNum;          // 現在のスプライト番号
    int oldSpriteNum;       // 1個前のスプライト番号
    int cntAnimFrame;

    int catchBallNum;
    BALL* pCathBall;

    int cntDamageFrame;
    int cntBlinkingFrame;

    int point;
    int spPoint;
    COLLIDER spAreaCollider;

    bool isCollision; // 衝突するかどうか
    bool isRespawn;// 復活中

    PLAYER_INPUT input;
    float throwDirection;

    bool isUse;

    bool isChargeSp;
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializePlayer(void);  // プレイヤー初期化
void UpdatePlayer(void);      // プレイヤー更新処理
void WritePlayer(void);        // プレイヤー描画処理
void FinalizePlayer(void);    // プレイヤー終了処理

void SetPlayerColor(int _playerNum, COLOR_RGB _color);
COLOR_RGB GetPlayerColor(int _playerNum);

PLAYER* GetPlayer(void);      // プレイヤー取得関数

void SetPlayerPlaying(bool _set);
bool GetPlayerPlaying(void);
//void ChangePlayerToCpu(int _playerNum, bool _cpu = true);
bool* GetOperationState(int _playerNum);

PLAYER_INPUT GetPlayerInput(int _playerNum);

void SetPlayerCnt(int _cnt);
#endif