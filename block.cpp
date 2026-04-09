//===================================================
// block.cpp [ブロック制御]
// 
// 作成者：北村美羽　　作成日：2025/01/15
//===================================================
#include"main.h"
#include"screen.h"

#include"block.h"
#include"collision.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// グローバル変数
//===================================================
BLOCK Block[MAX_BLOCK];     // ブロックの実体

#pragma region ブロック基本関数
//===================================================
// ブロック初期化
//===================================================
void InitializeBlock(void) {
    for (int i = 0; i < MAX_BLOCK; i++) {
        Block[i].transform.pos.x = Block[i].transform.pos.y = 0.0f; // 座標の初期化
        Block[i].transform.oldPos = Block[i].transform.pos;         // 過去座標にコピー
        Block[i].transform.size = { 0.0f,0.0f };                    // サイズの初期化
        Block[i].collider.anchor = { 0.0f,0.0f };
        Block[i].collider.size = Block[i].transform.size;
        Block[i].vel.x = Block[i].vel.y = 0.0f; // 速度の初期化
        Block[i].revFrame = 0;
        Block[i].cntFrame = 0;
        Block[i].isUse = false;                 // 未使用

        Block[i].type = BLOCK_TYPE_PLATFORM;
    }
}

//===================================================
// ブロック更新処理
//===================================================
void UpdateBlock(void) {
    for (int i = 0; i < MAX_BLOCK; i++) {
        /* 使用中のブロックのみ更新 */
        if (Block[i].isUse) {
            /* 1フレーム前の座標を格納 */
            Block[i].transform.oldPos = Block[i].transform.pos;

            /* ブロックの移動 */
            Block[i].transform.pos.x += Block[i].vel.x;
            Block[i].transform.pos.y += Block[i].vel.y;

            /* 横反転処理 */
            Block[i].cntFrame++;
            if (Block[i].type == BLOCK_TYPE_RESPAWN) {
                if (Block[i].transform.pos.y >= 9.0f) {
                    Block[i].transform.pos.y = 9.0f;
                }
                if (Block[i].cntFrame >= Block[i].revFrame + 180) {
                    Block[i].isUse = false;
                }
            }
            else {
                if (Block[i].cntFrame >= Block[i].revFrame) {
                    Block[i].vel.x *= -1;
                    Block[i].cntFrame = 0;
                }
            }
        }
    }
}

//===================================================
// ブロック描画処理
//===================================================
void WriteBlock(void) {
    COLOR_RGB* pColors = GetColors();

    for (int i = 0; i < MAX_BLOCK; i++) {
        if (Block[i].isUse) {    // 使用中のブロックのみ描画
            /* 背景色を元に戻す */
            SetColor(COLOR_TYPE_BG, pColors[COLOR_BG]);

            /* ブロックの色変え */
            switch (Block[i].type) {
            case BLOCK_TYPE_WALL:
                SetColor(COLOR_TYPE_BG, { 200,100,20 });
                break;
            case BLOCK_TYPE_FLOOR:
                SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_BLOCK_ORANGE]);
                SetColor(COLOR_TYPE_BG, { 30,30,30 });
                break;
            case BLOCK_TYPE_PLATFORM:
                SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_BLOCK_ORANGE]);
                SetColor(COLOR_TYPE_BG, { 30,30,30 });
                break;
            case BLOCK_TYPE_RESPAWN:
                SetColor(COLOR_TYPE_TEXT, { 0,90,190 });
                SetColor(COLOR_TYPE_BG, { 30,30,30 });
                break;
            }

            /* ブロック実体の描画 */
            for (int r = 0; r < Block[i].transform.size.y; r++) {
                char buff[128] = "";
                for (int j = 0; j < Block[i].transform.size.x / 2; j++) {
                    switch (Block[i].type) {
                    case BLOCK_TYPE_WALL:
                        strcat(buff, "  ");
                        break;
                    case BLOCK_TYPE_FLOOR:
                        strcat(buff, "■");
                        break;
                    case BLOCK_TYPE_PLATFORM:
                        strcat(buff, "□");
                        break;
                    case BLOCK_TYPE_RESPAWN:
                        if (Block[i].cntFrame % 30 > 15 && Block[i].cntFrame >= Block[i].revFrame) {
                            // 点滅処理
                            strcat(buff, "  ");
                        }
                        else {
                            strcat(buff, "□");
                        }
                        break;
                    }
                }
                SetScreen(Block[i].transform.pos.x, Block[i].transform.pos.y - r, buff);
            }
        }
    }

    /* 色を元に戻す */
    SetColor(COLOR_TYPE_TEXT, pColors[COLOR_WHITE]);
    SetColor(COLOR_TYPE_BG, pColors[COLOR_BG]);
}

//===================================================
// ブロック終了処理
//===================================================
void FinalizeBlock(void) {

}
#pragma endregion

//===================================================
// ブロックの設定関数（セッター）
// 引数：出現位置,横幅,速度
//===================================================
int SetBlock(VECTOR2 _pos, VECTOR2 _size, BLOCK_TYPE _type, int _rev, VECTOR2 _vel) {
    for (int i = 0; i < MAX_BLOCK; i++) {
        if (!Block[i].isUse) {     // 未使用のブロックなら
            /* 発射するブロックのパラメータを設定 */
            Block[i].transform.pos = _pos;
            Block[i].transform.oldPos = Block[i].transform.pos;
            Block[i].transform.size = _size;

            Block[i].collider.size = Block[i].transform.size;
            if (_type == BLOCK_TYPE_WALL) {
                Block[i].collider.size.x += 2.0f;
                Block[i].collider.anchor.x = -1.0f;
            }

            Block[i].vel = _vel;

            Block[i].revFrame = _rev;
            Block[i].cntFrame = 0;

            Block[i].type = _type;

            Block[i].isUse = true; // 使用中に変更

            if (_type == BLOCK_TYPE_RESPAWN) {
                Block[i].revFrame = 120;
            }

            return i;
            //break; // 発射するブロックは1回の呼び出しにつき1つなので、ここでループ終わり
        }
    }
    return -1;
}

//===================================================
// ブロックの実体の先頭アドレス取得関数（ゲッター）
//===================================================
BLOCK* GetBlock(void) {
    return Block;
}