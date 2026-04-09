//===================================================
// title.h [タイトルシーン]
// 
// 作成者：北村美羽　　作成日：2025/01/22
//===================================================
#ifndef _TITLE_H_    // インクルードガード
#define _TITLE_H_

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeTitle(void);  // タイトルシーン初期化
void UpdateTitle(void);      // タイトルシーン更新処理
void WriteTitle(void);        // タイトルシーン書き込み処理
void FinalizeTitle(void);    // タイトルシーン終了処理

void UpdateTitle_TitleLogo(void);
void WriteTitle_TitleLogo(void);

void WriteTitle_Window(VECTOR2 _basePos, int _width, int _height);

#endif