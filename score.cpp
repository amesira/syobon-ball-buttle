//===================================================
// score.cpp [スコア制御]
// 
// 作成者：北村美羽　　作成日：2025/02/21
//===================================================
#include"main.h"
#include"screen.h"

#include"player.h"

#include"score.h"

//===================================================
// グローバル宣言
//===================================================
int ScorePoint[SCORE_TYPE_MAX][PLAYER_MAX];

void InitializeScore() {
    for (int i = 0; i < PLAYER_MAX; i++) {
        for (int j = 0; j < SCORE_TYPE_MAX; j++) {
            ScorePoint[j][i] = 0;
        }
    }
}

void SetScore(SCORE_TYPE _scoreType,int _playerNum,int _set) {
    ScorePoint[_scoreType][_playerNum] = _set;
}

int GetScore(SCORE_TYPE _scoreType, int _playerNum) {
    return ScorePoint[_scoreType][_playerNum];
}
