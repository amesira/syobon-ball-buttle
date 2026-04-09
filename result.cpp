//===================================================
// result.cpp [リザルトシーン制御]
// 
// 作成者：北村美羽　　作成日：2025/01/22
//===================================================
#include"main.h"
#include"result.h"

#include"screen.h"

#include"block.h"
#include"player.h"
#include"explosion.h"
#include"direction.h"

#include"game.h"

#include"manager.h"

#include"sound.h"

#include"utils.h"
#include"score.h"

#include"scene.h"

#include"kakasi.h"

#include"ranking.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define RESULT_DISP_SPAWN (60)

//===================================================
// グローバル変数
//===================================================
char ResultLogo[10][128] = {
" x    x    xxxxxxx  xxxx x x      x",
"x x xxxxx  x  x  x   x x  x x  xxxxxxx",
" x    x    xxxxxxx    x    x      x",
"x x xxxxx  x  x  x  xxxxxxx x   xxxxx",
"xxx        xxxxxxx     x x        x",
" x  xxxxx     x     xxxxxxxxx xxxxxxxxx",
"xxx x   x xxxxxxxxx    x x      x  x x",
"xx  x   x   x x x     x  x  x xxx   x",
" x  xxxxx xx  x  xx xx   xxxx   xxx  xx",
"", };

float ResultLogoPosX = 0;
float ResultLogoPosX2 = 0;

char ResultScoreText[SCORE_TYPE_MAX][128] = {
    "相手にボールをぶつけた数",
    "　　相手を落とした数",
    "相手に必殺技をぶつけた数",
};

int CntResultFrame;
bool IsResultSceneLoaded;
int DispResultScoreNum;
bool IsDispPointRate;
bool IsTotalScoreDisp;
int CntDispScore;

int RotateRandomScore[PLAYER_MAX] = { 0,0 };

bool SetExit;
bool IsLoadTitle;
int LeftBlockNum;

COLOR_NAME confettiColors[10] = {
    COLOR_LIGHT_MAGENTA,
    COLOR_LIGHT_GREEN,
    COLOR_LIGHT_RED,
    COLOR_CYAN,
    COLOR_ORANGE,
    COLOR_PINK,

COLOR_NAME_MAX };
int confettiColorNum;

int confettiPosX = 0.0f, rainPosX = 0.0f;

bool IsDraw;

// かかし
int KakasiScorePoint;
int DispKakasiScoreSpawn;
int DispKakasiScore;
int KakasiRankState;

//===================================================
// プロトタイプ宣言
//===================================================
void UpdateResult_ResultLogo(void);
void WriteResult_ResultLogo(void);

//===================================================
// リザルトシーン初期化
//===================================================
void InitializeResult(void) {
    InitializeBlock();
    InitializePlayer();
    InitializeBall();
    InitializeExplosion();
    InitializeDirection();

    /* プレイヤー設定 */
    if (GetGameNumber() < PLAYER_MAX) {
        SetPlayerCnt(1);
        KakasiScorePoint = GetKakasiScore();
        if (KakasiScorePoint == 0) {
            DispKakasiScoreSpawn = 0;
        }
        else {
            DispKakasiScoreSpawn = 120 / KakasiScorePoint;
        }
        DispKakasiScore = -2;

        InitializeKakasi();
        
        KakasiRankState = SetRankingData(KakasiScorePoint, GetPlayerColor(GetGameNumber()));

        InitializeDispRanking(60.0f, 0);
    }
    else {
        SetPlayerCnt(PLAYER_MAX);
    }
    SetPlayerPlaying(true);

    /* 床Blockを生成 */
    SetBlock({ -20.0f,21.0f }, { 100.0f,1.0f }, BLOCK_TYPE_FLOOR);

    /* 壁Blockを生成 */
    LeftBlockNum = SetBlock({ 0.0f,WALL_EDGE_DOWN +3.0f }, { WALL_EDGE_LEFT,30.0f }, BLOCK_TYPE_WALL);  // 左の壁
    SetBlock({ WALL_EDGE_RIGHT ,WALL_EDGE_DOWN + 3.0f }, { SCREEN_SIZE_WIDTH - WALL_EDGE_RIGHT,30.0f }, BLOCK_TYPE_WALL);    // 右の壁

    /* パラメータ初期化 */
    CntResultFrame = 0;
    IsResultSceneLoaded = false;
    DispResultScoreNum = 0;
    IsDispPointRate = false;
    IsTotalScoreDisp = false;
    CntDispScore = 3;
    SetExit = false;

    IsLoadTitle = false;

    confettiColorNum = 0;

    ResultLogoPosX = 40.0f;
    ResultLogoPosX2 = -100.0f;

    IsDraw = false;
    confettiPosX = 0.0f;
    rainPosX = 0.0f;
    if (GetScore(SCORE_TYPE_TOTAL, 0) < GetScore(SCORE_TYPE_TOTAL, 1)) {
        confettiPosX = 38.0f;
        rainPosX = 5.0f;
    }
    else if (GetScore(SCORE_TYPE_TOTAL, 0) > GetScore(SCORE_TYPE_TOTAL, 1)) {
        confettiPosX = 5.0f;
        rainPosX = 38.0f;
    }
    else {
        IsDraw = true;
    }
}

