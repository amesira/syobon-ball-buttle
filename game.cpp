//===================================================
// game.cpp [ゲームシーン制御]
// 
// 作成者：北村美羽　　作成日：2024/12/11
//===================================================
#include"main.h"
#include"game.h"

#include"block.h"

#include"player.h"
#include"explosion.h"
#include"direction.h"

#include"manager.h"
#include"title.h"

#include"sound.h"

#include"kakasi.h"

#include"scene.h"

#include"ball.h"

#include"ui.h"
#include"score.h"

#define CONIOEX
#include"conioex.h"

int GameNum = 0;

//===================================================
// ゲームシーン初期化
//===================================================
void InitializeGame(void) {
    InitializePlayer();
    InitializeBlock();
    InitializeExplosion();
    InitializeBall();
    InitializeDirection();
    InitializeManager();
    InitializeUI();

    InitializeScore();

    if (GetGameNumber() < PLAYER_MAX) {
        SetPlayerCnt(1);
        InitializeKakasi();

        SetKakasi(5, { 36.0f,0.0f });
    }
    else {
        SetPlayerCnt(PLAYER_MAX);
    }
}

//===================================================
// ゲームシーン更新処理
//===================================================
void UpdateGame(void) {
    //UpdateTitle_TitleLogo();

    UpdateBlock();
    UpdateExplosion();
    UpdateBall();
    UpdatePlayer();
    UpdateDirection();
    UpdateManager();
    UpdateSound();

    if (GetGameNumber() < PLAYER_MAX) {
        UpdateKakasi();
    }

#ifdef _DEBUG
    if (inport(PK_2)) {
        /* リザルトシーンへ切り替え */
        SetSceneMovement(SCENE_RESULT);
    }
#endif
}

//===================================================
// ゲームシーン描画処理
//===================================================
void WriteGame(void) {   // 描画したい順に並べる
    WriteDirection();
    WriteExplosion();

    WritePlayer();

    if (GetGameNumber() <PLAYER_MAX) {
        WriteKakasi();
    }

    WriteBall();

    WriteBlock();

    WriteUI();

    WriteManager();
}

//===================================================
// ゲームシーン終了処理
//===================================================
void FinalizeGame(void) {
    FinalizePlayer();
    FinalizeBlock();
    FinalizeExplosion();
    FinalizeBall();
    FinalizeKakasi();
    FinalizeDirection();
}

void SetGameNumber(int _n) {
    GameNum = _n;
}

int GetGameNumber() {
    return GameNum;
}