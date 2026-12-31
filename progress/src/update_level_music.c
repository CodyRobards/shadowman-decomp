typedef struct {
    s8 active;
    s8 handle;
} MusicHandleA05C;
typedef struct {
    s16 frames;
    f32 position;
} MusicTransitionA05C;
typedef struct {
    u8 pad00[0x31];
    s8 music;
    u8 pad32[2];
} LevelMusicA05C;

extern MusicHandleA05C gUnderwaterSound;
extern MusicTransitionA05C D_8004E058;
extern f32 D_8004E05C;
extern LevelMusicA05C gLevels[];
extern volatile u16 D_8004DF18;
extern s16 D_8004DF40, D_8004E050, D_8007336A;
extern s8 D_8001FDF2, gAreaId;
extern u8 D_8007AFBC, gAimYawLimits;
extern s32 D_800458F0, gWaterFxActive, gUnderwater;
extern u32 gLevelId;
extern u8 gCameraPos[];

void send_audio_sound_request(s32, s16, s32, s32);
s32 is_music_playing_or_queued(void);
s32 play_sound(s16, s32, s32);
void stop_sound_voice(s32);
s32 flag_is_set(s32);

static void *const jtbl_100730[20] = {
    (void *)0x0010A5CC, (void *)0x0010A3C0, (void *)0x0010A1C0, (void *)0x0010A160,
    (void *)0x0010A4E4, (void *)0x0010A6A0, (void *)0x0010A544, (void *)0x0010A544,
    (void *)0x0010A5D8, (void *)0x0010A76C, (void *)0x0010A794, (void *)0x0010A5D8,
    (void *)0x0010A62C, (void *)0x0010A5D8, (void *)0x0010A62C, (void *)0x0010A5D8,
    (void *)0x0010A5CC, (void *)0x0010A3C0, (void *)0x0010A1C0, (void *)0x0010A160
};

/**
 * Each frame, starts or stops the looping underwater sound as the player submerges or surfaces, then
 * dispatches on the current level to advance music transitions: queueing the level's music (or a short
 * jingle) once conditions are met, counting a delay before switching tracks, and requesting
 * replacement tracks when position, area, or flag conditions change.
 */
