//===================================================
// collision.h [当たり判定]
// 
// 作成者：北村美羽　　作成日：2024/12/18
//===================================================
#ifndef _COLLISION_H_    // インクルードガード
#define _COLLISION_H_

//===================================================
// 列挙体
//===================================================
enum DIRECT{
    DIRECT_NONE=0,
    DIRECT_RIGHT,   // 右方向
    DIRECT_LEFT,    // 左方向
    DIRECT_DOWN,    // 下方向
    DIRECT_UP,      // 上方向
    DIRECT_MAX,
};

//===================================================
// 構造体宣言
//===================================================
struct BOUNDS {     // 整数型{ top, bottom, left, right}
    int top;
    int bottom;
    int left;
    int right;
};

struct COLLIDER {   // コライダー構造体
    VECTOR2 anchor; // アンカーの位置（Transformから考えて）
    VECTOR2 size;   // コライダーの大きさ
};

//===================================================
// プロトタイプ宣言
//===================================================
int GetCollisionDirection(TRANSFORM _aTransform, TRANSFORM _bTransform, COLLIDER _aCollider, COLLIDER _bCollider);
bool CheckBoxCollider3(TRANSFORM _aTransform, TRANSFORM _bTransform, COLLIDER _aCollider, COLLIDER _bCollider, int _direct);
#endif