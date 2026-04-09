//===================================================
// animation.cpp [アニメーション制御]
// 
// 作成者：北村美羽　　作成日：2025/02/05
//===================================================
#include "main.h"
#include "screen.h"

#include"animation.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// スプライト書き込み
//===================================================
void WriteSprite(VECTOR2 _drawPos, SPRITE _sprite) {
    int widths[6];
    int height = 0;

    for (int i = 0; i < 6; i++) {
        widths[i] = strlen(_sprite.data[i]);
        if (widths[i] > 0) {
            height++;
        }
        else {
            break;
        }
    }

    SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);

    for (int i = 0; i < height; i++) {
        int y = height - (i + 1);

        int spaceX = 0;
        for (int j = 0; j < widths[i]; j++) {
            if (_sprite.data[y][j] == ' ') {
                spaceX++;
            }
            else {
                break;
            }
        }

        SetScreen(_drawPos.x + spaceX, _drawPos.y - i, _sprite.data[y] + spaceX, true);
    }
}