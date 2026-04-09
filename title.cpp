//===================================================
// title.cpp [タイトルシーン制御]
// 
// 作成者：北村美羽　　作成日：2025/01/22
//===================================================
#include"main.h"
#include"screen.h"

#include"block.h"
#include"player.h"
#include"ball.h"
#include"explosion.h"

#include"direction.h"

#include"game.h"

#include"scene.h"

#include"manager.h"

#include"sound.h"

#include"title.h"

#include"ranking.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// 列挙体
//===================================================
enum TITLE_SELECT {
    TITLE_SELECT_TAISEN = 0,
    TITLE_SELECT_KAKASI,

    TITLE_SELECT_END,

    TITLE_SELECT_MAX,
};

//===================================================
// マクロ定義
//===================================================
#define SCENE_MOVEMENT_SPEED (2.5f)
#define WIDGHET_POS_Y (2)

#define PLAYER_COLOR_MAX (10)

//===================================================
// グローバル変数
//===================================================
char TitleLogo_BallButtle[8][256] = { 
"",
"  x x            x x        x    x       x x",
"xxxxx            x x     x x     x       x x" ,
"  x     x        x x     x x     xx      x x" ,
"x x x    xxxx    x x x   x  x    x xx    x x x" ,
"x x x           x  xx   x   x    x      x  xx",
"  x             x  x    x   x    x      x  x", };
char TitleLogo_Syobon[8][256] = {
" x   x                            xx x",
"x   x                                 x",
"x                   x  x               x    xxxx",
"x            x     x x x     x         x   x x  x",
"x                  x x x               x   x x  x",
"x                  xxxx               x    x x  x",
" x                                   x      x  x",
};

char TitleSelectStr[TITLE_SELECT_MAX][64] = {
    "対戦モード（二人でバトル）",
    "かかしモード（一人用）",
    "ゲーム終了",
};

int SelectNum[PLAYER_MAX + 1];

bool IsTitleSceneMovement;

float TitleLogoPosX = 0.0f;
float TitleLogoPosX2 = 0.0f;

bool InputDecision[PLAYER_MAX];
bool InputUp[PLAYER_MAX];
bool InputDown[PLAYER_MAX];
bool InputLeft[PLAYER_MAX];
bool InputRight[PLAYER_MAX];

bool InputChangeOpeButton[PLAYER_MAX];
bool InputChangeColor[PLAYER_MAX];

TITLE_SELECT TitleSelect;
bool IsTitleSelected;
int SelectedPlayerNum;

COLOR_NAME PlayerChangeColors[PLAYER_COLOR_MAX]= { 
    COLOR_LIGHT_MAGENTA,
    COLOR_LIGHT_GREEN,
    COLOR_LIGHT_RED,
    COLOR_CYAN,
    COLOR_ORANGE,
    COLOR_PINK, 

COLOR_NAME_MAX};
int PlayerColorNameNum[PLAYER_MAX];

//===================================================
// プロトタイプ宣言
//===================================================
void UpdateTitle_ChangeOpeInput();
void UpdateTitle_ChangePlayerColor();

void CheckPlayerColorName();

