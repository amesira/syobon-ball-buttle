//===================================================
// manager.h [マネージャー]
// 
// 作成者：北村美羽　　作成日：2025/02/18
//===================================================
#ifndef _MANAGER_H_    // インクルードガード
#define _MANAGER_H_

#include"main.h"
#include"screen.h"

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeManager();
void UpdateManager();
void WriteManager();

int GetLimitCnt();
void GenerateBall();
void WriteManager_Number(VECTOR2 _center, int _num, COLOR_RGB _color);

#endif