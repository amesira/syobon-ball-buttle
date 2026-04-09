//===================================================
// kakasi.h [かかし]
// 
// 作成者：北村美羽　　作成日：2025/02/27
//===================================================
#ifndef _KAKASI_H_    // インクルードガード
#define _KAKASI_H_

#include"main.h"

#include"animation.h"
#include"collision.h"

#include"block.h"

//===================================================
// マクロ定義
//===================================================
#define KAKASI_MAX (40)

//===================================================
// 構造体宣言
//===================================================
struct KAKASI { // かかし構造体
    bool isUse; // 使用しているか

    /* 物体情報 */
    TRANSFORM transform;
    VECTOR2 vel;
    COLLIDER collider;  // 当たり判定コライダー
    bool isCollision;

    BLOCK* pOnBlock;
    bool isReverse;

    /* アニメーション関連 */
    ANIMATION* pSetAnim;    // 設定されているアニメーション
    ANIMATION* pOldAnim;    // 1個前に設定されていたアニメーション
    int spriteNum;          // 現在のスプライト番号
    int oldSpriteNum;       // 1個前のスプライト番号
    int cntAnimFrame;
    int spriteFixedFrame;   // スプライトを固定しておくフレーム数
    int cntBlinkingFrame;

    /* ダメージ関連 */
    int hp;
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeKakasi(void);  // かかし初期化
void UpdateKakasi(void);      // かかし更新処理
void WriteKakasi(void);        // かかし描画処理
void FinalizeKakasi(void);    // かかし終了処理

int SetKakasi(int _hp, VECTOR2 _pos);
KAKASI* GetKakasiAddress(void);
int GetKakasiScore(void);

#endif