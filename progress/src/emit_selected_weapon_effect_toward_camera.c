typedef struct { s32 x; f32 y; s32 z; } Vec;
typedef struct { u8 pad[0x1c]; f32 distance; u8 gap[4]; Vec pos; u8 gap30[0x41]; s8 id; } Actor;
extern Actor *volatile gBody;
extern Actor gCamera;
extern u8 *gType3Object;
extern s32 gWeaponEmitterA, gWeaponEmitterB;
extern f32 yaw_between_points(void *, void *);
extern s32 emit_weapon_effect_toward_target(s32 *, Vec *);
/**
 * Emit a weapon effect toward the camera position if the body actor is the
 * camera's actor (the id bytes at +0x71 match). The target is a copy of the
 * camera position with its y raised by the float constant at 0x214CE8. The
 * body field at +0x1C is set to yaw_between_points(body, camera) plus the
 * constant at 0x214CEC. Which emitter record is used depends on the selector
 * byte at gType3Object + 0x142: gWeaponEmitterA when it is zero, gWeaponEmitterB
 * otherwise. The unused 'selected' local is kept as declared; it is part of
 * the matched stack layout.
 */
void emit_selected_weapon_effect_toward_camera(void)
{
    Vec targetPos;
    s32 *selected;
    if (gBody->id == gCamera.id) {
        targetPos = gCamera.pos;
        targetPos.y += *(f32 *)0x214CE8;
        gBody->distance = yaw_between_points(&gBody->pos, &gCamera.pos) + *(f32 *)0x214CEC;
        if (*(u8 *)(gType3Object + 0x142) == 0)
            emit_weapon_effect_toward_target(&gWeaponEmitterA, &targetPos);
        else
            emit_weapon_effect_toward_target(&gWeaponEmitterB, &targetPos);
    }
}