//===================================================
// タイトルシーン初期化
//===================================================
void InitializeTitle(void) {
    IsTitleSelected = false;
    TitleSelect = (TITLE_SELECT)0;
    SelectedPlayerNum = -1;
    
    for (int i = 0; i < PLAYER_MAX; i++) {
        SelectNum[i] = 0;

        InputDecision[i] = false;
        InputUp[i] = false;
        InputDown[i] = false;

        InputChangeOpeButton[i] = false;
    }
    SelectNum[PLAYER_MAX] = 0;

    TitleLogoPosX = 40.0f;
    TitleLogoPosX2 = -100.0f;
    IsTitleSceneMovement = false;

    /* 初期化関数 */
    InitializeBlock();
    InitializePlayer();
    InitializeBall();
    InitializeExplosion();
    InitializeDirection();

    InitializeDispRanking(40.0f, 0);

    SetPlayerCnt(PLAYER_MAX);
    
    SetBlock({ 4.0f,21.0f }, { 70.0f,1.0f }, BLOCK_TYPE_FLOOR);

    SetBlock({ 5.0f,16.0f }, { 12.0f,1.0f }, BLOCK_TYPE_PLATFORM, 480, { 0.0f,0.0f });
    SetBlock({ 80.0f - 15.0f - 4.0f,16.0f }, { 12.0f,1.0f }, BLOCK_TYPE_PLATFORM, 480, { 0.0f,0.0f });

    /* 壁Blockを仮生成 */
    SetBlock({ 0.0f,WALL_EDGE_DOWN + 3.0f }, { WALL_EDGE_LEFT,30.0f }, BLOCK_TYPE_WALL);  // 左の壁
    SetBlock({ WALL_EDGE_RIGHT ,WALL_EDGE_DOWN + 3.0f }, { SCREEN_SIZE_WIDTH - WALL_EDGE_RIGHT,30.0f }, BLOCK_TYPE_WALL);    // 右の壁

    SetPlayerPlaying(false);

    CheckPlayerColorName();
}

//===================================================
// タイトルシーン更新処理
//===================================================
void UpdateTitle(void) {
    UpdateBlock();
    UpdatePlayer();
    UpdateBall();
    UpdateExplosion();
    UpdateDirection();
    UpdateSound();

    UpdateDispRanking();

    GenerateBall();

    if (GetPlayer()[0].pOnBlock != NULL && GetPlayerPlaying() == false) {
        SetPlayerPlaying(true); // 地面に着くまでは操作不可にしておく
    }

    UpdateTitle_TitleLogo();

    /* 入力状態を変更 */
    UpdateTitle_ChangeOpeInput();

    /* 色を変更 */
    UpdateTitle_ChangePlayerColor();

    /* 選択入力 */
    if (!IsTitleSelected) {
        for (int i = 0; i < PLAYER_MAX; i++) {
            if (*GetOperationState(i)) { // 操作中なら
                PLAYER_INPUT input = GetPlayerInput(i);

                if (input.inputPlayerAction) {
                    if (!InputDecision[i]) { // 決定
                        InputDecision[i] = true;

                        IsTitleSelected = true;
                        TitleSelect = (TITLE_SELECT)SelectNum[i];
                        SelectedPlayerNum = i;
                        SelectNum[PLAYER_MAX] = 0;

                        PlaySound_SE(SE_DECISION);
                    }
                }
                else {
                    InputDecision[i] = false;
                }

                if (input.inputPlayerUp) {
                    if (!InputUp[i]) { // 1つ上へ
                        InputUp[i] = true;

                        SelectNum[i]--;

                        /* 範囲外処理 */
                        if (SelectNum[i] < 0) {
                            SelectNum[i] = 0;
                        }
                        else {
                            PlaySound_SE(SE_BEEP_LIGHT);
                        }
                    }
                }
                else {
                    InputUp[i] = false;
                }

                if (input.inputPlayerDown) {
                    if (!InputDown[i]) { // 1つ下へ
                        InputDown[i] = true;

                        SelectNum[i]++;

                        /* 範囲外処理 */
                        if (SelectNum[i] >= TITLE_SELECT_MAX) {
                            SelectNum[i] = TITLE_SELECT_MAX - 1;
                        }
                        else {
                            PlaySound_SE(SE_BEEP_LIGHT);
                        }
                    }
                }
                else {
                    InputDown[i] = false;
                }
            }
        }
    }
    else{
        bool* pPlayerOpeState = GetOperationState(SelectedPlayerNum);
        *pPlayerOpeState = true;

        PLAYER_INPUT input = GetPlayerInput(SelectedPlayerNum);
        if (input.inputPlayerAction) {
            if (!InputDecision[SelectedPlayerNum]) {
                InputDecision[SelectedPlayerNum] = true;

                if (SelectNum[PLAYER_MAX] == 0) {
                    switch (TitleSelect) {
                    case TITLE_SELECT_KAKASI:
                        SetGameNumber(SelectedPlayerNum);
                        SetSceneMovement(SCENE_GAME);
                        break;
                    case TITLE_SELECT_TAISEN:
                        SetGameNumber(PLAYER_MAX);
                        SetSceneMovement(SCENE_GAME);
                        break;
                    case TITLE_SELECT_END:
                        GameEnd();
                        break;
                    default:
                        SetSceneMovement(SCENE_TITLE);
                        break;
                    }
                    PlaySound_SE(SE_DECISION);
                }
                else {
                    IsTitleSelected = false;
                    PlaySound_SE(SE_CANCEL);
                }
            }
        }
        else {
            InputDecision[SelectedPlayerNum] = false;
        }

        if (input.inputPlayerLeft) {
            if (!InputLeft[SelectedPlayerNum]) { // 1つ左へ
                InputLeft[SelectedPlayerNum] = true;

                SelectNum[PLAYER_MAX]--;

                /* 範囲外処理 */
                if (SelectNum[PLAYER_MAX] < 0) {
                    SelectNum[PLAYER_MAX] = 0;
                }
                else {
                    PlaySound_SE(SE_BEEP_LIGHT);
                }
            }
        }
        else {
            InputLeft[SelectedPlayerNum] = false;
        }

        if (input.inputPlayerRight) {
            if (!InputRight[SelectedPlayerNum]) { // 1つ右へ
                InputRight[SelectedPlayerNum] = true;

                SelectNum[PLAYER_MAX]++;

                /* 範囲外処理 */
                if (SelectNum[PLAYER_MAX] > 2) {
                    SelectNum[PLAYER_MAX] = 1;
                }
                else {
                    PlaySound_SE(SE_BEEP_LIGHT);
                }
            }
        }
        else {
            InputRight[SelectedPlayerNum] = false;
        }
    }

#ifdef _DEBUG
    if (inport(PK_1)) {
        /* ゲームシーンへ切り替え */
        SetSceneMovement(SCENE_GAME);
    }
    if (inport(PK_2)) {
        SetSceneMovement(SCENE_RESULT);
    }
    if (inport(PK_Z)) {
        SetScene(SCENE_TEST);
    }
#endif

}

