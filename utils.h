//===================================================
// utils.h [汎用ユーティリティ]
// 
// 作成者：北村美羽　　作成日：2025/02/13
//===================================================
#ifndef _UTILS_H_    // インクルードガード
#define _UTILS_H_

//===================================================
// プロトタイプ宣言
//===================================================
const char* IntToString(int _num, int _padding = 0);
const char* FloatToString(float _num, int _precision = 2);

const char* IntStringToFullWidth(char _numStr[32]);
#endif