//===================================================
// リザルトシーン更新処理
//===================================================
void UpdateResult(void) {
    UpdateBlock();
    UpdatePlayer();
    UpdateBall();
    UpdateExplosion();
    UpdateDirection();
    UpdateSound();

    GenerateBall();

    UpdateResult_ResultLogo();

    if (GetGameNumber() < PLAYER_MAX) {
        UpdateKakasi();
        UpdateDispRanking();
    }

    CntResultFrame++;
    if (!IsResultSceneLoaded) { // シーン遷移中
        if (CntResultFrame >= LOADING_SCENE_FRAME) {
            CntResultFrame = 0;
            IsResultSceneLoaded = true;
        }
    }
    else { // 結果発表演出
        if (GetGameNumber() == PLAYER_MAX) {
            if (CntResultFrame >= RESULT_DISP_SPAWN) {
                CntResultFrame = 0;
                if (DispResultScoreNum < 3) {
                    DispResultScoreNum++;
                    PlaySound_SE(SE_PIPI_1);
                }
                else if (!IsDispPointRate) {
                    IsDispPointRate = true;
                    SetExplosion({ 15 + 5,13 }, { 0.2f,0.0f });
                    SetExplosion({ 15 + 5,15 }, { 0.2f,0.0f });
                    SetExplosion({ 60 + 5,13 }, { 0.2f,0.0f });
                    SetExplosion({ 60 + 5,15 }, { 0.2f,0.0f });
                    PlaySound_SE(SE_PIPI_2);
                }
                else {
                    IsTotalScoreDisp = true;
                    CntDispScore--;

                    if (CntDispScore == 0) {
                        PlaySound_SE(SE_DEN);
                        PlaySound_SE(SE_SPOTLIGHT);
                    }
                    if (!IsDraw && CntDispScore == -2) {
                        PlaySound_SE(SE_HAKUSYU);
                    }
                    if (!SetExit && CntDispScore < -1) {
                        GetBlock()[LeftBlockNum].isUse = false;
                        SetBlock({ 0.0f,WALL_EDGE_DOWN - 10.0f }, { WALL_EDGE_LEFT,30.0f }, BLOCK_TYPE_WALL);
                        for (int i = 0; i < 5; i++) {
                            SetExplosion({ WALL_EDGE_LEFT,20.0f - i }, { 0.2f,0.0f });
                        }
                        SetExit = true;
                    }
                }
            }


            if (CntDispScore < -1 && !IsDraw) {
                /* 紙吹雪と雨の演出 */
                if (CntResultFrame % 5 == 0) {
                    // 紙吹雪
                    SetExplosion({ (float)(rand() % 38) + confettiPosX,0.0f }, { ((float)(rand() % 4) - 2.0f) * 0.1f,0.2f }, GetColors()[confettiColors[confettiColorNum]], 30);
                    confettiColorNum++;
                    if (confettiColors[confettiColorNum] == COLOR_NAME_MAX) {
                        confettiColorNum = 0;
                    }
                    // 雨
                    SetExplosion({ (float)(rand() % 38) + rainPosX,0.0f }, { 0.0f,0.5f }, { 0,100,200 }, 15, true, "｜");
                }
                if (CntDispScore == -2) {
                    PlaySound_SE(SE_TERERE);
                }
            }
        }
        else { // かかし
            if (DispKakasiScore >= KakasiScorePoint) {
                if (CntResultFrame >= 60 && CntResultFrame % 3 == 0) {
                    if (KakasiScorePoint == 0) {
                        // 雨
                        SetExplosion({ (float)(rand() % 70) + 5,0.0f }, { 0.0f,0.5f }, { 0,100,200 }, 15, true, "｜");
                    }
                    else {
                        // 紙吹雪
                        SetExplosion({ (float)(rand() % 70) + 5,0.0f }, { ((float)(rand() % 4) - 2.0f) * 0.1f,0.2f }, GetColors()[confettiColors[confettiColorNum]], 30);
                        confettiColorNum++;
                        if (confettiColors[confettiColorNum] == COLOR_NAME_MAX) {
                            confettiColorNum = 0;
                        }

                        if (DispKakasiScore == KakasiScorePoint) {
                            PlaySound_SE(SE_HAKUSYU);
                        }
                    }
                    DispKakasiScore++;

                    if (!SetExit && DispKakasiScore > KakasiScorePoint + 1) {
                        GetBlock()[LeftBlockNum].isUse = false;
                        SetBlock({ 0.0f,WALL_EDGE_DOWN - 10.0f }, { WALL_EDGE_LEFT,30.0f }, BLOCK_TYPE_WALL);
                        for (int i = 0; i < 5; i++) {
                            SetExplosion({ WALL_EDGE_LEFT,20.0f - i }, { 0.2f,0.0f });
                        }
                        SetExit = true;
                    }
                }
            }
            else if (CntResultFrame >= DispKakasiScoreSpawn) {
                CntResultFrame = 0;
                DispKakasiScore++;

                if (DispKakasiScore == 0) { // かかし用の足場を設置
                    SetBlock({ 5.0f,7.0f }, { 20.0f,1.0f }, BLOCK_TYPE_PLATFORM);
                    SetBlock({ 55.0f,7.0f }, { 20.0f,1.0f }, BLOCK_TYPE_PLATFORM);
                }
                else if (DispKakasiScore > 0 && DispKakasiScore <= KAKASI_MAX) {
                    if (DispKakasiScore % 2 == 0) {
                        SetKakasi(5, { 15.0f,0.0f });
                    }
                    else {
                        SetKakasi(5, { 65.0f,0.0f });
                    }
                }
                
                if (DispKakasiScore > 0) {
                    PlaySound_SE(SE_BEEP_1);
                }
            }
        }
    }
    
    /* タイトル画面へ戻る */
    if (!IsLoadTitle) {
        for (int i = 0; i < PLAYER_MAX; i++) {
            if (GetPlayer()[i].transform.pos.x < -20.0f) {
                SetSceneMovement(SCENE_TITLE);
                IsLoadTitle = true;
            }
        }
    }

#ifdef _DEBUG
    if (inport(PK_3)) {
        /* タイトルシーンへ切り替え */
        SetScene(SCENE_TITLE);
    }
#endif
}