#pragma region タイトル更新処理のサブ関数
// タイトルロゴの移動
void UpdateTitle_TitleLogo(void) {
    TitleLogoPosX -= 0.2f;
    TitleLogoPosX2 -= 0.2f;

    /* ローテーション */
    if (TitleLogoPosX < -100) {
        TitleLogoPosX = TitleLogoPosX2 + 110.0f;
    }
    if (TitleLogoPosX2 < -100) {
        TitleLogoPosX2 = TitleLogoPosX + 105.0f;
    }
}

// 選択状態に変更
void UpdateTitle_ChangeOpeInput() {
    bool* pPlayerOpeState = NULL;
    if (!GetConnectGamepadState()) {
        if (inport(PK_E)) {
            if (!InputChangeOpeButton[0]) {
                InputChangeOpeButton[0] = true;
                pPlayerOpeState = GetOperationState(0);
                *pPlayerOpeState = !*pPlayerOpeState;
            }
        }
        else {
            InputChangeOpeButton[0] = false;
        }
        if (inport(PK_K)) {
            if (!InputChangeOpeButton[1]) {
                InputChangeOpeButton[1] = true;
                pPlayerOpeState = GetOperationState(1);
                *pPlayerOpeState = !*pPlayerOpeState;
            }
        }
        else {
            InputChangeOpeButton[1] = false;
        }
    }
    else {
        if (inport(PJ1_BTNS) == JOYSTICK_BTNS_Y|| inport(PK_E)) {
            if (!InputChangeOpeButton[0]) {
                InputChangeOpeButton[0] = true;
                pPlayerOpeState = GetOperationState(0);
                *pPlayerOpeState = !*pPlayerOpeState;
            }
        }
        else {
            InputChangeOpeButton[0] = false;
        }

        if (inport(PJ2_BTNS) == JOYSTICK_BTNS_Y|| inport(PK_K)) {
            if (!InputChangeOpeButton[1]) {
                InputChangeOpeButton[1] = true;
                pPlayerOpeState = GetOperationState(1);
                *pPlayerOpeState = !*pPlayerOpeState;
            }
        }
        else {
            InputChangeOpeButton[1] = false;
        }
    }

    if (pPlayerOpeState!=NULL) {
        if (*pPlayerOpeState) {
            PlaySound_SE(SE_BEEP_LIGHT);
        }
        else {
            PlaySound_SE(SE_CANCEL);
        }
    }
}

