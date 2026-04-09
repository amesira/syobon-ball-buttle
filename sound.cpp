//===================================================
// sound.cpp [サウンド制御]
// 
// 作成者：北村美羽　　作成日：2025/02/20
//===================================================
#include"main.h"
#include"utils.h"

#include"sound.h"

#define CONIOEX
#include"conioex.h"

//===================================================
// マクロ定義
//===================================================
#define BGM_FOLDER_PATH ("DATA\\bgm\\")
#define SE_FOLDER_PATH ("DATA\\se\\")

#define BGM_VOLUME (70)  // BGMの音量（0～100）
#define SE_VOLUME (100)   // SEの音量（0～100）

#define WAIT_PLAY_SPAWN (5)

//===================================================
// グローバル変数
//===================================================
char FilePath_BGM[BGM_MAX][64];
char FilePath_SE[SE_MAX][64];

int SoundHandle_BGM[BGM_MAX];
int SoundHandle_SE[SE_MAX];

int PlayFrame_SE[SE_MAX];

//===================================================
// ファイル名初期化
//===================================================
void InitializeSound() {
    /* データフォルダーのパスを設定 */
    for (int i = 0; i < BGM_MAX; i++) {
        strcpy(FilePath_BGM[i], BGM_FOLDER_PATH);
        SoundHandle_BGM[i] = 0;
    }
    for (int i = 0; i < SE_MAX; i++) {
        strcpy(FilePath_SE[i], SE_FOLDER_PATH);
        SoundHandle_SE[i] = 0;
        PlayFrame_SE[i] = 0;
    }

    /* BGMファイル名設定 */
    strcat(FilePath_BGM[BGM_BASE], "iwashiro_dokudoku_dog.mp3");

    /* SEファイル名設定 */
    strcat(FilePath_SE[SE_THROW], "arawaru.mp3"); // ボールを投げる音
    strcat(FilePath_SE[SE_DAMAGE], "damage.mp3"); // ダメージを受ける
    strcat(FilePath_SE[SE_CHARGE], "hogahoga.mp3"); // チャージ
    strcat(FilePath_SE[SE_DOWN], "my_down.mp3"); // 落下
    strcat(FilePath_SE[SE_CATCH], "slash.mp3"); // キャッチ
    strcat(FilePath_SE[SE_PICK], "miss.mp3");

    strcat(FilePath_SE[SE_FULL_POWER], "ryunryun.mp3");
    strcat(FilePath_SE[SE_SP_READY], "kougeki_junbi.mp3");
    strcat(FilePath_SE[SE_FIRE], "fire_attack.mp3");

    strcat(FilePath_SE[SE_START], "battle_start.mp3");
    strcat(FilePath_SE[SE_END], "hoisuu.mp3");

    strcat(FilePath_SE[SE_BOUND], "buryun.mp3");

    strcat(FilePath_SE[SE_DECISION], "cursor_1.mp3");
    strcat(FilePath_SE[SE_CANCEL], "cancel.mp3");

    strcat(FilePath_SE[SE_BEEP_1], "message_12.5.mp3");
    strcat(FilePath_SE[SE_BEEP_LIGHT], "cursor_sound.mp3");

    strcat(FilePath_SE[SE_PIPI_1], "item_3.mp3");
    strcat(FilePath_SE[SE_PIPI_2], "decision.mp3");
    strcat(FilePath_SE[SE_TERERE], "item_4.mp3");
    strcat(FilePath_SE[SE_DEN], "den.mp3");
    strcat(FilePath_SE[SE_HAKUSYU], "hakusyu.mp3");

    strcat(FilePath_SE[SE_SPOTLIGHT], "spotlight.mp3");

    strcat(FilePath_SE[SE_OPEN_DOOR], "water_attack.mp3");
}

void UpdateSound(void) {
    for (int i = 0; i < SE_MAX; i++) {
        PlayFrame_SE[i]--;
    }
}

//===================================================
// BGM再生
//===================================================
void PlaySound_BGM(BGM _bgm) {
    if ((int)_bgm < 0 || (int)_bgm >= SE_MAX) {
        return;
    }

    /* サウンドファイルを開く */
    if (SoundHandle_BGM[_bgm] == 0) {
        SoundHandle_BGM[_bgm] = opensound(FilePath_BGM[_bgm]);
        setvolume(SoundHandle_BGM[_bgm], BGM_VOLUME);
    }

    playsound(SoundHandle_BGM[_bgm], 1);
}

//===================================================
// SE再生
//===================================================
void PlaySound_SE(SE _se, int _isLoop) {
    if ((int)_se < 0 || (int)_se >= SE_MAX) {
        return;
    }

    /* サウンドファイルを開く */
    if (SoundHandle_SE[_se] == 0) {
        SoundHandle_SE[_se] = opensound(FilePath_SE[_se]);
        setvolume(SoundHandle_SE[_se], SE_VOLUME);
    }

    if (PlayFrame_SE[_se] <= 0) { // 前回の再生から一定フレーム経過している
        playsound(SoundHandle_SE[_se], _isLoop);
        PlayFrame_SE[_se] = WAIT_PLAY_SPAWN;
    }
}