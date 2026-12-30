typedef struct { f32 x, y, z; } Vec3_6B858;
typedef struct { f32 unk0; f32 unk4; s32 unk8; f32 unkC; } Ent_6B858;
typedef struct { u8 pad0[0x6C]; Ent_6B858 e[1]; } S7DB78_6B858;
extern S7DB78_6B858 gEffectState;
extern s32 gOverlayEffectAngle;
extern u8 D_80030FA8[];
extern u8 D_80030FB4[];
void emit_pending_effect_mode_commands(void);
void end_effect_render_mode(void);
void draw_model_instance(s32, s32, s32, s32, s32, Vec3_6B858 *, u8 *, u8, s32, f32, f32, f32);

#define TOU32_6B858(expr, addr) ({ f32 t_ = (expr); u32 w_; if (!(*(f32 *)(addr) <= t_)) { w_ = (s32)t_; } else { w_ = (s32)(t_ - *(f32 *)(addr)); w_ |= 0x80000000; } w_; })

/**
 * Draws effect model 9 twice for the given effect slot, mirrored in Y on the second draw. Slot 0 uses
 * camera-target matrix slot 9 and a different Z offset than other slots (0xD); both draws spin by
 * gOverlayEffectAngle*2 and pass the slot's intensity-scaled size and decay value to
 * draw_model_instance, bracketed by effect render-mode commands.
 */
void draw_mirrored_effect_models(s32 slot) {
    Vec3_6B858 pos;
    s32 matrixSlot;

    emit_pending_effect_mode_commands();
    pos.x = 0.0f;
    pos.y = gEffectState.e[slot].unk4;
    if (slot == 0) {
        pos.z = *(f32 *)0x20E344;
    } else {
        pos.z = *(f32 *)0x20E348;
    }
    matrixSlot = 0xD;
    if (slot == 0) {
        matrixSlot = 9;
    }
    draw_model_instance(9, 0, 0x13, 0, matrixSlot, &pos, D_80030FA8, TOU32_6B858(gEffectState.e[slot].unk0 * *(f32 *)0x20E34C, 0x20E350), 6, 0.0f,
                  gOverlayEffectAngle * 2.0f, gEffectState.e[slot].unkC);
    pos.y = -pos.y;
    draw_model_instance(9, 0, 0x13, 0, matrixSlot, &pos, D_80030FB4, TOU32_6B858(gEffectState.e[slot].unk0 * *(f32 *)0x20E354, 0x20E358), 6, *(f32 *)0x20E35C,
                  gOverlayEffectAngle * 2.0f, gEffectState.e[slot].unkC);
    end_effect_render_mode();
}

