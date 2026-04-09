//===================================================
// scene.h [シーン]
// 
// 作成者：北村美羽　　作成日：2025/02/19
//===================================================
#ifndef _SCENE_H_    // インクルードガード
#define _SCENE_H_

#include"main.h"
#include"screen.h"

//===================================================
// マクロ定義
//===================================================
#define LOADING_SCENE_FRAME (180)

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeSceneMovement();
void UpdateSceneMovement();
void WriteSceneMovement();

void SetSceneMovement(SCENE _scene);

#endif