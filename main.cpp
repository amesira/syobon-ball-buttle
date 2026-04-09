//===================================================
// main.cpp [メイン]
// 
// 作成者：北村美羽　　作成日：2024/12/11
//===================================================
#include "conioex.h"
#include "main.h"
#include "utils.h"

#include "screen.h"

#include "title.h"
#include "game.h"
#include "result.h"

#include"scene.h"

#include"test.h"

#include"sound.h"

#include "block.h"
#include "player.h"

#include"ranking.h"

#if defined(_WIN64) || defined(_M_X64)
#ifndef _DEBUG
#define show 0
#pragma comment(lib, "./Library/HEW_x64_Release.lib")
#else
#define show 1
#pragma comment(lib, "./Library/HEW_x64_Debug.lib")
#endif

#elif defined(_WIN32) || defined(_M_IX86)
#ifndef _DEBUG
#define show 0
#pragma comment(lib, "./Library/HEW_x86_Release.lib")
#else
#define show 1
#pragma comment(lib, "./Library/HEW_x86_Debug.lib")
#endif
#endif

// *****************************************************************************
// マクロ定義
// *****************************************************************************
#define	DEBUG_TIMER (500)	// デバッグ表示の間隔 500ms
#define WINDOWPOS_X (275)
#define WINDOWPOS_Y (100)

#define BG_MOVE_SPAWN (20)

// *****************************************************************************
// プロトタイプ宣言
// *****************************************************************************
bool HEWStartup(void);
bool HEWCleanup(void);

#ifdef _DEBUG
void DispFPS(void);	// デバッグ時のみ有効な関数
#endif

void ConnectionController(void);
void CheckConnectionGamepad(void);


// *****************************************************************************
// グローバル変数
// *****************************************************************************
int g_fpsCounter;				//  FPSカウンタ
SCENE Scene;

bool connectGamePad;
bool ConnectKeyTrigger;
int ConnectResultFrame;

int BackgroundCntFrame;
int BackgroundNumber;

bool IsEnd;

// =============================================================================
// メイン関数
// =============================================================================
int main(void)
{
	int execLastTime;	// ゲーム処理をした時間（タイマー値）
	int fpsLastTime;	// デバッグ表示をした時間（タイマー値）
	int currentTime;	// 現在の時間（タイマー値）
	int frameCount;		// ゲームの処理をした回数


	setcaption((char*)"(´・ω・`)のボールバトル");

	//  タイマー分解能を高精度に設定
	//  1/1000秒ごとに1ずつ増えるタイマーを使える
	timeBeginPeriod(1);

	execLastTime =
		fpsLastTime = timeGetTime();	// 現在のタイマー値取得

	// 変数を0に初期化
	currentTime =
		frameCount = 0;

	//  カーソル表示ＯＦＦ
	setcursortype(NOCURSOR);

	/* ウィンドウ情報の初期化 */
	HEWStartup();

	/* ◇スクリーンの初期化 */
	InitializeColors();
	ClearScreen();

	/* ◇サウンド設定の初期化 */
	InitializeSound();

	/* 乱数の初期化 */
	srand(time(NULL));

	/* ゲームパッド接続の初期化 */
	ConnectKeyTrigger = false;
	CheckConnectionGamepad();

	/* 背景のフレーム初期化 */
	BackgroundCntFrame = BG_MOVE_SPAWN;
	BackgroundNumber = 0;

	/* プレイヤーの色の初期化 */
	SetPlayerColor(0, GetColors()[COLOR_LIGHT_MAGENTA]);
	SetPlayerColor(1, GetColors()[COLOR_LIGHT_GREEN]);

	/* ランキングの読み込み */
	InitializeRankingData();

	/* BGMを流す */
	PlaySound_BGM(BGM_BASE);

	IsEnd = false;

	/* システムクリア */
	system("cls");

	// ==========================
	// この辺で初期化処理を行う
	// ==========================
	Scene = SCENE_TITLE;

	//Scene = SCENE_TUTORIAL;

	switch (Scene) {
	case SCENE_TITLE:
		InitializeTitle();
		break;
	case SCENE_GAME:
		InitializeGame();
		break;
	case SCENE_RESULT:
		InitializeResult();
		break;
	case SCENE_TEST:
		InitializeTest();
		break;
	default:break;
	}
	InitializeSceneMovement();

	//  ここからゲームループ
	do
	{
		currentTime = timeGetTime();	// 現在のタイマー値
		if ((currentTime - fpsLastTime) >= DEBUG_TIMER)	// タイマーの差が500ms以上かどうか
		{	// 処理回数と経過時間から1秒間に何回処理できるかを計算
			g_fpsCounter = frameCount * 1000 / (currentTime - fpsLastTime);
			fpsLastTime = currentTime;	// 現在のタイマー値を保存
			frameCount = 0;				// 処理回数リセット
		}

		// 前回ゲーム処理時のタイマー値と現在のタイマー値の差が
		// 1/60秒(17ms)以上になっていたら処理を実行
		if ((currentTime - execLastTime) >= (1000 / 60))
		{
			execLastTime = currentTime;// 現在のタイマー値保存

			// 更新処理
			switch (Scene) {
			case SCENE_TITLE:
				UpdateTitle();
				break;
			case SCENE_GAME:
				UpdateGame();
				break;
			case SCENE_RESULT:
				UpdateResult();
				break;
			case SCENE_TEST:
				UpdateTest();
				break;
			default:break;
			}
			UpdateSceneMovement();
			

			// 書き込み処理

			/* 背景の書き込み */
			BackgroundCntFrame--;
			if (BackgroundCntFrame <= 0) {
				BackgroundCntFrame = BG_MOVE_SPAWN;
				BackgroundNumber++;
			}
			COLOR_RGB bgColors[2] = { GetColors()[COLOR_BG],{30,30,30}};
			WriteBackground({ 0.0f,0.0f }, { SCREEN_SIZE_WIDTH,SCREEN_SIZE_HEIGHT }, &BackgroundNumber, bgColors, { 6.0f,3.0f });

			/* 各シーンの書き込み */
			switch (Scene) {
			case SCENE_TITLE:
				WriteTitle();
				break;
			case SCENE_GAME:
				WriteGame();
				break;
			case SCENE_RESULT:
				WriteResult();
				break;
			case SCENE_TEST:
				WriteTest();
				break;
			default:break;
			}

			/* シーン遷移演出の書き込み */
			WriteSceneMovement();

			//  デバッグ時のみ表示
#ifdef _DEBUG

			DispFPS();

			switch (Scene) {
			case SCENE_TITLE:
				break;
			case SCENE_GAME:
				break;
			case SCENE_RESULT:
				break;
			case SCENE_TEST:
				break;
			default:break;
			}
#endif
			/* ゲームパッド接続 */
			ConnectionController();

			/* ★スクリーン描画 */
			DrawScreen();	// 描画処理

#ifdef _DEBUG
			if (inport(PK_X)) {
				std::cout << "debug.";
			}
#endif

			ClearScreen();	// 画面クリア処理

			frameCount++;// ゲーム処理回数アップ

			if (inport(PK_ESC)) {
				GameEnd();
			}
		}
	} while (!IsEnd); // ESC押すまでループ（ESCを押したらループ終了）


	// ===============================
	// この辺で後始末処理を行う
	// ===============================
	switch (Scene) {
	case SCENE_TITLE:
		FinalizeTitle();
		break;
	case SCENE_GAME:
		FinalizeGame();
		break;
	case SCENE_RESULT:
		FinalizeResult();
		break;
	case SCENE_TEST:
		FinalizeTest();
		break;
	default:break;
	}

	/* ウィンドウ情報を戻す */
	HEWCleanup();

	//  カーソル表示ＯＮ
	setcursortype(NORMALCURSOR);

	//  タイマー分解能を戻す
	timeEndPeriod(1);

	return 0;
}

