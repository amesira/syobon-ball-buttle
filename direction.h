//===================================================
// direction.h [演出]
// 
// 作成者：北村美羽　　作成日：2025/02/18
//===================================================
#ifndef _DIRECTION_H_    // インクルードガード
#define _DIRECTION_H_

//===================================================
// マクロ定義
//===================================================
#define DIRECTION_MAX (10)

//===================================================
// 列挙体宣言
//===================================================
enum DIRECTION_TYPE {
    DIRECTION_TYPE_SHOOTDOWN,
    DIRECTION_TYPE_SP_HOT,
    DIRECTION_TYPE_SP_READY,
};

//===================================================
// 構造体宣言
//===================================================
struct DIRECTION {
    bool isUse;

    VECTOR2 basePos;
    DIRECTION_TYPE type;
    COLOR_RGB aColor, bColor;
    int length;

    int frameCnt;        // セットしてからのフレームカウント
    int displayCnt;      // 表示時間
    bool isFixedDisplay; // 表示している

    bool isFixedLooks;
    char directionLooks[32];

    int effectSpawn;     // エフェクト生成間隔
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeDirection();
void UpdateDirection();
void WriteDirection();
void FinalizeDirection(void);

DIRECTION* GetDirection();
int SetDirection(VECTOR2 _basePos, DIRECTION_TYPE _type, int _length = 9);
#endif