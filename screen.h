//===================================================
// screen.h [スクリーン]
// 
// 作成者：北村美羽　　作成日：2025/02/13
//===================================================
#ifndef _SCREEN_H_    // インクルードガード
#define _SCREEN_H_

//===================================================
// マクロ定義
//===================================================
#define SCREEN_SIZE_WIDTH  (80)
#define SCREEN_SIZE_HEIGHT (24)

//===================================================
// 列挙体宣言
//===================================================
enum COLOR_TYPE {
    COLOR_TYPE_TEXT,
    COLOR_TYPE_BG,
};

enum COLOR_NAME {
    COLOR_WHITE=0,
    COLOR_BLACK,

    COLOR_BG,

    COLOR_LIGHT_RED,
    COLOR_LIGHT_MAGENTA,
    COLOR_LIGHT_GREEN,
    COLOR_CYAN,
    COLOR_ORANGE,
    COLOR_PINK,

    COLOR_LIGHT_GRAY,
    COLOR_DARK_RED,
    COLOR_YELLOW,

    COLOR_BLOCK_ORANGE,

    COLOR_FIRE_RED,
    COLOR_FIRE_ORANGE,

    COLOR_NAME_MAX,
};

//===================================================
// 構造体宣言
//===================================================
struct COLOR_RGB {  // 色構造体
    int r;
    int g;
    int b;
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeColors();// 色情報初期化
void ClearScreen();     // 画面クリア
void DrawScreen();      // 画面描画

void SetScreen(int x, int y, const char* str, bool _alphaBg = false);   // スクリーンに文字列をセット
void SetColor(COLOR_TYPE _colorType, COLOR_RGB _color);                 // 色を設定
void SetColorArea(int x, int y, COLOR_TYPE _colorType, COLOR_RGB _color, bool _isFixed = true);

bool CompareColorRGB(COLOR_RGB _aColor, COLOR_RGB _bColor);

COLOR_RGB* GetColors(void); // 色情報配列を取得
COLOR_RGB GetColorGradient(COLOR_RGB _aColor, COLOR_RGB _bColor, float _t); // _tは 0.0f~1.0f

void WriteBackground(VECTOR2 _basePos, VECTOR2 _bgSize, int* _pBgFrame, COLOR_RGB _colors[], VECTOR2 _size);

COLOR_RGB GetColorData(int x, int y, COLOR_TYPE _colorType);

void WriteSpotLight(int _centerPosX);
#endif