// プレイヤーの色を変更
void UpdateTitle_ChangePlayerColor() {
    int GamepadButton[PLAYER_MAX] = { PJ1_BTNS,PJ2_BTNS };
    int Key[PLAYER_MAX] = { PK_Q,PK_L };

    if (GetConnectGamepadState()) {
        for (int i = 0; i < PLAYER_MAX; i++) {
            if (inport(GamepadButton[i]) == JOYSTICK_BTNS_X || inport(Key[i])) {
                if (!InputChangeColor[i]) {
                    InputChangeColor[i] = true;
                    PlayerColorNameNum[i]++;

                    /* 範囲外チェック */
                    if (PlayerChangeColors[PlayerColorNameNum[i]] == COLOR_NAME_MAX) {
                        PlayerColorNameNum[i] = 0;
                    }

                    /* 相手プレイヤーと同じ色じゃないかどうか */
                    if (PlayerColorNameNum[i] == PlayerColorNameNum[abs(i - 1)]) {
                        PlayerColorNameNum[i]++;

                        if (PlayerChangeColors[PlayerColorNameNum[i]] == COLOR_NAME_MAX) {
                            PlayerColorNameNum[i] = 0;
                        }
                    }

                    /* 色設定 */
                    SetPlayerColor(i, GetColors()[PlayerChangeColors[PlayerColorNameNum[i]]]);
                }
            }
            else {
                InputChangeColor[i] = false;
            }
        }
    }
    else {
        for (int i = 0; i < PLAYER_MAX; i++) {
            if (inport(Key[i])) {
                if (!InputChangeColor[i]) {
                    InputChangeColor[i] = true;
                    PlayerColorNameNum[i]++;

                    /* 範囲外チェック */
                    if (PlayerChangeColors[PlayerColorNameNum[i]] == COLOR_NAME_MAX) {
                        PlayerColorNameNum[i] = 0;
                    }

                    /* 相手プレイヤーと同じ色じゃないかどうか */
                    if (PlayerColorNameNum[i] == PlayerColorNameNum[abs(i - 1)]) {
                        PlayerColorNameNum[i]++;

                        if (PlayerChangeColors[PlayerColorNameNum[i]] == COLOR_NAME_MAX) {
                            PlayerColorNameNum[i] = 0;
                        }
                    }

                    /* 色設定 */
                    SetPlayerColor(i, GetColors()[PlayerChangeColors[PlayerColorNameNum[i]]]);
                }
            }
            else {
                InputChangeColor[i] = false;
            }
        }
    }
}

#pragma endregion

