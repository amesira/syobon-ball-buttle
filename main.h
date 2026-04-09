//===================================================
// main.h [メイン]
// 
// 作成者：北村美羽　　作成日：2024/12/11
//===================================================
#ifndef _MAIN_H_    // インクルードガード
#define _MAIN_H_

//===================================================
// マクロ定義
//===================================================
#define WALL_EDGE_LEFT  (4.0f)
#define WALL_EDGE_RIGHT (75.0f)
#define WALL_EDGE_UP    (1.0f)
#define WALL_EDGE_DOWN  (25.0f)

#define JOYSTICK_POS_MIN (0)
#define JOYSTICK_POS_MAX (65535)
#define JOYSTICK_BTNS_A (1)
#define JOYSTICK_BTNS_B (2)
#define JOYSTICK_BTNS_X (4)
#define JOYSTICK_BTNS_Y (8)

//===================================================
// 列挙体宣言
//===================================================
enum SCENE {
    SCENE_TITLE = 0,
    SCENE_GAME,
    SCENE_RESULT,

    SCENE_TEST,
};

//===================================================
// 構造体宣言
//===================================================
struct VECTOR2 {    // 2次元座標(x,y)
    float x;
    float y;
};

struct TRANSFORM {
    VECTOR2 pos;
    VECTOR2 oldPos;

    VECTOR2 size;
};

//===================================================
// プロトタイプ宣言
//===================================================
void SetScene(SCENE _s);    // シーン切り替え関数
void GameEnd(void);
bool GetConnectGamepadState(void); // ゲームパッドの接続状況を取得

//===================================================
// インクルード
//===================================================
#include <iostream>

#endif