void update_level_music(void)
{
    static void *keep[] = { &&L0, &&L1, &&L2, &&L3, &&L4, &&L5, &&L6, &&L7, &&L8, &&L19 };
    if (!gUnderwaterSound.active) {
        if (gUnderwater) {
            if (!gWaterFxActive) {
                gUnderwaterSound.handle = play_sound(0x149, (s32)gCameraPos, 1);
            } else {
                gUnderwaterSound.handle = play_sound(0x141, (s32)gCameraPos, 1);
            }
            if (gUnderwaterSound.handle != -1) {
                gUnderwaterSound.active = 1;
            }
        }
    } else if (!gUnderwater) {
        stop_sound_voice(gUnderwaterSound.handle);
        gUnderwaterSound.active = 0;
    }

    if (D_800458F0) return;
    if (D_8001FDF2) {
        if (is_music_playing_or_queued()) return;
        send_audio_sound_request(0x14, D_8007336A, 0, 0x7F);
        D_8001FDF2 = 0;
    }
    if ((u32)gLevelId < 0x14) {
        goto *jtbl_100730[gLevelId];
    }
    goto Lend;
L0:
    if (flag_is_set(0x7F)) {
        if ((s16)D_8004DF18 != 0x14 && is_music_playing_or_queued()) goto Lend;
        send_audio_sound_request(0x14, 0x16, 0, 0x7F);
    } else {
        if (is_music_playing_or_queued()) goto Lend;
        send_audio_sound_request(0x14, 0x14, 0, 0x7F);
    }
    goto Lend;
L1:
    if (!is_music_playing_or_queued()) {
        if (++D_8004E058.frames < 11) goto Lend;
        D_8004E058.frames = 0;
        if (gAreaId == 3) {
            send_audio_sound_request(0x14, 0xF, 0, 0x50);
        } else {
            send_audio_sound_request(0x14, 0xD, 0, 0x7F);
        }
    } else {
        s16 music = D_8004DF18;
        D_8004E058.frames = 0;
        switch (music) {
        case 0xD:
            switch (D_8004DF40) {
            case 0x10:
                if (!D_8007AFBC) send_audio_sound_request(0x78, 0x10, 0, 0x7F);
                break;
            case 0x11:
                if (gAimYawLimits) {
                    send_audio_sound_request(0x78, 0x12, 0, 0x7F);
                } else {
                    send_audio_sound_request(0x78, 0x11, 0, 0x7F);
                }
                break;
            case 0xF:
                send_audio_sound_request(0x78, 0xF, 0, 0x50);
                break;
            }
            D_8004DF40 = 0;
            break;
        case 0x10:
            if (D_8004DF40 == 0xD || D_8007AFBC) {
                send_audio_sound_request(0x78, 0xD, 0, 0x7F);
                D_8004DF40 = 0;
            }
            break;
        case 0x11:
            if (D_8004DF40 == 0xD || D_8004DF40 == 0xF) {
                send_audio_sound_request(0x78, D_8004DF40, 0, 0x7F);
                D_8004DF40 = 0;
            } else {
                if (gAimYawLimits) send_audio_sound_request(0x78, 0x12, 0, 0x7F);
            }
            break;
        case 0x12:
            if (D_8004DF40 == 0xD || D_8004DF40 == 0xF) {
                send_audio_sound_request(0x78, D_8004DF40, 0, 0x7F);
                D_8004DF40 = 0;
            }
            break;
        }
    }
    goto Lend;
L2:
    if (!is_music_playing_or_queued()) {
        f32 position;
        if (++D_8004E058.frames < 11) goto Lend;
        position = D_8004E05C;
        D_8004E058.frames = 0;
        if (0.0f <= position && position < *(f32 *)0x100780) {
            send_audio_sound_request(0x14, 0xC, 0, 0x7F);
        } else {
            send_audio_sound_request(0x78, 0x8, 0, 0x7F);
        }
    } else {
        s16 music = D_8004DF18;
        D_8004E058.frames = 0;
        if (music != 8) {
            if (music == 0xC) {
                f32 position = D_8004E05C;
                if (position < 0.0f || *(f32 *)0x100784 < position) {
                    send_audio_sound_request(0x78, 0x8, 0, 0x7F);
                }
            }
        } else {
            f32 position = D_8004E05C;
            if (0.0f <= position && position < *(f32 *)0x100788) {
                send_audio_sound_request(0x14, 0xC, 0, 0x7F);
            }
        }
    }
    goto Lend;
L3:
    if (!D_8004E050 || is_music_playing_or_queued()) goto Lend;
    switch (D_8004E050) {
    case 1:
        break;
    case 2:
        send_audio_sound_request(0x14, 0x19, 0, 0x7F);
        break;
    case 3:
        send_audio_sound_request(0x14, 0x17, 0, 0x7F);
        break;
    }
    D_8004E050 = 0;
    goto Lend;
L4:
    if (!D_8004E050 || is_music_playing_or_queued()) goto Lend;
    switch (D_8004E050) {
    case 1:
        send_audio_sound_request(0x14, gLevels[gLevelId].music, 0, 0x7F);
        break;
    case 2:
        send_audio_sound_request(0x14, 0x27, 0, 0x7F);
        break;
    }
    D_8004E050 = 0;
    goto Lend;
L5:
    if (!D_8004E050 || is_music_playing_or_queued()) goto Lend;
    send_audio_sound_request(0x14, gLevels[gLevelId].music, 0, 0x7F);
    D_8004E050 = 0;
    goto Lend;
L6:
    if (is_music_playing_or_queued()) goto Lend;
    if (D_8004E050) {
        send_audio_sound_request(0x14, gLevels[gLevelId].music, 0, 0x7F);
        D_8004E050 = 0;
    } else if ((s16)D_8004DF18 == 0x38) {
        send_audio_sound_request(0x14, gLevels[gLevelId].music, 0, 0x7F);
    }
    goto Lend;
L7:
    if (D_8004E050) {
        if (is_music_playing_or_queued()) goto Lend;
        send_audio_sound_request(0x14, gLevels[gLevelId].music, 0, 0x7F);
        D_8004E050 = 0;
    } else if (flag_is_set(0xA8) && (s16)D_8004DF18 == 0x1F && !is_music_playing_or_queued()) {
        send_audio_sound_request(0x14, gLevels[gLevelId].music, 0, 0x7F);
    }
    goto Lend;
L8:
    if (!D_8004E050 || is_music_playing_or_queued()) goto Lend;
    send_audio_sound_request(0x14, 0x39, 0, 0x7F);
    D_8004E050 = 0;
    goto Lend;
L19:
    if (!D_8004E050 || is_music_playing_or_queued()) goto Lend;
    send_audio_sound_request(0x14, 0x27, 0, 0x7F);
    D_8004E050 = 0;
    goto Lend;
Lend:
}

