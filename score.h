//===================================================
// score.h [スコア]
// 
// 作成者：北村美羽　　作成日：2025/02/21
//===================================================
#ifndef _SCORE_H_    // インクルードガード
#define _SCORE_H_

#include"player.h"

//===================================================
// マクロ定義
//===================================================
#define SCORE_POINT_BALL (1)
#define SCORE_POINT_FALL (5)
#define SCORE_POINT_SP (10)

//===================================================
// 列挙体
//===================================================
enum SCORE_TYPE {
    SCORE_TYPE_BALL=0,
    SCORE_TYPE_FALL,
    SCORE_TYPE_SP,
    SCORE_TYPE_TOTAL,

    SCORE_TYPE_MAX,
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeScore();

void SetScore(SCORE_TYPE _scoreType, int _playerNum, int _set = 0);
int GetScore(SCORE_TYPE _scoreType, int _playerNum);
#endif