// =============================================================================
// シーンの切り替え
// =============================================================================
void SetScene(SCENE _s) {
	/* 現在のシーンの終了処理 */
	switch (Scene) {
	case SCENE_TITLE:
		FinalizeTitle();
		break;
	case SCENE_GAME:
		FinalizeGame();
		break;
	case SCENE_RESULT:
		FinalizeResult();
		break;
	case SCENE_TEST:
		FinalizeTest();
		break;
	default:break;
	}

	/* 画面のクリア */
	//clrscr();

	/* スクリーンの初期化 */
	ClearScreen();
	
	/* シーンの切り替え */
	Scene = _s;

	/* 切り替え先のシーンの初期化 */
	switch (Scene) {
	case SCENE_TITLE:
		InitializeTitle();
		break;
	case SCENE_GAME:
		InitializeGame();
		break;
	case SCENE_RESULT:
		InitializeResult();
		break;
	case SCENE_TEST:
		InitializeTest();
		break;
	default:break;
	}
}

void GameEnd(void) {
	IsEnd = true;
}

//===================================================
// コントローラー接続
//===================================================
void ConnectionController(void) {
	ConnectResultFrame--;
	if (inport(PK_SP)) {
		SetColor(COLOR_TYPE_TEXT, { 200,200,0 });
		SetColor(COLOR_TYPE_BG, { 30,30,30 });

		SetScreen(0, 0, "Space＋Jキーでゲームパッド接続を行います");
		SetScreen(0, 1, "現在の接続状況：");
		if (connectGamePad) {
			SetScreen(strlen("現在の接続状況："), 1, "〇");
		}
		else {
			SetScreen(strlen("現在の接続状況："), 1, "×");
		}

		if (ConnectResultFrame > 0) {
			if (connectGamePad) {
				SetScreen(0, 2, "接続完了！");
			}
			else {
				SetScreen(0, 2, "接続できませんでした。ゲームパッドを繋ぎなおしてください。");
			}
		}

		SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
		SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);

		if (inport(PK_J)) {
			if (!ConnectKeyTrigger) {
				ConnectKeyTrigger = true;

				CheckConnectionGamepad();
				ConnectResultFrame = 120;
			}
		}
		else {
			ConnectKeyTrigger = false;
		}
	}
	
}
void CheckConnectionGamepad(void) {
	if (inport(PJ1_BTNS) == -1 || inport(PJ2_BTNS) == -1) {
		connectGamePad = false;
	}
	else {
		connectGamePad = true;
	}
}

bool GetConnectGamepadState(void) {
	return connectGamePad;
}

#ifdef _DEBUG
// =============================================================================
// デバッグ表示
// =============================================================================
void DispFPS(void)
{
	/* 色設定 */
	SetColor(COLOR_TYPE_TEXT, { 0,100,130 });
	SetColor(COLOR_TYPE_BG, { 0,0,0 });

	/* FPS表示 */
	SetScreen(0, 0, "FPS:");
	char fpsCnt[32];
	strcpy(fpsCnt, IntToString(g_fpsCounter));
	SetScreen(0 + strlen("FPS:"), 0, fpsCnt);

	/* 色を戻す */
	SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
	SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
}
#endif