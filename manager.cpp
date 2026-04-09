//===================================================
// manager.cpp [マネージャー制御]
// 
// 作成者：北村美羽　　作成日：2025/02/18
//===================================================
#include"main.h"
#include"screen.h"

#include"manager.h"

#include"scene.h"

#include"ball.h"

#include"block.h"
#include"ui.h"

#include"player.h"
#include"score.h"

#include"game.h"

#include"sound.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define LIMIT_CNT (60)  // ゲームの制限時間
#define START_CNT (3)   // ゲームが始まるまでの時間
#define END_CNT (10)    // 数字が出てくる残り時間

#define LIMIT_CNT_KAKASI (40) // かかしモードの制限時間

//===================================================
// グローバル変数
//===================================================
char NumberLogo[10][7][12] = {
    {
    "xxx",
    "x x",
    "x x",
    "x x",
    "xxx"},
     {
    " x",
    "xx",
    " x",
    " x",
    " x"},
     {
    "xxx",
    "  x",
    "xxx",
    "x",
    "xxx"},
     {
    "xxx",
    "  x",
    "xxx",
    "  x",
    "xxx"},
     {
    "x x",
    "x x",
    "xxx",
    "  x",
    "  x"},
     {
    "xxx",
    "x",
    "xxx",
    "  x",
    "xxx"},
     {
    "xxx",
    "x",
    "xxx",
    "x x",
    "xxx"},
     {
    "xxx",
    "  x",
    " x",
    " x",
    " x"},
     {
    "xxx",
    "x x",
    "xxx",
    "x x",
    "xxx"},
     {
    "xxx",
    "x x",
    "xxx",
    "  x",
    "xxx"},
};
char StartLogo[9][32] = {
"xxx xxx  x  xxx xxx  x",
"x    x   x  x x  x   x",
" x   x  x x xx   x   x",
"  x  x  xxx x x  x    ",
"xxx  x  x x x x  x   x",
};
char GameSetLogo1[9][32] = {
"xxx  x  x x xxx",
"x    x  x x x  ",
"x x x x xxx xxx",
"x x xxx xxx x  ",
"xxx x x x x xxx",
};
char GameSetLogo2[9][32] = {
"xxx xxx xxx",
"x   x    x",
" x  xxx  x",
"  x x    x",
"xxx xxx  x",
};

int BallCnt = 0;
int LimitCnt;
int StartCnt;

int CntFrame;

bool IsCntStart;
bool IsGameStart;
bool IsGameEnd;

int StartBlockNum[2];

//===================================================
// マネージャー初期化処理
//===================================================
void InitializeManager() {
    BallCnt = 0;

    CntFrame = 0;

    if (GetGameNumber() == PLAYER_MAX) {
        LimitCnt = LIMIT_CNT;// 残り秒数
    }
    else {
        LimitCnt = LIMIT_CNT_KAKASI;
    }
    StartCnt = START_CNT; // ゲームスタートのカウント

    IsGameStart = false;
    IsGameEnd = false;
    IsCntStart = false;

   /* 床Blockを仮生成 */
   SetBlock({ -10.0f, WALL_EDGE_DOWN - 3.0f }, { 50.0f,1.0f }, BLOCK_TYPE_FLOOR, 480, { 0.1f,0.0f });

   /* 壁Blockを仮生成 */
   SetBlock({ 0.0f,WALL_EDGE_DOWN + 3.0f }, { WALL_EDGE_LEFT,30.0f }, BLOCK_TYPE_WALL);  // 左の壁
   SetBlock({ WALL_EDGE_RIGHT ,WALL_EDGE_DOWN + 3.0f }, { SCREEN_SIZE_WIDTH-WALL_EDGE_RIGHT,30.0f }, BLOCK_TYPE_WALL);    // 右の壁

   /* Blockを仮生成 */
   SetBlock({ 20.0f,16.0f }, { 12.0f,1.0f }, BLOCK_TYPE_PLATFORM, 480, { 0.0f,0.0f });
   SetBlock({ 80.0f - 15.0f - 19.0f,16.0f }, { 12.0f,1.0f }, BLOCK_TYPE_PLATFORM, 480, { 0.0f,0.0f });

   /* スタート用仮生成ブロック */
   StartBlockNum[0] = SetBlock({ 15.0f, -1.0f }, { 10.0f,1.0f }, BLOCK_TYPE_FLOOR);
   StartBlockNum[1] = SetBlock({ 45.0f, -1.0f }, { 10.0f,1.0f }, BLOCK_TYPE_FLOOR);
}

