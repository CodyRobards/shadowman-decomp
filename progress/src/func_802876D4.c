extern char gWeaponEmitter[];
extern s32 gCamera[];
s32 emit_weapon_effect_toward_target();
typedef struct { s32 a,b,c; } Words3;
void func_802876D4(void) {
    union { Words3 words; struct { s32 x; f32 y; s32 z; } vec; } frame;
    Words3 *src = (Words3 *)gCamera;
    frame.words = *(Words3 *)((s32 *)src + 9);
    frame.vec.y += *(f32 *)0x214FFC;
    emit_weapon_effect_toward_target(gWeaponEmitter, &frame);
}