void UpdateResult_ResultLogo(void) {
    ResultLogoPosX -= 0.2f;
    ResultLogoPosX2 -= 0.2f;

    /* ローテーション */
    if (ResultLogoPosX < -100) {
        ResultLogoPosX = ResultLogoPosX2 + 110.0f;
    }
    if (ResultLogoPosX2 < -100) {
        ResultLogoPosX2 = ResultLogoPosX + 105.0f;
    }
}
//===================================================
// リザルトシーン描画処理
//===================================================
void WriteResult(void) {   // 描画したい順に並べる
    WriteResult_ResultLogo();

    WriteDirection();

    WriteExplosion();

    WritePlayer();
    if (GetGameNumber() < PLAYER_MAX) {
        WriteKakasi();
    }
    WriteBall();


    int yPos = 11;

    for (int i = 0; i < DispResultScoreNum; i++) {
        char str[128] = "";

        /* プレイヤーAのスコア */
        SetColor(COLOR_TYPE_TEXT, GetPlayerColor(0));
        strcpy(str, IntToString(GetScore((SCORE_TYPE)i, 0)));
        SetScreen(15, yPos + i * 2, str, true);

        /* プレイヤーBのスコア */
        SetColor(COLOR_TYPE_TEXT, GetPlayerColor(1));
        strcpy(str, IntToString(GetScore((SCORE_TYPE)i, 1)));
        SetScreen(60, yPos + i * 2, str, true);
    
    }

    if (GetGameNumber() == PLAYER_MAX) {
        if (IsDispPointRate) {
            char str[128] = "";

            for (int i = 0; i < 2; i++) {
                switch (i) {
                case 0:
                    strcpy(str, IntToString(SCORE_POINT_FALL));
                    break;
                case 1:
                    strcpy(str, IntToString(SCORE_POINT_SP));
                    break;
                }

                /* プレイヤーAのスコア */
                SetColor(COLOR_TYPE_TEXT, GetPlayerColor(0));
                SetScreen(15 + 3, yPos + (i + 1) * 2, "x", true);
                SetScreen(15 + 5, yPos + (i + 1) * 2, str, true);

                /* プレイヤーBのスコア */
                SetColor(COLOR_TYPE_TEXT, GetPlayerColor(1));
                SetScreen(60 + 3, yPos + (i + 1) * 2, "x", true);
                SetScreen(60 + 5, yPos + (i + 1) * 2, str, true);
            }
        }

        if (CntDispScore <= 0 && !IsDraw) { // スポットライト
            if (GetScore(SCORE_TYPE_TOTAL, 0) > GetScore(SCORE_TYPE_TOTAL, 1)) {
                WriteSpotLight(20);
            }
            else {
                WriteSpotLight(57);
            }
        }

        for (int i = 0; i < DispResultScoreNum; i++) {
            /* 文字 */
            SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_YELLOW]);
            SetScreen(27, yPos + i * 2, ResultScoreText[i], true);
        }
    }
    else {
        if (DispKakasiScore > KakasiScorePoint) { // スコアの値になった
            WriteSpotLight(40);
            SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
            if (KakasiScorePoint == 0) {
                SetScreen(54, 9, "かかしを一体も");
                SetScreen(56, 11, "壊せなかった…");
            }
            else {
                SetScreen(20, 9, "全部で");
                SetScreen(54, 9, "体のかかしを壊した！");
            }

            
        }
        WriteDispRanking();
    }

    WriteBlock();

    if (GetGameNumber() == PLAYER_MAX) {
        if (IsTotalScoreDisp) {
            if (CntDispScore > 0) { // デケデケデケデケ…
                if (CntResultFrame % 5 == 0) { // 5フレームごとにランダム値
                    RotateRandomScore[0] = rand() % 100;
                    RotateRandomScore[1] = rand() % 100;

                    PlaySound_SE(SE_BEEP_1);
                }
                WriteManager_Number({ 15.0f,5.0f }, RotateRandomScore[0] / 10, GetPlayerColor(0));
                WriteManager_Number({ 23.0f,5.0f }, RotateRandomScore[0] % 10, GetPlayerColor(0));

                WriteManager_Number({ 52.0f,5.0f }, RotateRandomScore[1] / 10, GetPlayerColor(1));
                WriteManager_Number({ 60.0f,5.0f }, RotateRandomScore[1] % 10, GetPlayerColor(1));
            }
            else {// デン！ 最終スコアを表示
                WriteManager_Number({ 15.0f,5.0f }, GetScore(SCORE_TYPE_TOTAL, 0) / 10, GetPlayerColor(0));
                WriteManager_Number({ 23.0f,5.0f }, GetScore(SCORE_TYPE_TOTAL, 0) % 10, GetPlayerColor(0));

                WriteManager_Number({ 52.0f,5.0f }, GetScore(SCORE_TYPE_TOTAL, 1) / 10, GetPlayerColor(1));
                WriteManager_Number({ 60.0f,5.0f }, GetScore(SCORE_TYPE_TOTAL, 1) % 10, GetPlayerColor(1));

                if (IsDraw) {
                    SetColor(COLOR_TYPE_TEXT, { 160,160,160 });
                    SetScreen(34, 5, "引き分け");
                }

                if (CntDispScore == 0) {

                }
            }
        }
    }
    else {
        if (KakasiScorePoint == 0) {
            WriteManager_Number({ 35.0f,6.0f }, KakasiScorePoint / 10, GetPlayerColor(GetGameNumber()));
            WriteManager_Number({ 43.0f,6.0f }, KakasiScorePoint % 10, GetPlayerColor(GetGameNumber()));
        }
        else if (DispKakasiScore > 0) {
            if (DispKakasiScore > KakasiScorePoint) {
                WriteManager_Number({ 35.0f,6.0f }, KakasiScorePoint / 10, GetPlayerColor(GetGameNumber()));
                WriteManager_Number({ 43.0f,6.0f }, KakasiScorePoint % 10, GetPlayerColor(GetGameNumber()));

                SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_YELLOW]);
                switch ((RANKING_STATE)KakasiRankState) {
                case RANKING_STATE_HIGH_SCORE: // ハイスコア
                    SetScreen(55, 12, "ハイスコア！！！");
                    break;
                case RANKING_STATE_DOURITU_TOP: // 同率一位
                    SetScreen(55, 12, "同率1位！！");
                    break;
                default:
                    if (KakasiRankState >= (int)RANKING_STATE_RANKIN) {
                        char numStr[32];
                        char rankinStr[64];

                        strcpy(numStr, IntToString(KakasiRankState));
                        strcpy(rankinStr, IntStringToFullWidth(numStr));
                        strcat(rankinStr, "位になったよ！");

                        SetScreen(55, 12, "ランクイン！");
                        SetScreen(57, 14, rankinStr);
                    }
                    break;
                }
                SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_BG]);

                if (DispKakasiScore == KakasiScorePoint + 1) {
                    PlaySound_SE(SE_DEN);
                    PlaySound_SE(SE_SPOTLIGHT);
                }
            }
            else {
                WriteManager_Number({ 35.0f,6.0f }, DispKakasiScore / 10, GetPlayerColor(GetGameNumber()));
                WriteManager_Number({ 43.0f,6.0f }, DispKakasiScore % 10, GetPlayerColor(GetGameNumber()));
            }
        }
    }

    if (SetExit) {
        SetColor(COLOR_TYPE_TEXT, {40,40,40});
        SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BLOCK_ORANGE]);
        SetScreen(0, 21, "←タイトルへ戻る");

        SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
        SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
    }
}

#pragma region リザルトシーン描画のサブ関数
// 結果発表ロゴの描画
void WriteResult_ResultLogo(void) {
    SetColor(COLOR_TYPE_BG, { 100,100,100 });
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < strlen(ResultLogo[i]); j++) {
            if (ResultLogo[i][j] == 'x') {
                SetColorArea((int)ResultLogoPosX + j * 2 + 0, i + 1, COLOR_TYPE_BG, { 100,100,100 }, false);
                SetColorArea((int)ResultLogoPosX + j * 2 + 1, i + 1, COLOR_TYPE_BG, { 100,100,100 }, false);
                SetColorArea((int)ResultLogoPosX2 + j * 2 + 0, i + 1, COLOR_TYPE_BG, { 100,100,100 }, false);
                SetColorArea((int)ResultLogoPosX2 + j * 2 + 1, i + 1, COLOR_TYPE_BG, { 100,100,100 }, false);
            }
        }
    }
    SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
}

#pragma endregion


//===================================================
// リザルトシーン終了処理
//===================================================
void FinalizeResult(void) {
    FinalizeBlock();
    FinalizeBall();
    FinalizePlayer();
    FinalizeExplosion();
    FinalizeDirection();
}

