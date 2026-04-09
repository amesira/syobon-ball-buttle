//===================================================
// sound.h [サウンド]
// 
// 作成者：北村美羽　　作成日：2025/02/20
//===================================================
#ifndef _SOUND_H_    // インクルードガード
#define _SOUND_H_

//===================================================
// 列挙体宣言
//===================================================
enum BGM {
    BGM_BASE = 0,

    BGM_MAX,
};
enum SE {
    SE_THROW = 0,
    SE_DAMAGE,
    SE_CHARGE,
    SE_DOWN,
    SE_CATCH,

    SE_PICK,

    SE_START,
    SE_END,

    SE_FULL_POWER,
    SE_SP_READY,
    SE_FIRE,

    SE_BOUND,

    SE_DECISION,
    SE_CANCEL,

    SE_BEEP_1,
    SE_BEEP_LIGHT,

    SE_PIPI_1,
    SE_PIPI_2,
    SE_TERERE,
    SE_DEN,
    SE_HAKUSYU,

    SE_SPOTLIGHT,

    SE_SHINE_1,
    SE_SHINE_2,

    SE_OPEN_DOOR,

    SE_MAX
};

//===================================================
// プロトタイプ宣言
//===================================================
void InitializeSound();
void UpdateSound(void);

void PlaySound_BGM(BGM _bgm);
void PlaySound_SE(SE _se, int _isLoop = false);
#endif