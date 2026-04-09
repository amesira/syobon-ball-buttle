//===================================================
// screen.cpp [スクリーン制御]
// 
// 作成者：北村美羽　　作成日：2025/02/13
//===================================================
#include"main.h"
#include"utils.h"

#include"screen.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define RGB_MAX (255)

#define DRAW_BUFFER_WIDTH (SCREEN_SIZE_WIDTH * 24)

//===================================================
// プロトタイプ宣言
//===================================================
void PrepareDrawScreen();

void CastColorRGB(COLOR_RGB* _pColor);


const char* GetColorCommand(COLOR_TYPE _colorType, COLOR_RGB _color);

//===================================================
// グローバル宣言
//===================================================
char DrawData[SCREEN_SIZE_HEIGHT][DRAW_BUFFER_WIDTH];

char ScreenData[SCREEN_SIZE_HEIGHT][SCREEN_SIZE_WIDTH + 20];
COLOR_RGB TextColorData[SCREEN_SIZE_HEIGHT][SCREEN_SIZE_WIDTH + 20];
COLOR_RGB BgColorData[SCREEN_SIZE_HEIGHT][SCREEN_SIZE_WIDTH + 20];

bool BgColorDataFixed[SCREEN_SIZE_HEIGHT][SCREEN_SIZE_WIDTH + 20];

COLOR_RGB TextColor;
COLOR_RGB BgColor;

COLOR_RGB Colors[COLOR_NAME_MAX];

#pragma region スクリーン描画基本関数
//===================================================
// 色の初期設定
//===================================================
void InitializeColors() {
    Colors[COLOR_WHITE] = { 255,255,255 };
    Colors[COLOR_BLACK] = { 0,0,0 };

    Colors[COLOR_LIGHT_MAGENTA] = { 240,30,100 };
    Colors[COLOR_LIGHT_GREEN] = { 30,240,30 };
    Colors[COLOR_LIGHT_RED] = { 200,0,0 };
    Colors[COLOR_CYAN] = { 0,200,200 };
    Colors[COLOR_ORANGE] = { 200,170,0 };
    Colors[COLOR_PINK] = {200,100,200};

    Colors[COLOR_LIGHT_GRAY] = { 50,50,50 };
    Colors[COLOR_DARK_RED] = { 170,20,20 };
    Colors[COLOR_YELLOW] = { 170,170,0 };

    Colors[COLOR_BLOCK_ORANGE] = { 190,90,0 };

    Colors[COLOR_FIRE_RED] = { 250,100,0 };
    Colors[COLOR_FIRE_ORANGE] = { 250,160,0 };

    /* 背景色 */
    Colors[COLOR_BG] = { 10,10,10 };
}

//===================================================
// スクリーン初期化
//===================================================
void ClearScreen() {
    for (int i = 0; i < SCREEN_SIZE_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_SIZE_WIDTH; j++) {
            /* スクリーンデータ初期化 */
            ScreenData[i][j] = ' ';

            /* 文字色データ初期化 */
            TextColorData[i][j] = Colors[COLOR_WHITE];

            /* 背景色データ初期化 */
            BgColorData[i][j] = Colors[COLOR_BG];

            BgColorDataFixed[i][j] = false;
        }

        for (int j = 0; j < DRAW_BUFFER_WIDTH; j++) {
            /* 描画データ初期化 */
            DrawData[i][j] = ' ';
        }
    }

    /* 文字色初期化 */
    TextColor = Colors[COLOR_WHITE];

    /* 背景色初期化 */
    BgColor = Colors[COLOR_BG];
}

//===================================================
// スクリーン描画
//===================================================
void DrawScreen() {
    /* スクリーン描画準備 */
    PrepareDrawScreen();

    for (int i = 0; i < SCREEN_SIZE_HEIGHT; i++) {
        /* 終端設定 */
        DrawData[i][DRAW_BUFFER_WIDTH - 1] = '\0';

        /* 描画 */
        gotoxy(1, i + 1);
        std::cout << DrawData[i];
    }
}

