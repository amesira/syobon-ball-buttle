//===================================================
// ui.cpp [UI制御]
// 
// 作成者：北村美羽　　作成日：2025/02/10
//===================================================
#include"main.h"
#include"utils.h"
#include"screen.h"

#include"game.h"

#include"player.h"

#include"manager.h"

#include"ui.h"

#include"kakasi.h"

#define CONIOEX
#include"conioex.h"

#define UI_BG_MOVE_SPAWN (10)

//===================================================
// グローバル変数
//===================================================
PLAYER* pPlayer[2] = { NULL,NULL };

float PointBarPos;   // 現在のレート
float TargetPointBarPos;
float RateOfChange;

int UiBgFrame;
int UiBgNumber;

//===================================================
// UI初期化処理
//===================================================
void InitializeUI(void) {
    PointBarPos = 0.5f;
    //OldPointRate = PointRate;
    TargetPointBarPos = PointBarPos;

    UiBgFrame = UI_BG_MOVE_SPAWN;
    UiBgNumber = 0;
}

//===================================================
// UI書き込み処理
//===================================================
void WriteUI(void) {
    COLOR_RGB* pColors = GetColors();

    // 点差でUIの幅を変更する
    float targetPointRate = 0.5 - (float)(pPlayer[1]->point - pPlayer[0]->point) * 0.1f;;

    /* 変わっていたら、前のポイント割合を保存 */
    if (abs(targetPointRate - TargetPointBarPos) > 0.02f) {
        TargetPointBarPos = targetPointRate;

        RateOfChange = (TargetPointBarPos - PointBarPos) / 15.0f;
    }

    /* 目標値に向けてバーを動かす */
    if (abs(targetPointRate - PointBarPos) > 0.02f) { // 目標と差がある
        PointBarPos += RateOfChange;
    }

    /* 幅を設定 */
    int uiWidth[PLAYER_MAX] = { 0,0 };
    if (abs(PointBarPos - 0.5f) < 0.02f || (pPlayer[0]->point == 0 && pPlayer[1]->point == 0)) {
        // バーが真ん中
        uiWidth[0] = 40;
    }
    else {
        uiWidth[0] = (int)((float)(SCREEN_SIZE_WIDTH - 48) * PointBarPos) + 24;
    }

    /* 上限設定 */
    if (uiWidth[0] < 24) {
        uiWidth[0] = 24;
    }
    if (uiWidth[0] > SCREEN_SIZE_WIDTH - 24) {
        uiWidth[0] = SCREEN_SIZE_WIDTH - 24;
    }

    uiWidth[1] = SCREEN_SIZE_WIDTH - uiWidth[0];
    
    /* 背景番号の更新 */
    UiBgFrame--;
    if (UiBgFrame <= 0) {
        UiBgFrame = UI_BG_MOVE_SPAWN;
        UiBgNumber++;
    }

    for (int n = 0; n < PLAYER_MAX; n++) {
        if (GetPlayer()[n].isUse) {
            char lineStr[128] = "";
            char pointStr[32];
            char pointStrFull[64];
            int spPos[2] = { 1,76 };
            COLOR_RGB bgColors[2] = { GetColorGradient(GetPlayerColor(n),GetColors()[COLOR_BG],0.9f),
            GetColorGradient(GetPlayerColor(n),GetColors()[COLOR_BG],0.95f) };

            /* 必要な文字列を取得 */
            for (int i = 0; i < uiWidth[n]; i++) {
                strcat(lineStr, "=");
            }
            strcpy(pointStr, IntToString(pPlayer[n]->point));
            strcpy(pointStrFull, IntStringToFullWidth(pointStr));

            /* 色変え */
            SetColor(COLOR_TYPE_TEXT, GetPlayerColor(n));
            SetColor(COLOR_TYPE_BG, GetColorGradient(GetPlayerColor(n), GetColors()[COLOR_BG], 0.95f));

            if (GetGameNumber() == PLAYER_MAX) {
                /* バーの描画 */
                SetScreen(uiWidth[0] - 1 + n, 1, "|", true);
                SetScreen(uiWidth[0] - 1 + n, 2, "|", true);

                switch (n) {
                case 0: // プレイヤー0のＵＩ
                    WriteBackground({ 0.0f,0.0f }, { (float)uiWidth[0],4.0f }, &UiBgNumber, bgColors, { 4.0f,2.0f });

                    SetScreen(0, 0, lineStr, true); // ライン
                    SetScreen(0, 3, lineStr, true);

                    SetScreen(uiWidth[0] - strlen("(;`・ω・)０００") - 1, 1, " ∧, , ∧"); // キャラ
                    SetScreen(uiWidth[0] - strlen("(;`・ω・)０００") - 1, 2, "(;`・ω・)");

                    SetScreen(uiWidth[0] - strlen(pointStrFull) - 1, 2, pointStrFull); // ポイント
                    break;
                case 1: // プレイヤー1のＵＩ
                    WriteBackground({ (float)uiWidth[0],0.0f }, { (float)uiWidth[1],4.0f }, &UiBgNumber, bgColors, { 4.0f,2.0f });

                    SetScreen(uiWidth[0], 0, lineStr, true);
                    SetScreen(uiWidth[0], 3, lineStr, true);

                    SetScreen(uiWidth[0] + strlen("０００") + 1, 1, " ∧ , ,∧");
                    SetScreen(uiWidth[0] + strlen("０００") + 1, 2, "(・ω・`;)");

                    SetScreen(uiWidth[0] + 1, 2, pointStrFull);
                    break;
                }
            }

            /* SPポイントのUI */
            SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
            for (int i = 0; i < SP_RATE_MAX; i++) {
                if (i < pPlayer[n]->spPoint) {
                    SetScreen(spPos[n], 22 - i, "■");
                    SetScreen(spPos[abs(n - 1)], 5 + i, "■");
                }
                else {
                    SetScreen(spPos[n], 22 - i, "□");
                    SetScreen(spPos[abs(n - 1)], 5 + i, "□");
                }
            }
        }
    }

    /* SPの文字 */
    SetColor(COLOR_TYPE_TEXT, { 200,200,200 });
    SetScreen(1, 13, "SP",true);
    SetScreen(76, 13, "SP",true);

    /* タイマー表示 */
    char limitCntStr[32];
    char limitCntStrFull[64];

    strcpy(limitCntStr, IntToString(GetLimitCnt(), 2));
    strcpy(limitCntStrFull, IntStringToFullWidth(limitCntStr));

    SetColor(COLOR_TYPE_TEXT, { 250,250,250 });
    SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);
    SetScreen(38, 0, limitCntStrFull);

    if (GetGameNumber() <PLAYER_MAX) {
        SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_YELLOW]);
        SetScreen(22, 7, "壊したかかしの数：");
        WriteManager_Number({ 45.0f,6.0f }, GetKakasiScore() / 10, GetColorGradient(GetPlayerColor(GetGameNumber()), GetColors()[COLOR_BG], 0.5f));
        WriteManager_Number({ 53.0f,6.0f }, GetKakasiScore() % 10, GetColorGradient(GetPlayerColor(GetGameNumber()), GetColors()[COLOR_BG], 0.5f));
        SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
    }
}

//===================================================
// プレイヤーのアドレスをセット
//===================================================
void SetAddress_PlayerHp(int _n,PLAYER* _pPlayer) {
    pPlayer[_n] = _pPlayer;
}