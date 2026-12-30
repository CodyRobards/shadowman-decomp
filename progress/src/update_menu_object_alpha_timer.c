typedef struct { u8 pad[0x36]; u16 flags; s16 alphaStep; } MenuAlphaObject;
typedef struct { u8 pad[0xC]; u16 pulseTimer; u8 pad2[1]; u8 alphaByte; } EffectPulseTimer;
typedef struct { u8 pad[2]; u8 field02; u8 pad2[7]; u8 field0A; u8 pad3[0x81]; u8 field8C; u8 pad4[3]; s32 field90; } EffectStateFields;
extern s32 gPadButtons;
extern u16 D_8007DB74;
extern EffectPulseTimer D_8007DB68;
extern EffectStateFields gEffectState;
extern void mark_object_finished(void);
extern f32 get_menu_alpha(MenuAlphaObject *, s32);

/**
 * Table-dispatched update for a menu/effect object. While the object's 0x100
 * flag is clear and no pad button is held, it decrements the pulse timer at
 * D_8007DB68+0xC; when that reaches zero it marks the object finished and
 * sets the effect-state fields field90=1, field8C=5, field02=1 and field0A=1.
 * Otherwise the pulse timer is reset to 0x708 (also written via its alias
 * D_8007DB74). It then recomputes the object's alpha byte at D_8007DB68+0xF
 * from get_menu_alpha() scaled by a ROM float, using the saturating
 * float-to-bits conversion below.
 */
void update_menu_object_alpha_timer(MenuAlphaObject *obj) {
    f32 alpha;
    if (!(obj->flags & 0x100) && gPadButtons == 0) {
        if ((s16)--D_8007DB68.pulseTimer <= 0) {
            mark_object_finished();
            gEffectState.field90 = 1;
            gEffectState.field8C = 5;
            gEffectState.field02 = 1;
            gEffectState.field0A = 1;
        }
    } else {
        D_8007DB74 = 0x708;
    }
    alpha = get_menu_alpha(obj, obj->alphaStep) * *(f32 *)0x2D70D8;
    {
        EffectPulseTimer *pulse = &D_8007DB68;
        f32 alphaLimit = *(f32 *)0x2D70DC;
        u32 alphaBits;
        if (!(alphaLimit <= alpha)) {
            alphaBits = (s32)alpha;
        } else {
            alphaBits = (s32)(alpha - alphaLimit) | 0x80000000;
        }
        pulse->alphaByte = alphaBits;
    }
}
