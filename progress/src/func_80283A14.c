typedef struct { s32 x; f32 y; s32 z; } Vec;
typedef struct { u8 pad[0x1c]; f32 distance; u8 gap[4]; Vec pos; u8 gap30[0x41]; s8 id; } Actor;
extern Actor *volatile gBody;
extern Actor gCamera;
extern u8 *D_8007B1A0;
extern s32 D_80033784, D_800337BC;
extern f32 yaw_between_points(void *, void *);
extern s32 emit_weapon_effect_toward_target(s32 *, Vec *);
void func_80283A14(void)
{
    Vec pos;
    s32 *selected;
    if (gBody->id == gCamera.id) {
        pos = gCamera.pos;
        pos.y += *(f32 *)0x214CE8;
        gBody->distance = yaw_between_points(&gBody->pos, &gCamera.pos) + *(f32 *)0x214CEC;
        if (*(u8 *)(D_8007B1A0 + 0x142) == 0)
            emit_weapon_effect_toward_target(&D_80033784, &pos);
        else
            emit_weapon_effect_toward_target(&D_800337BC, &pos);
    }
}
