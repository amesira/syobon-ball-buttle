//===================================================
// explosion.h [爆発エフェクト]
// 
// 作成者：北村美羽　　作成日：2025/01/22
//===================================================
#ifndef _EXPLOSION_H_    // インクルードガード
#define _EXPLOSION_H_

#include"main.h"
#include"screen.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define MAX_EXPLOSION      (200) // 爆発エフェクトの最大数
#define MAX_ANIME_SPRITES  (5)
#define SPAWN_ANIME_SWITCH (5)

//===================================================
// 構造体宣言
//===================================================
struct EXPLOSION {      // 爆発エフェクト構造体
    VECTOR2 pos;        // 現在の座標
    VECTOR2 oldPos;     // 過去の座標
    VECTOR2 vel;        // 速度

    //COLORS color;
    COLOR_RGB color;

    int cntFrame;       // フレームカウント
    int spawnCnt;

    bool isUse;         // 使用フラグ

    bool isFixedLooks;
    char looks[16];
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeExplosion(void);  // 爆発エフェクト初期化
void UpdateExplosion(void);      // 爆発エフェクト更新処理
void WriteExplosion(void);        // 爆発エフェクト描画処理
void FinalizeExplosion(void);    // 爆発エフェクト終了処理

void SetExplosion(VECTOR2 _pos, VECTOR2 _vel, COLOR_RGB _color=GetColors()[COLOR_WHITE], int _spawnCnt = 5, bool _isFixed = false, const char* _looks = "");   // 爆発エフェクトの設定関数
EXPLOSION* GetExplosion(void);                       // 爆発エフェクトの取得関数
void SetExplosionDiffusion(VECTOR2 _pos, float _power, COLOR_RGB _color = GetColors()[COLOR_WHITE]);

#endif