//===================================================
// マネージャー更新処理
//===================================================
void UpdateManager() {
    /* ボール生成 */
    GenerateBall();

    CntFrame++;
    if (!IsGameEnd) {
        if (IsCntStart) {
            if (CntFrame >= 60) {
                CntFrame = 0;
                StartCnt--;
                if (IsGameStart) {
                    LimitCnt--;
                    if (LimitCnt <= 10) {
                        
                        if (LimitCnt == 0) {
                            PlaySound_SE(SE_END);
                        }
                        else {
                            PlaySound_SE(SE_BEEP_1);
                        }
                    }
                }
                else if (StartCnt <= 0) {
                    /* ゲームスタート */
                    IsGameStart = true;
                    SetPlayerPlaying(true);

                    PlaySound_SE(SE_START);
                }
                else {
                    PlaySound_SE(SE_BEEP_LIGHT);
                }

                if (LimitCnt <= 0) {
                    IsCntStart = false;
                    LimitCnt = 0;
                }

                /* プレイヤーＢを落とす */
                if (StartBlockNum[1] != -1) {
                    GetBlock()[StartBlockNum[1]].isUse = false;
                    StartBlockNum[1] = -1;
                }
            }
        }
        else {
            if (LimitCnt <= 0) {
                if (CntFrame >= 90) {
                    CntFrame = 0;
                    SetSceneMovement(SCENE_RESULT);
                    IsGameEnd = true;
                }
                SetPlayerPlaying(false);
                
            }
            else {
                if (CntFrame >= LOADING_SCENE_FRAME) {
                    IsCntStart = true;
                    CntFrame = 0;

                    /* プレイヤーＡを落とす */
                    if (StartBlockNum[0] != -1) {
                        GetBlock()[StartBlockNum[0]].isUse = false;
                        StartBlockNum[0] = -1;
                    }

                    PlaySound_SE(SE_BEEP_LIGHT);
                }
            }
        }
    }
}

//===================================================
// マネージャー書き込み処理
//===================================================
void WriteManager() {
        /* ゲーム開始カウント */
    if (IsCntStart) {
        if (StartCnt == 0) { // Startの文字を描画
            SetColor(COLOR_TYPE_BG, GetColors()[COLOR_LIGHT_GRAY]);
            for (int i = 0; i < 6; i++) {
                for (int j = 0; j < strlen(StartLogo[i]); j++) {
                    if (StartLogo[i][j] == 'x') {
                        SetScreen(20 + j * 2, 8 + i, "  ");
                    }
                }
            }
            SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
        }
        else if (StartCnt > 0) { // カウントダウン
            WriteManager_Number({ 39.0f, 11.0f }, StartCnt, GetColors()[COLOR_LIGHT_GRAY]);
        }
    }

    /* ゲーム終了カウント */
    if (LimitCnt <= 10 && LimitCnt > 0) {
        if (LimitCnt == 10) {
            WriteManager_Number({ 39.0f - 3.0f, 11.0f }, 1, GetColors()[COLOR_YELLOW]);
            WriteManager_Number({ 39.0f + 3.0f, 11.0f }, 0, GetColors()[COLOR_YELLOW]);
        }
        else {
            WriteManager_Number({ 39.0f, 11.0f }, LimitCnt, GetColors()[COLOR_YELLOW]);
        }
    }
    else if (LimitCnt <= 0) {
        SetColor(COLOR_TYPE_BG, GetColors()[COLOR_YELLOW]);
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < strlen(GameSetLogo1[i]); j++) {
                if (GameSetLogo1[i][j] == 'x') {
                    SetScreen(25 + j * 2, 5 + i, "  ");
                }
            }
            for (int j = 0; j < strlen(GameSetLogo2[i]); j++) {
                if (GameSetLogo2[i][j] == 'x') {
                    SetScreen(30 + j * 2, 11 + i, "  ");
                }
            }
        }
        SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
    }
}

//===================================================
// ボール生成関数
//===================================================
void GenerateBall() {
    /* ボールの数を数える */
    int mojiCnt[3] = { 0,0,0 };
    char newBallStr[3] = { 'H','O','T' };
    int totalMojiCnt = 0;

    BALL* pBall = GetBall();
    BallCnt = 0;
    for (int i = 0; i < BALL_MAX; i++) {
        if (pBall[i].isUse) {
            for (int j = 0; j < strlen(pBall[i].ballLooks); j++) {
                for (int r = 0; r < 3; r++) {
                    if (pBall[i].ballLooks[j] == newBallStr[r]) {
                        mojiCnt[r]++;
                    }
                }
            }
            BallCnt++;
        }
    }

    int minIndex = 10;
    for (int i = 0; i < 3; i++) {
        if (mojiCnt[i] <= minIndex) {
            minIndex = mojiCnt[i];
        }
        totalMojiCnt += mojiCnt[i];
    }

    if (totalMojiCnt < 4) {
        char setBallStr[3];
        int rCnt = 0;
        for (int i = 0; i < 3; i++) {
            if (mojiCnt[i] == minIndex) {
                setBallStr[rCnt] = newBallStr[i];
                rCnt++;
            }
        }

        /* ボール生成 */
        int xPos = rand() % 70 + 5;
        int ballIndex = rand() % rCnt;

        char str[4];
        str[0] = setBallStr[ballIndex];
        str[1] = '\0';
        SetBall({ (float)xPos,-1.0f }, { 0.0f,0.0f }, str);
    }
}

int GetLimitCnt() {
    return LimitCnt;
}
//===================================================
// 大きい数字を書き込み
//===================================================
void WriteManager_Number(VECTOR2 _center, int _num, COLOR_RGB _color) {
    /* 範囲外処理 */
    if (_num < 0 || _num >= 10) {
        return;
    }

    /* 色を設定 */
    SetColor(COLOR_TYPE_BG, _color);

    /* 書き込み処理 */
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < strlen(NumberLogo[_num][i]); j++) {
            if (NumberLogo[_num][i][j] == 'x') {
                SetScreen(_center.x - 2 + j * 2, _center.y - 2 + i, "  ");
            }
        }
    }

    /* 色をリセット */
    SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
}