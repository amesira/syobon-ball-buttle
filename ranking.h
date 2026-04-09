//===================================================
// ranking.h [ランキング]
// 
// 作成者：北村美羽　　作成日：2025/03/03
//===================================================
#ifndef _RANKING_H_    // インクルードガード
#define _RANKING_H_

#include"screen.h"

//===================================================
// マクロ定義
//===================================================
#define RANKING_TOP_MAX (10) // 保存しておく上位者の数

enum RANKING_STATE {
    RANKING_STATE_NONE = -3,
    RANKING_STATE_HIGH_SCORE = -2,
    RANKING_STATE_DOURITU_TOP = -1,
    RANKING_STATE_RANKIN = 0,
};

struct RANKING_DATA {
    int score;
    COLOR_RGB playerColor;
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeRankingData(void);
int SetRankingData(int _score, COLOR_RGB _playerColor);

void InitializeDispRanking(float _initPosX, int _posY);
void UpdateDispRanking(void);
void WriteDispRanking(void);

#endif