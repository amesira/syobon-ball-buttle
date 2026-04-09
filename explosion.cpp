//===================================================
// explosion.cpp [爆発エフェクト制御]
// 
// 作成者：北村美羽　　作成日：2025/01/22
//===================================================
#include"main.h"
#include"screen.h"

#include"explosion.h"
#include"collision.h"


#define CONIOEX
#include"conioex.h"

//===================================================
// グローバル変数
//===================================================
EXPLOSION Explosion[MAX_EXPLOSION];
char ExplosionAnime[64][MAX_ANIME_SPRITES] = { "＋","ー","＊","・","  " };

#pragma region 爆発エフェクト基本関数
//===================================================
// 爆発エフェクト初期化
//===================================================
void InitializeExplosion(void) {
    for (int i = 0; i < MAX_EXPLOSION; i++) {
        Explosion[i].pos = { 0.0f,0.0f };
        Explosion[i].oldPos = Explosion[i].pos;         // 過去座標にコピー
        Explosion[i].vel = { 0.0f,0.0f };

        Explosion[i].cntFrame = 0;
        Explosion[i].spawnCnt = 0;

        Explosion[i].color = GetColors()[COLOR_WHITE];

        Explosion[i].isUse = false;                 // 未使用
    }
}

//===================================================
// 爆発エフェクト更新処理
//===================================================
void UpdateExplosion(void) {

    for (int i = 0; i < MAX_EXPLOSION; i++) {

        /* 使用中の爆発エフェクトのみ更新 */
        if (Explosion[i].isUse) {

            /* 1フレーム前の座標を格納 */
            Explosion[i].oldPos = Explosion[i].pos;

            /* 爆発エフェクトの移動 */
            Explosion[i].pos.x += Explosion[i].vel.x;
            Explosion[i].pos.y += Explosion[i].vel.y;

            /* カウントフレームの処理 */
            Explosion[i].cntFrame++;

            if (Explosion[i].cntFrame > MAX_ANIME_SPRITES * Explosion[i].spawnCnt) {
                Explosion[i].isUse = false;
            }
        }
    }
}

//===================================================
// 爆発エフェクト描画処理
//===================================================
void WriteExplosion(void) {
    for (int i = 0; i < MAX_EXPLOSION; i++) {
        if (Explosion[i].isUse) {    // 使用中の爆発エフェクトのみ描画
            /* 爆発エフェクトの色変え */
            SetColor(COLOR_TYPE_TEXT, Explosion[i].color);
            SetColor(COLOR_TYPE_BG, GetColors()[COLOR_BG]);

            /* 爆発エフェクト実体の描画 */
            if (!Explosion[i].isFixedLooks) {
                for (int j = 0; j < MAX_ANIME_SPRITES; j++) {
                    if (Explosion[i].cntFrame <= Explosion[i].spawnCnt * (j + 1)) {
                        SetScreen(Explosion[i].pos.x, Explosion[i].pos.y, ExplosionAnime[j], true);
                        break;
                    }
                }
            }
            else {
                SetScreen(Explosion[i].pos.x, Explosion[i].pos.y, Explosion[i].looks, true);
            }
        }
    }

    /* 色を元に戻す */
    SetColor(COLOR_TYPE_TEXT, GetColors()[COLOR_WHITE]);
}

//===================================================
// 爆発エフェクト終了処理
//===================================================
void FinalizeExplosion(void) {

}
#pragma endregion

//===================================================
// 爆発エフェクトの設定関数（セッター）
// 引数：出現位置,速度
//===================================================
void SetExplosion(VECTOR2 _pos, VECTOR2 _vel, COLOR_RGB _color, int _spawnCnt, bool _isFixed, const char* _looks) {
    for (int i = 0; i < MAX_EXPLOSION; i++) {
        if (!Explosion[i].isUse) {     // 未使用の爆発エフェクトなら
            /* 発射する爆発エフェクトのパラメータを設定 */
            Explosion[i].pos = _pos;
            Explosion[i].oldPos = Explosion[i].pos;
            Explosion[i].vel = _vel;

            Explosion[i].cntFrame = 0;
            Explosion[i].spawnCnt = _spawnCnt;

            Explosion[i].color = _color;

            Explosion[i].isUse = true; // 使用中に変更

            Explosion[i].isFixedLooks = _isFixed;
            strcpy(Explosion[i].looks, _looks);

            break; // 発射する爆発エフェクトは1回の呼び出しにつき1つなので、ここでループ終わり
        }
    }
}

//===================================================
// 爆発エフェクトの実体の先頭アドレス取得関数（ゲッター）
//===================================================
EXPLOSION* GetExplosion(void) {
    return Explosion;
}

//===================================================
// 爆発エフェクトを拡散するように設定
// 引数：出現位置、拡散力
//===================================================
void SetExplosionDiffusion(VECTOR2 _pos, float _power, COLOR_RGB _color) {
    SetExplosion(_pos, { _power,0.0f },_color);
    SetExplosion(_pos, { _power * -1.0f,0.0f }, _color);
    SetExplosion(_pos, { 0.0f,_power / 2.0f }, _color);
    SetExplosion(_pos, { 0.0f,_power / 2.0f * -1.0f }, _color);

    SetExplosion(_pos, { _power * 0.5f,_power / 2.0f * 0.5f }, _color);
    SetExplosion(_pos, { _power * 0.5f,_power / 2.0f * -0.5f }, _color);
    SetExplosion(_pos, { _power * -0.5f,_power / 2.0f * 0.5f }, _color);
    SetExplosion(_pos, { _power * -0.5f,_power / 2.0f * -0.5f }, _color);
}