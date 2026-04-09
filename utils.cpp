//===================================================
// util.cpp [汎用ユーティリティ制御]
// 
// 作成者：北村美羽　　作成日：2025/02/13
//===================================================
#include"main.h"

#include"utils.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define NUMBER_STRING_SIZE (128)

//===================================================
// 整数型を文字列に
//===================================================
const char* IntToString(int _num,int _padding) {
    char numStr[NUMBER_STRING_SIZE]="";    // 変換した文字列
    int absNum;         // 絶対値
    int digitCnt = 0;   // 桁数
    int index = 0;

    /* 絶対値を取得 */
    absNum = _num;
    if (absNum < 0) {
        absNum *= -1;

        numStr[index] = '-';
        index++;
    }

    /* 整数値の桁数を取得 */
    int tmp = absNum;
    do { // 0の場合でも１回は入るように
        tmp /= 10;
        digitCnt++;
    } while (tmp != 0);

    /* 0埋め */
    if (digitCnt < _padding) {
        digitCnt = _padding;
    }

    /* 整数を1桁ずつ変換 */
    for (int i = 0; i < digitCnt; i++) {
        int digit = absNum;
        for (int j = 0; j < digitCnt - i - 1; j++) {
            digit /= 10;
        }
        if (i > 0) {
            digit %= 10;
        }
        numStr[index] = digit + '0';
        index++;
    }

    /* 終端設定 */
    numStr[index] = '\0';

    return numStr;
}

//===================================================
// 小数点型を文字列に
//===================================================
const char* FloatToString(float _num, int _precision) {
    char numStr[NUMBER_STRING_SIZE]="";    // 変換した文字列
    float absNum;         // 絶対値
    int intPart, fracPart;
    int intDigitCnt = 0, fracDigitCnt = 0;  // 桁数
    int index = 0;

    /* 絶対値を取得 */
    absNum = _num;
    if (absNum < 0) {
        absNum *= -1.0f;

        numStr[index] = '-';
        index++;
    }

    /* 整数部分と少数部分を保存 */
    intPart = (int)absNum;
    float fTmp = (absNum - intPart);
    for (int i = 0; i < _precision; i++) {
        fTmp *= 10.0f;
    }
    fracPart = fTmp + 0.1f;

    /* 整数値の桁数を取得 */
    int tmp = intPart;
    do { // 0の場合でも１回は入るように
        tmp /= 10;
        intDigitCnt++;
    } while (tmp != 0);

    /* 小数値の桁数 */
    fracDigitCnt = _precision;

    /* 整数値を1桁ずつ変換 */
    for (int i = 0; i < intDigitCnt; i++) {
        int digit = intPart;
        for (int j = 0; j < intDigitCnt - i - 1; j++) {
            digit /= 10;
        }
        if (i > 0) {
            digit %= 10;
        }
        numStr[index] = digit + '0';
        index++;
    }

    /* 小数点を入力 */
    numStr[index] = '.';
    index++;

    /* 小数値を1桁ずつ変換 */
    for (int i = 0; i < fracDigitCnt; i++) {
        int digit = fracPart;
        for (int j = 0; j < fracDigitCnt - i - 1; j++) {
            digit /= 10;
        }
        if (i > 0) {
            digit %= 10;
        }
        numStr[index] = digit + '0';
        index++;
    }

    /* 終端を設定 */
    numStr[index] = '\0';

    return numStr;
}

//===================================================
// 数値の文字列を全角文字に変換
//===================================================
const char* IntStringToFullWidth(char _numStr[32]) {
    char fullNumStr[128] = "";

    for (int i = 0; i < strlen(_numStr); i++) {
        switch (_numStr[i])
        {
        case '0':
            strcat(fullNumStr, "０");
            break;
        case '1':
            strcat(fullNumStr, "１");
            break;
        case '2':
            strcat(fullNumStr, "２");
            break;
        case '3':
            strcat(fullNumStr, "３");
            break;
        case '4':
            strcat(fullNumStr, "４");
            break;
        case '5':
            strcat(fullNumStr, "５");
            break;
        case '6':
            strcat(fullNumStr, "６");
            break;
        case '7':
            strcat(fullNumStr, "７");
            break;
        case '8':
            strcat(fullNumStr, "８");
            break;
        case '9':
            strcat(fullNumStr, "９");
            break;
        case '.':
            strcat(fullNumStr, ".");
            break;
        default:
            break;
        }
    }

    return fullNumStr;
}