// スクリーン描画準備
void PrepareDrawScreen() {
    COLOR_RGB textColor = { -1,-1,-1 };
    COLOR_RGB bgColor = { -1,-1,-1 };
    int colorCommandLen = 0;
    bool isChangeColor;

    for (int i = 0; i < SCREEN_SIZE_HEIGHT; i++) {
        colorCommandLen = 0;

        /* スクリーンデータの終端設定 */
        //ScreenData[i][SCREEN_SIZE_WIDTH - 1] = '\0';

        for (int j = 0; j < SCREEN_SIZE_WIDTH; j++) {
            isChangeColor = false;

            /* 文字列の一番最初なら必ず文字列コピーを行う */
            if (j == 0) {
                isChangeColor = true;
            }

            /* 文字色設定のコマンド */
            if (!CompareColorRGB(textColor, TextColorData[i][j])) {
                textColor.r = TextColorData[i][j].r;
                textColor.g = TextColorData[i][j].g;
                textColor.b = TextColorData[i][j].b;

                isChangeColor = true;

                /* 文字色設定コマンドを取得 */
                char textColorCommand[256] = "";
                strcpy(textColorCommand, GetColorCommand(COLOR_TYPE_TEXT, textColor));

                /* 異常値チェック */
                if (j + colorCommandLen - 1 > 0 && j + colorCommandLen - 1 < DRAW_BUFFER_WIDTH) {
                    if (DrawData[i][j + colorCommandLen - 1] < 0) {
                        // エスケープシーケンスの実行エラーを防ぐためのバッファ
                        strcpy(DrawData[i] + j + colorCommandLen, " \b");
                        colorCommandLen += strlen(" \b");
                    }
                }

                /* 描画データにコピー */
                strcpy(DrawData[i] + j + colorCommandLen, textColorCommand);

                /* コマンド文字数を更新 */
                colorCommandLen += strlen(textColorCommand);
            }

            /* 背景色設定のコマンド */
            if (!CompareColorRGB(bgColor, BgColorData[i][j])) {
                bgColor.r = BgColorData[i][j].r;
                bgColor.g = BgColorData[i][j].g;
                bgColor.b = BgColorData[i][j].b;

                isChangeColor = true;

                /* 文字色設定コマンドを取得 */
                char bgColorCommand[256] = "";
                strcpy(bgColorCommand, GetColorCommand(COLOR_TYPE_BG, bgColor));

                /* 異常値チェック */
                if (j + colorCommandLen - 1 > 0 && j + colorCommandLen - 1 < DRAW_BUFFER_WIDTH) {
                    if (DrawData[i][j + colorCommandLen - 1] < 0) {
                        // エスケープシーケンスの実行エラーを防ぐためのバッファ
                        strcpy(DrawData[i] + j + colorCommandLen, " \b");
                        colorCommandLen += strlen(" \b");
                    }
                }

                /* 描画データにコピー */
                strcpy(DrawData[i] + j + colorCommandLen, bgColorCommand);

                /* コマンド文字数を更新 */
                colorCommandLen += strlen(bgColorCommand);
                //std::cout << "b";
            }

            /* 文字列をコピー */
            if (isChangeColor) {
                strcpy(DrawData[i] + j + colorCommandLen, ScreenData[i] + j);
                if (colorCommandLen > 0) {
                    //std::cout << "a";
                }
            }
        }

        /* 描画データの終端設定 */
        if (SCREEN_SIZE_WIDTH - 1 + colorCommandLen < DRAW_BUFFER_WIDTH) {
            DrawData[i][SCREEN_SIZE_WIDTH - 1 + colorCommandLen] = '\0';
            //std::cout << "c";
        }
        else {
            DrawData[i][DRAW_BUFFER_WIDTH - 1] = '\0';
        }
    }
}

