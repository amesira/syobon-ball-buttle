//===================================================
// block.h [ブロック]
// 
// 作成者：北村美羽　　作成日：2025/01/15
//===================================================
#ifndef _BLOCK_H_    // インクルードガード
#define _BLOCK_H_

#include"main.h"
#include"collision.h"

//===================================================
// マクロ定義
//===================================================
#define MAX_BLOCK (20) // ブロックの最大数

//===================================================
// 列挙体宣言
//===================================================
enum BLOCK_TYPE {
    BLOCK_TYPE_WALL,        // 壁
    BLOCK_TYPE_FLOOR,       // 床
    BLOCK_TYPE_PLATFORM,    // すり抜ける床
    BLOCK_TYPE_RESPAWN,
};

//===================================================
// 構造体宣言
//===================================================
struct BLOCK {              // ブロック構造体
    TRANSFORM transform;    // トランスフォーム
    COLLIDER collider;
    VECTOR2 vel;            // 速度

    int revFrame;           // 反転フレーム
    int cntFrame;           // フレームカウント

    BLOCK_TYPE type;

    bool isUse;             // 使用フラグ
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeBlock(void);  // ブロック初期化
void UpdateBlock(void);      // ブロック更新処理
void WriteBlock(void);        // ブロック描画処理
void FinalizeBlock(void);    // ブロック終了処理

int SetBlock(VECTOR2 _pos, VECTOR2 _size, BLOCK_TYPE _type, int _rev = 0, VECTOR2 _vel = { 0.0f,0.0f }); // ブロックの設定関数
BLOCK* GetBlock(void);                       // ブロックの取得関数

#endif