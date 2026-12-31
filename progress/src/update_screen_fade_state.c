typedef struct {
    u8 mode, requestedMode;
    u8 red, green, blue;
    s8 hold, trigger;
    u8 pad07;
    s16 remaining, duration;
    u8 *image;
} FadeStateDEB0;
extern FadeStateDEB0 gScreenFadeState;
extern s16 gScreenWidth, gScreenHeight;
extern s32 gFrameTicks;
extern u8 gGammaLut[256];
extern u8 D_80036AF8[], gSaveMenuState[];
extern void *jtbl_202100[];
void queue_sprite(s16, s16, s16, s16, s16, s16, void *, void *, u16, u16, u8, u8, u8, u8);
s32 receive_reply_is_zero(s32);
void send_channel_stop_message(void);
void free_texture_heap_slots_for_owner(void *);
#define FADE_U8(value, addr) ({ f32 fadeValue = (value); u32 fadeResult; if (!(*(f32 *)(addr) <= fadeValue)) { fadeResult = (s32)fadeValue; } else { fadeResult = (s32)(fadeValue - *(f32 *)(addr)); fadeResult |= 0x80000000; } (u8)fadeResult; })
#define FADE_TRIGGER(fade) if ((fade)->trigger != 0 && (fade)->remaining < (fade)->duration >> 1) { (fade)->trigger--; receive_reply_is_zero((s32)gSaveMenuState); send_channel_stop_message(); }
/**
 * Advances the fullscreen screen fade/transition each frame: counts remaining ticks down by the frame
 * tick count, holds at the end state, then settles in mode 2. Modes 0-5 queue a full-screen coloured
 * or image sprite whose alpha follows the fade progress (with a mid-fade channel-stop trigger), while
 * mode 6 instead rebuilds the gamma lookup table.
 */
void update_screen_fade_state(void)
{
    f32 opacity;
    static void *refs[] = { &&case0, &&case1, &&case3, &&case4, &&case5, &&case6 };
    (void)refs;
    if (gScreenFadeState.mode == 2) {
        gScreenFadeState.remaining = 0;
        gScreenFadeState.hold = 0;
        return;
    }
    {
        u32 mode = gScreenFadeState.mode;
        if (mode < 7) {
            goto *jtbl_202100[mode];
        }
    }
    goto end;
case0:
        opacity = 255 - (gScreenFadeState.remaining * 255) / gScreenFadeState.duration;
        if (FADE_U8(opacity, 0x20211C) != 0) {
            queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, NULL, 0, 3, gScreenFadeState.red, gScreenFadeState.green, gScreenFadeState.blue, FADE_U8(opacity, 0x202120));
        }
        FADE_TRIGGER(&gScreenFadeState)
        if (gScreenFadeState.remaining <= gFrameTicks) {
            s8 temp;
            gScreenFadeState.remaining = 0;
            temp = gScreenFadeState.hold;
            if (temp != 0) { gScreenFadeState.hold--; }
        } else { gScreenFadeState.remaining -= gFrameTicks; }
        goto end;
case1:
        opacity = (gScreenFadeState.remaining * 255) / gScreenFadeState.duration;
        if (FADE_U8(opacity, 0x202124) != 0) {
            queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, NULL, 0, 3, gScreenFadeState.red, gScreenFadeState.green, gScreenFadeState.blue, FADE_U8(opacity, 0x202128));
        }
        if (gScreenFadeState.remaining <= gFrameTicks) {
            gScreenFadeState.remaining = 0;
            if (gScreenFadeState.hold != 0) { gScreenFadeState.hold--; } else { gScreenFadeState.mode = 2; }
        } else { gScreenFadeState.remaining -= gFrameTicks; }
        goto end;
case3:
        FADE_TRIGGER(&gScreenFadeState)
        if (gScreenFadeState.remaining <= gFrameTicks) {
            gScreenFadeState.remaining = 0;
            if (gScreenFadeState.hold != 0) { gScreenFadeState.hold--; } else { gScreenFadeState.mode = 2; }
        } else { gScreenFadeState.remaining -= gFrameTicks; }
        goto end;
case4:
        opacity = 255 - (gScreenFadeState.remaining * 255) / gScreenFadeState.duration;
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 320, 240, gScreenFadeState.image + 0x20, gScreenFadeState.image, 0, 0, 255, 255, 255, FADE_U8(opacity, 0x20212C));
        FADE_TRIGGER(&gScreenFadeState)
        if (gScreenFadeState.remaining <= gFrameTicks) {
            gScreenFadeState.remaining = 0;
            if (gScreenFadeState.hold == 1) { gScreenFadeState.hold = 0; } else { gScreenFadeState.hold--; }
        } else { gScreenFadeState.remaining -= gFrameTicks; }
        goto end;
case5:
        opacity = (gScreenFadeState.remaining * 255) / gScreenFadeState.duration;
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 320, 240, gScreenFadeState.image + 0x20, gScreenFadeState.image, 0, 0, 255, 255, 255, FADE_U8(opacity, 0x202130));
        if (gScreenFadeState.remaining <= gFrameTicks) {
            gScreenFadeState.remaining = 0;
            if (gScreenFadeState.hold == 0) { free_texture_heap_slots_for_owner(gScreenFadeState.image); gScreenFadeState.image = NULL; gScreenFadeState.mode = 2; } else { gScreenFadeState.hold--; }
        } else { gScreenFadeState.remaining -= gFrameTicks; }
        goto end;
case6: {
        
        f32 unsignedThreshold;
        s32 amount;
        amount = gFrameTicks * 2;
        if (gScreenFadeState.remaining <= (gFrameTicks * 2)) {
            opacity = (gFrameTicks * 2);
            gScreenFadeState.remaining = 0;
            gScreenFadeState.hold = 0;
            gScreenFadeState.mode = 2;
        } else {
            s16 remaining;
            remaining = gScreenFadeState.remaining - (gFrameTicks * 2);
            opacity = (gFrameTicks * 2);
            gScreenFadeState.remaining = remaining;
        }
        (void)&unsignedThreshold;
        unsignedThreshold = *(f32 *)0x202134;
        amount = 0;
        do {
            u8 *entryPtr;
            f32 entry;
            u32 converted;
            entryPtr = &gGammaLut[amount];
            entry = *(volatile u8 *)entryPtr;
            if (opacity < entry) {
                f32 entryValue;
                entryValue = entry - opacity;
                if (!(unsignedThreshold <= entryValue)) {
                    converted = (s32)entryValue;
                } else {
                    converted = (s32)(entryValue - unsignedThreshold);
                    converted |= 0x80000000;
                }
            } else {
                converted = 0;
            }
            *entryPtr = (u8)converted;
        } while (++amount < 256);
        goto end;
    }
end:
    ;
}