//===================================================
// エスケープシーケンスの色変更コマンドを取得
//===================================================
const char* GetColorCommand(COLOR_TYPE _colorType, COLOR_RGB _color) {
    static char textCommand[256] = "";
    static char bgCommand[256] = "";

    /* 文字か背景かのセット */
    switch (_colorType) {
    case COLOR_TYPE_TEXT:
        strcpy(textCommand, "\x1b[38;2;");

        /* RGB値のセット */
        strcat(textCommand, IntToString(_color.r));
        strcat(textCommand, ";");

        strcat(textCommand, IntToString(_color.g));
        strcat(textCommand, ";");

        strcat(textCommand, IntToString(_color.b));
        strcat(textCommand, "m");

        return textCommand;
    case COLOR_TYPE_BG:
        strcpy(bgCommand, "\x1b[48;2;");

        /* RGB値のセット */
        strcat(bgCommand, IntToString(_color.r));
        strcat(bgCommand, ";");

        strcat(bgCommand, IntToString(_color.g));
        strcat(bgCommand, ";");

        strcat(bgCommand, IntToString(_color.b));
        strcat(bgCommand, "m");

        return bgCommand;
    }

    return NULL;
}
#pragma endregion

#pragma region スクリーン設定関数
//===================================================
// スクリーンに文字列をセット
//===================================================
void SetScreen(int x, int y, const char* str, bool _alphaBg) {
    char strTmp[SCREEN_SIZE_WIDTH * 2];
    char endTmp;
    int startPosX = x;

    /* スクリーン範囲外チェック */
    if (x >= SCREEN_SIZE_WIDTH) {
        return;
    }
    if (y < 0 || y >= SCREEN_SIZE_HEIGHT) {
        return;
    }

    /* xが0未満の時の範囲外処理 */
    int xSpace = 0;
    if (x < 0) {
        xSpace = abs(x);
        startPosX = 0;
    }

    if (strlen(str) <= xSpace) {
        return;
    }

    /* 文字列をスクリーンからはみ出ないようにする */
    strcpy(strTmp, str + xSpace);
    if (startPosX + strlen(strTmp) >= SCREEN_SIZE_WIDTH) {
        strTmp[(SCREEN_SIZE_WIDTH - x) - 1] = '\0';
    }

    /* 文字列をスクリーンデータにコピー */
    endTmp = ScreenData[y][startPosX + strlen(strTmp)]; // コピーする際\0が入る位置を保存
    strcpy(ScreenData[y] + startPosX, strTmp);
    ScreenData[y][startPosX + strlen(strTmp)] = endTmp; // \0が入った位置にendTmpを上書き

    /* 色データを設定 */
    for (int i = 0; i < strlen(strTmp); i++) {
        TextColorData[y][startPosX + i] = TextColor;
        if (!_alphaBg || (_alphaBg && !BgColorDataFixed[y][startPosX + i])) {
            BgColorData[y][startPosX + i] = BgColor;

            if (!_alphaBg) { // 透明ではない場合は、背景色を固定する
                BgColorDataFixed[y][startPosX] = true;
            }
        }
    }
}

//===================================================
// 色を設定
//===================================================
void SetColor(COLOR_TYPE _colorType, COLOR_RGB _color) {
    COLOR_RGB setColor = _color;
    CastColorRGB(&setColor);

    switch (_colorType) {
    case COLOR_TYPE_TEXT:
        TextColor = setColor;
        break;
    case COLOR_TYPE_BG:
        BgColor = setColor;
        break;
    }
}

//===================================================
// 色範囲を設定
//===================================================
void SetColorArea(int x, int y, COLOR_TYPE _colorType, COLOR_RGB _color,bool _isFixed) {
    /* スクリーン範囲外チェック */
    if (y < 0 || y >= SCREEN_SIZE_HEIGHT || x < 0 || x >= SCREEN_SIZE_WIDTH) {
        return;
    }

    /* 色情報配列にセット */
    switch (_colorType) {
    case COLOR_TYPE_TEXT:
        TextColorData[y][x] = _color;
        break;
    case COLOR_TYPE_BG:
        BgColorData[y][x] = _color;
        BgColorDataFixed[y][x] = _isFixed;
        break;
    }
}
#pragma endregion

