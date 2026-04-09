//===================================================
// test.cpp [テスト。シーン制御]
// 
// 作成者：北村美羽　　作成日：2025/01/22
//===================================================
#include"main.h"
#include"screen.h"

#include"test.h"

#include"direction.h"
#include"explosion.h"
#include"manager.h"

#include"ball.h"

#include"ui.h"

#define CONIOEX
#include"conioex.h"

int frameCnt = 0;

//===================================================
// テスト。シーン初期化
//===================================================
void InitializeTest(void) {
    InitializeExplosion();
    InitializeDirection();
    InitializeBall();

    SetBall({ 15.0f,7.0f }, { 0.0f,0.0f }, (char*)"H");
    SetBall({ 16.0f,7.0f }, { 0.0f,0.0f }, (char*)"H");
}

//===================================================
// テスト。シーン更新処理
//===================================================
void UpdateTest(void) {
    UpdateExplosion();
    UpdateDirection();
    UpdateBall();

    if (inport(PK_1)) {
        /* ゲームシーンへ切り替え */
        SetScene(SCENE_GAME);
    }
}

//===================================================
// テスト。シーン描画処理
//===================================================
void WriteTest(void) {   // 描画したい順に並べる
    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
    SetScreen(0, 1, "テスト。");
    SetScreen(0, 2, "1を押してスタートする");

    //WriteShootDownDirection(10);
    //frameCnt++;
    //if (frameCnt > 60) {
    //    /*frameCnt = 0;
    //    SetShootDownEffect(10);*/
    //    SetDirection({ 10.0f,0.0f }, DIRECTION_TYPE_SHOOTDOWN);
    //}
    WriteDirection();

    WriteExplosion();

    WriteBall();

    //WriteManager_Number({ 40.0f,5.0f }, 6, { 100,10,0 });
}

//===================================================
// テスト。シーン終了処理
//===================================================
void FinalizeTest(void) {
    FinalizeExplosion();
    FinalizeBall();
    FinalizeDirection();
}