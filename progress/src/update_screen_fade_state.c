typedef struct {
    u8 mode, requestedMode;
    u8 red, green, blue;
    s8 hold, trigger;
    u8 pad07;
    s16 remaining, duration;
    u8 *image;
} FadeStateDEB0;
extern FadeStateDEB0 D_80059848;
extern s16 gScreenWidth, gScreenHeight;
extern s32 gFrameTicks;
extern u8 gGammaLut[256];
extern u8 D_80036AF8[], gSaveMenuState[];
extern void *jtbl_202100[];
void queue_sprite(s16, s16, s16, s16, s16, s16, void *, void *, u16, u16, u8, u8, u8, u8);
s32 func_8022B588(s32);
void func_8022B090(void);
void free_texture_heap_slots_for_owner(void *);
#define FADE_U8(value, addr) ({ f32 fadeValue = (value); u32 fadeResult; if (!(*(f32 *)(addr) <= fadeValue)) { fadeResult = (s32)fadeValue; } else { fadeResult = (s32)(fadeValue - *(f32 *)(addr)); fadeResult |= 0x80000000; } (u8)fadeResult; })
#define FADE_TRIGGER(fade) if ((fade)->trigger != 0 && (fade)->remaining < (fade)->duration >> 1) { (fade)->trigger--; func_8022B588((s32)gSaveMenuState); func_8022B090(); }
void update_screen_fade_state(void)
{
    f32 opacity;
    static void *refs[] = { &&case0, &&case1, &&case3, &&case4, &&case5, &&case6 };
    (void)refs;
    if (D_80059848.mode == 2) {
        D_80059848.remaining = 0;
        D_80059848.hold = 0;
        return;
    }
    {
        u32 mode = D_80059848.mode;
        if (mode < 7) {
            goto *jtbl_202100[mode];
        }
    }
    goto end;
case0:
        opacity = 255 - (D_80059848.remaining * 255) / D_80059848.duration;
        if (FADE_U8(opacity, 0x20211C) != 0) {
            queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, NULL, 0, 3, D_80059848.red, D_80059848.green, D_80059848.blue, FADE_U8(opacity, 0x202120));
        }
        FADE_TRIGGER(&D_80059848)
        if (D_80059848.remaining <= gFrameTicks) {
            s8 temp;
            D_80059848.remaining = 0;
            temp = D_80059848.hold;
            if (temp != 0) { D_80059848.hold--; }
        } else { D_80059848.remaining -= gFrameTicks; }
        goto end;
case1:
        opacity = (D_80059848.remaining * 255) / D_80059848.duration;
        if (FADE_U8(opacity, 0x202124) != 0) {
            queue_sprite(0, 0, gScreenWidth, gScreenHeight, 2, 2, D_80036AF8, NULL, 0, 3, D_80059848.red, D_80059848.green, D_80059848.blue, FADE_U8(opacity, 0x202128));
        }
        if (D_80059848.remaining <= gFrameTicks) {
            D_80059848.remaining = 0;
            if (D_80059848.hold != 0) { D_80059848.hold--; } else { D_80059848.mode = 2; }
        } else { D_80059848.remaining -= gFrameTicks; }
        goto end;
case3:
        FADE_TRIGGER(&D_80059848)
        if (D_80059848.remaining <= gFrameTicks) {
            D_80059848.remaining = 0;
            if (D_80059848.hold != 0) { D_80059848.hold--; } else { D_80059848.mode = 2; }
        } else { D_80059848.remaining -= gFrameTicks; }
        goto end;
case4:
        opacity = 255 - (D_80059848.remaining * 255) / D_80059848.duration;
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 320, 240, D_80059848.image + 0x20, D_80059848.image, 0, 0, 255, 255, 255, FADE_U8(opacity, 0x20212C));
        FADE_TRIGGER(&D_80059848)
        if (D_80059848.remaining <= gFrameTicks) {
            D_80059848.remaining = 0;
            if (D_80059848.hold == 1) { D_80059848.hold = 0; } else { D_80059848.hold--; }
        } else { D_80059848.remaining -= gFrameTicks; }
        goto end;
case5:
        opacity = (D_80059848.remaining * 255) / D_80059848.duration;
        queue_sprite(0, 0, gScreenWidth, gScreenHeight, 320, 240, D_80059848.image + 0x20, D_80059848.image, 0, 0, 255, 255, 255, FADE_U8(opacity, 0x202130));
        if (D_80059848.remaining <= gFrameTicks) {
            D_80059848.remaining = 0;
            if (D_80059848.hold == 0) { free_texture_heap_slots_for_owner(D_80059848.image); D_80059848.image = NULL; D_80059848.mode = 2; } else { D_80059848.hold--; }
        } else { D_80059848.remaining -= gFrameTicks; }
        goto end;
case6: {
        
        f32 unsignedThreshold;
        s32 amount;
        amount = gFrameTicks * 2;
        if (D_80059848.remaining <= (gFrameTicks * 2)) {
            opacity = (gFrameTicks * 2);
            D_80059848.remaining = 0;
            D_80059848.hold = 0;
            D_80059848.mode = 2;
        } else {
            s16 remaining;
            remaining = D_80059848.remaining - (gFrameTicks * 2);
            opacity = (gFrameTicks * 2);
            D_80059848.remaining = remaining;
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


