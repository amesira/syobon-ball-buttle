//===================================================
// collision.cpp [当たり判定管理]
// 
// 作成者：北村美羽　　作成日：2024/12/18
//===================================================
#include"main.h"

#include"collision.h"

//===================================================
// 衝突方向を取得
// 引数：
//  1,オブジェクトAのTransform（pos,OldPos,size）
//  2,オブジェクトBのTransform（pos,OldPos,size）
// 返り値：
//  (int)衝突方向
//  -1 ... 当たってない
//===================================================
int GetCollisionDirection(TRANSFORM _aTransform, TRANSFORM _bTransform, COLLIDER _aCollider, COLLIDER _bCollider) {
    if (CheckBoxCollider3(_aTransform, _bTransform, _aCollider, _bCollider, DIRECT_NONE))return (int)DIRECT_NONE;

    if (CheckBoxCollider3(_aTransform, _bTransform,_aCollider,_bCollider, DIRECT_UP))return (int)DIRECT_UP;
    if (CheckBoxCollider3(_aTransform, _bTransform,_aCollider,_bCollider, DIRECT_DOWN))return (int)DIRECT_DOWN;
    if (CheckBoxCollider3(_aTransform, _bTransform,_aCollider,_bCollider, DIRECT_LEFT))return (int)DIRECT_LEFT;
    if (CheckBoxCollider3(_aTransform, _bTransform,_aCollider,_bCollider, DIRECT_RIGHT))return (int)DIRECT_RIGHT;

    return -1;
}

//===================================================
// 通過を考慮した当たり判定（BB）
// 引数：
//  1,オブジェクトAのTransform（pos,OldPos,size）
//  2,オブジェクトBのTransform（pos,OldPos,size）
//  3,通過方向（DIRECT_NONE）
// 返り値：
//  true  … 当たった
//  false … 当たっていない
//===================================================
bool CheckBoxCollider3(TRANSFORM _aTransform, TRANSFORM _bTransform, COLLIDER _aCollider, COLLIDER _bCollider, int _direct) {
    /* BBに必要な変数を整理 */
    BOUNDS aBounds = { _aTransform.pos.y + _aCollider.anchor.y - (_aCollider.size.y - 1),_aTransform.pos.y + _aCollider.anchor.y,
        _aTransform.pos.x + _aCollider.anchor.x,_aTransform.pos.x + _aCollider.anchor.x + (_aCollider.size.x - 1) };

    BOUNDS bBounds = { _bTransform.pos.y + _bCollider.anchor.y - (_bCollider.size.y - 1),_bTransform.pos.y + _bCollider.anchor.y,
        _bTransform.pos.x + _bCollider.anchor.x,_bTransform.pos.x + _bCollider.anchor.x + (_bCollider.size.x - 1) };

    BOUNDS aOldBounds = { _aTransform.oldPos.y + _aCollider.anchor.y - (_aCollider.size.y - 1),_aTransform.oldPos.y + _aCollider.anchor.y,
        _aTransform.oldPos.x + _aCollider.anchor.x,_aTransform.oldPos.x + _aCollider.anchor.x + (_aCollider.size.x - 1) };

    switch (_direct) {
    case DIRECT_NONE:   // シンプルな当たり判定
        if (aBounds.right >= bBounds.left &&
            aBounds.bottom >= bBounds.top &&
            aBounds.left <= bBounds.right &&
            aBounds.top <= bBounds.bottom) {

            return true;
        }

        return false;
        break;
    case DIRECT_RIGHT:  // 当たり判定：左から右
        if ((aBounds.bottom >= bBounds.top && aBounds.top <= bBounds.bottom) &&     // ①当たる範囲内かどうか（top,bottomの確認）
            (aOldBounds.right <= bBounds.left && bBounds.left <= aBounds.right)) {   // ②通過したかどうか（左から右に）

            return true;
        }

        return false;
        break;
    case DIRECT_LEFT:   // 当たり判定：右から左
        if ((aBounds.bottom >= bBounds.top && aBounds.top <= bBounds.bottom) &&     // ①当たる範囲内かどうか（top,bottomの確認）
            (aOldBounds.right >= bBounds.left && bBounds.left >= aBounds.right)) {   // ②通過したかどうか（右から左に）

            return true;
        }

        return false;
        break;
    case DIRECT_DOWN:   // 当たり判定：上から下
        if ((aBounds.right >= bBounds.left && aBounds.left <= bBounds.right) &&     // ①当たる範囲内かどうか（right.leftの確認）
            (aOldBounds.bottom <= bBounds.top && bBounds.top <= aBounds.bottom)) {   // ②通過したかどうか（上から下に）

            return true;
        }

        return false;
        break;
    case DIRECT_UP:     // 当たり判定：下から上
        if ((aBounds.right >= bBounds.left && aBounds.left <= bBounds.right) &&     // ①当たる範囲内かどうか（right.leftの確認）
            (aOldBounds.top >= bBounds.bottom && bBounds.bottom >= aBounds.top)) {   // ②通過したかどうか（下から上に）

            return true;
        }

        return false;
        break;
    }

    return false;
}