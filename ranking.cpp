//===================================================
// ranking.cpp [ランキング制御]
// 
// 作成者：北村美羽　　作成日：2025/03/03
//===================================================
#include"main.h"
#include"utils.h"

#include"ranking.h"

#define CONIOEX
#include"conioex.h"

#include<fstream>

#define RANKING_FILE_PATH ("DATA\\ranking.syobon")

//===================================================
// グローバル宣言
//===================================================
RANKING_DATA RankingData[RANKING_TOP_MAX];

float RankingNameDispPosX;
float RankingDispPosX[RANKING_TOP_MAX];

int RankingDispPosY;

//===================================================
// ランキング初期化処理
//===================================================
void InitializeRankingData(void) {
    std::ifstream rankingFile;

    for (int i = 0; i < RANKING_TOP_MAX; i++) {
        RankingData[i].score = 0; // 初期化
        RankingData[i].playerColor = { 100,100,100 };
    }

    rankingFile.open(RANKING_FILE_PATH, std::ios::binary);
    
    if (rankingFile) {
        rankingFile.read((char*)&RankingData, sizeof(RankingData));

        rankingFile.close();
    }
    else {
        std::ofstream file;
        file.open(RANKING_FILE_PATH, std::ios::binary);

        file.write((char*)&RankingData, sizeof(RankingData));
        file.close();
    }
}

void InitializeDispRanking(float _initPosX,int _posY) {
    RankingDispPosY = _posY;
    RankingNameDispPosX = _initPosX;;

    for (int i = 0; i < RANKING_TOP_MAX; i++) {
        if (i == 0) {
            RankingDispPosX[i] = RankingNameDispPosX + 35.0f;
        }
        else {
            RankingDispPosX[i] = RankingDispPosX[i - 1] + 30.0f;
        }
    }
}
//===================================================
// ランキングデータの表示位置を更新
//===================================================
void UpdateDispRanking(void) {
    RankingNameDispPosX -= 0.15f;

    if (RankingNameDispPosX < -40.0f) {
        int lastRank = 0;
        for (int i = 0; i < RANKING_TOP_MAX; i++) {
            if (RankingData[i].score > 0) {
                lastRank = i;
            }
            else {
                break;
            }
        }

        if (lastRank < 2) {
            lastRank = 2;
        }
        RankingNameDispPosX = RankingDispPosX[lastRank] + 35.0f;
    }

    for (int i = 0; i < RANKING_TOP_MAX; i++) {
        RankingDispPosX[i] -= 0.15f;

        if (RankingDispPosX[i] < -30.0f) {
            if (i == 0) {
                RankingDispPosX[i] = RankingNameDispPosX + 35.0f;
            }
            else {
                RankingDispPosX[i] = RankingDispPosX[i - 1] + 30.0f;
            }
        }
    }
}


//===================================================
// ランキングデータを表示
//===================================================
void WriteDispRanking(void) {
    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_YELLOW]);
    SetScreen(RankingNameDispPosX, RankingDispPosY, "【かかしモードのランキング】");

    for (int i = 0; i < RANKING_TOP_MAX; i++) {
        if (RankingData[i].score > 0) {
            char numStr[32];
            char dispRate[64];
            char dispScore[64];

            strcpy(numStr, IntToString(i + 1));
            strcpy(dispRate, IntStringToFullWidth(numStr));
            strcat(dispRate, "位： ");

            strcpy(numStr, IntToString(RankingData[i].score, 2));
            strcat(dispRate, IntStringToFullWidth(numStr));
            strcat(dispRate, "点");

            if (i == 0) {
                SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_YELLOW]);
            }
            else {
                SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
            }
            SetScreen(RankingDispPosX[i], RankingDispPosY, dispRate);

            SetColor(COLOR_TYPE_TEXT, RankingData[i].playerColor);

            SetScreen(RankingDispPosX[i] + 16, RankingDispPosY, "(・ω・`;)");
        }
    }

    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
}

//===================================================
// ランキングデータをセット
//===================================================
int SetRankingData(int _score, COLOR_RGB _playerColor) {
    RANKING_STATE state = RANKING_STATE_NONE;
    int rankin = 0;

    RANKING_DATA newData = { _score,_playerColor };
    RANKING_DATA rankingDataTmp[RANKING_TOP_MAX + 1];

    /* ランキングデータの最大数＋１の配列 */
    for (int i = 0; i < RANKING_TOP_MAX; i++) {
        rankingDataTmp[i] = RankingData[i];
    }
    rankingDataTmp[RANKING_TOP_MAX] = newData;

    /* 降順に整列 */
    for (int i = 0; i < RANKING_TOP_MAX + 1; i++) {
        for (int j = i + 1; j < RANKING_TOP_MAX + 1; j++) {
            if (rankingDataTmp[i].score < rankingDataTmp[j].score) { // 入れ替える
                RANKING_DATA tmp = rankingDataTmp[i];
                rankingDataTmp[i] = rankingDataTmp[j];
                rankingDataTmp[j] = tmp;
            }
        }
    }

    /* セットしなおす */
    for (int i = 0; i < RANKING_TOP_MAX; i++) {
        RankingData[i] = rankingDataTmp[i];
        if (RankingData[i].score == newData.score&&CompareColorRGB(RankingData[i].playerColor,newData.playerColor)) {
            state = RANKING_STATE_RANKIN; // ランクイン！
            rankin = i + 1;
        }
    }

    /* 状態設定 */
    if (RankingData[0].score == newData.score) {
        if (RankingData[0].score != RankingData[1].score) {
            state = RANKING_STATE_HIGH_SCORE; // ハイスコア！
        }
        else {
            state = RANKING_STATE_DOURITU_TOP; // 同率一位
        }
    }

    /* データに書き込み */
    std::ofstream file;
    file.open(RANKING_FILE_PATH, std::ios::binary);

    file.write((char*)&RankingData, sizeof(RankingData));
    file.close();

    if (state == RANKING_STATE_RANKIN)return rankin;
    return state;
}