#pragma region RGB値の汎用関数
//===================================================
// RGB値をキャスト
//===================================================
void CastColorRGB(COLOR_RGB* _pColor) {
    /* R値のキャスト */
    if (_pColor->r > RGB_MAX) {
        _pColor->r = RGB_MAX;
    }
    else if (_pColor->r < 0) {
        _pColor->r = 0;
    }

    /* G値のキャスト */
    if (_pColor->g > RGB_MAX) {
        _pColor->g = RGB_MAX;
    }
    else if (_pColor->g < 0) {
        _pColor->g = 0;
    }

    /* B値のキャスト */
    if (_pColor->b > RGB_MAX) {
        _pColor->b = RGB_MAX;
    }
    else if (_pColor->b < 0) {
        _pColor->b = 0;
    }
}

//===================================================
// RGB値が一致するか
//===================================================
bool CompareColorRGB(COLOR_RGB _aColor, COLOR_RGB _bColor) {
    if (_aColor.r == _bColor.r && _aColor.g == _bColor.g && _aColor.b == _bColor.b) {
        return true;
    }
    return false;
}

//===================================================
// 2色のグラデーションカラーを取得
//===================================================
COLOR_RGB GetColorGradient(COLOR_RGB _aColor, COLOR_RGB _bColor, float _t) {
    COLOR_RGB color = _aColor;

    color.r = _aColor.r - (_aColor.r - _bColor.r) * _t;
    color.g = _aColor.g - (_aColor.g - _bColor.g) * _t;
    color.b = _aColor.b - (_aColor.b - _bColor.b) * _t;
    CastColorRGB(&color);

    return color;
}
#pragma endregion

//===================================================
// Colorsを取得
//===================================================
COLOR_RGB* GetColors(void) {
    return Colors;
}

void WriteBackground(VECTOR2 _basePos,VECTOR2 _bgSize, int* _pBgFrame,COLOR_RGB _colors[],VECTOR2 _size) {
    int colorMax = 2;
    *_pBgFrame %= (int)_size.x * (int)_size.y * colorMax;

    for (int y = 0; y < _bgSize.y; y++) {
        for (int x = 0; x < _bgSize.x; x++) {

            bool setColorFlag = false;
            for (int i = 0; i < colorMax; i++) {
                int dx = x + *_pBgFrame % ((int)_size.x * colorMax);
                int dy = y + *_pBgFrame % ((int)_size.y * colorMax);

                if (dx % ((int)_size.x * colorMax) < (int)_size.x * (i + 1)) {
                    setColorFlag = !setColorFlag;
                }

                if (dy % ((int)_size.y * colorMax) < (int)_size.y * (i + 1)) {
                    setColorFlag = !setColorFlag;
                }

                if (setColorFlag) {
                    SetColorArea(x + _basePos.x, y + _basePos.y, COLOR_TYPE_BG, _colors[1], false);
                    break;
                }
                else {
                    SetColorArea(x + _basePos.x, y + _basePos.y, COLOR_TYPE_BG, _colors[0], false);
                }
            }
        }
    }
}

COLOR_RGB GetColorData(int x, int y, COLOR_TYPE _colorType) {
    /* スクリーン範囲外チェック */
    if (y < 0 || y >= SCREEN_SIZE_HEIGHT || x < 0 || x >= SCREEN_SIZE_WIDTH) {
        return {0,0,0};
    }

    /* 色情報配列にセット */
    switch (_colorType) {
    case COLOR_TYPE_TEXT:
        return TextColorData[y][x];
    case COLOR_TYPE_BG:
        return BgColorData[y][x];
    }
}

void WriteSpotLight(int _centerPosX) {
    int width = 12;
    for (int i = 0; i < SCREEN_SIZE_HEIGHT; i++) {
        if (i % 4 < 2) {
            width += 2;
        }

        for (int j = 0; j < width; j++) {
            SetColorArea(_centerPosX - width / 2 + j, i, COLOR_TYPE_BG, GetColorGradient(GetColors()[COLOR_YELLOW],
                GetColorData(_centerPosX - width / 2 + j, i, COLOR_TYPE_BG), 0.6f),false);
        }
    }
}