//===================================================
// タイトルシーン描画処理
//===================================================
void WriteTitle(void) {   // 描画したい順に並べる
    WriteDirection();
    WriteExplosion();

    WritePlayer();
    WriteBall();
    
    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);

    /* タイトル描画 */
    WriteTitle_TitleLogo();

    WriteDispRanking();

    SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
    if (IsTitleSelected) {
        WriteTitle_Window({ 0,9 }, 25, 7);

        SetColor(COLOR_TYPE_TEXT, { 200,200,0 });
        if (TitleSelect == TITLE_SELECT_END) {
            SetScreen(18, 11, "ゲームを終了しますか？（アプリが終了します）");
        }
        else {
            SetScreen(18, 11, TitleSelectStr[(int)TitleSelect]);
            SetScreen(33 + strlen(TitleSelectStr[(int)TitleSelect]) / 2, 11, "を始めますか？");
        }
        
        SetScreen(30, 13, "はい");
        SetScreen(45, 13, "いいえ");

        /* 矢印の文字の色 */
        SetColor(COLOR_TYPE_TEXT, GetPlayerColor(SelectedPlayerNum));

        if (SelectNum[PLAYER_MAX] == 0) {
            SetScreen(27, 13, "→");
        }
        else {
            SetScreen(42, 13, "→");
        }

        /* 文字色リセット */
        SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
    }
    else {
        /* タイトル画面：選択肢を描画 */
        for (int i = 0; i < TITLE_SELECT_MAX; i++) {
            /* 選択矢印を描画 */
            if (SelectNum[0] == i && *GetOperationState(0)) {
                SetColor(COLOR_TYPE_TEXT, GetPlayerColor(0));
                SetScreen(40 - 17, 10 + i * 2, "→");

            }
            if (SelectNum[1] == i && *GetOperationState(1)) {
                SetColor(COLOR_TYPE_TEXT, GetPlayerColor(1));
                SetScreen(40 + 14, 10 + i * 2, "←");

            }

            /* 選択肢を描画 */
            SetColor(COLOR_TYPE_TEXT, { 200,200,0 });
            SetScreen(40 - strlen(TitleSelectStr[i]) / 2, 10 + i * 2, TitleSelectStr[i]);

            SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
        }

        SetColor(COLOR_TYPE_TEXT, {100,100,100});
        if (GetConnectGamepadState()) {
            SetScreen(20 - strlen("Xボタンで色を変えるよ") / 2, 22, "Xボタンで色を変えるよ");
            SetScreen(60 - strlen("Yボタンで選択モード") / 2, 22, "Yボタンで選択モード");
        }
        else {
            SetScreen(20 - strlen("Q・Lキーで色を変えるよ") / 2, 22, "Q・Lキーで色を変えるよ");
            SetScreen(60 - strlen("E・Kキーで選択モード") / 2, 22, "E・Kキーで選択モード");
        }
    }

    /* 文字色変更 */
    SetColor(COLOR_TYPE_TEXT, { 200,200,0 });

    /* 文字色リセット */
    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);

    WriteBlock();
}

#pragma region タイトル描画のサブ関数
// ウィンドウを書く
void WriteTitle_Window(VECTOR2 _basePos, int _width, int _height) {
    // _basePosはウィンドウの左上に当たる。
    char wakuStr[128] = "";
    char nakaStr[128] = "";

    for (int i = 0; i < _width; i++) {
        strcat(wakuStr, "■");
        if (i == 0 || i == _width - 1) {
            strcat(nakaStr, "■");
        }
        else {
            strcat(nakaStr, "  ");
        }
       
    }

    for (int i = 0; i < _height; i++) {
        if (i == 0 || i == _height - 1) {
            SetScreen((int)_basePos.x + (SCREEN_SIZE_WIDTH - _width * 2) / 2, _basePos.y + i, wakuStr);
        }
        else {
            SetScreen((int)_basePos.x + (SCREEN_SIZE_WIDTH - _width * 2) / 2, _basePos.y + i, nakaStr);
        }
    }

    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
}

// タイトルロゴを描画
void WriteTitle_TitleLogo(void) {
    SetColor(COLOR_TYPE_BG, { 100,100,100 });
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < strlen(TitleLogo_Syobon[i]); j++) {
            if (TitleLogo_Syobon[i][j] == 'x') {
                SetScreen((int)TitleLogoPosX + j * 2, i + 1, "  ");
            }
        }
        for (int j = 0; j < strlen(TitleLogo_BallButtle[i]); j++) {
            if (TitleLogo_BallButtle[i][j] == 'x') {
                SetScreen((int)TitleLogoPosX2 + j * 2, i + 1, "  ");
            }
        }
    }
    SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
}

#pragma endregion

//===================================================
// タイトルシーン終了処理
//===================================================
void FinalizeTitle(void) {
    FinalizeBlock();
    FinalizePlayer();
    FinalizeBall();
    FinalizeDirection();
}

void CheckPlayerColorName() {
    for (int i = 0; i < PLAYER_MAX; i++) {
        for (int j = 0; j < PLAYER_COLOR_MAX && PlayerChangeColors[j] != COLOR_NAME_MAX; j++) {
            if (CompareColorRGB(GetPlayerColor(i), GetColors()[PlayerChangeColors[j]])) {
                PlayerColorNameNum[i] = j;

                break;
            }
        }
    }
}