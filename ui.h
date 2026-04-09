//===================================================
// ui.h [UI]
// 
// 作成者：北村美羽　　作成日：2025/02/05
//===================================================
#ifndef _UI_H_    // インクルードガード
#define _UI_H_

#include"screen.h"
#include"player.h"

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeUI(void);
void WriteUI(void);

void SetAddress_PlayerHp(int _n, PLAYER* _pPlayer);
#endif
