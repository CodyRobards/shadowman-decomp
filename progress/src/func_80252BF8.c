typedef struct { s32 x; f32 y; s32 z; } V252;
typedef struct { u32 state; V252 pos; f32 t; } D252;
typedef struct { u8 p0[0x24]; V252 pos; u8 p30[0x3C]; D252 *data; u8 p70[0xA]; s16 type; } O252;
typedef struct { u8 p0[8]; O252 *obj; } A252;
typedef struct { s16 a, b, c, d; } S252;
extern O252 gCamera;
extern S252 gLiftSfxPairs[];
extern s32 gLiftDropSteps9, gLiftDropStepsOther, D_80072C38, gLevelId;
extern f32 gFrameDelta;
s32 playSound(s16 arg0, s32 arg1, s32 arg2);
void stop_sound_voice(s32 arg0);

void func_80252BF8(A252 *arg0) {
    O252 *o = arg0->obj;
    D252 *d = o->data;
    s32 *speed;
    s32 i;
    f32 step;

    if (gLevelId == 9) {
        i = 0;
        speed = &gLiftDropSteps9;
    } else {
        i = 1;
        speed = &gLiftDropStepsOther;
    }

    switch (o->type) {
    case 0:
        if (d->state == 0) {
            d->pos = o->pos;
            d->t = o->pos.y;
            d->state = 1;
        }
        break;
    case 1:
        switch (d->state) {
        case 1:
            d->t = d->pos.y + (f32)*speed * *(f32 *)0x203334;
            if (o->pos.y != d->t) {
                d->state = 2;
                D_80072C38 = playSound(gLiftSfxPairs[i].b, (s32)&o->pos, 1);
            }
            break;
        case 2:
            step = gFrameDelta * *(f32 *)0x203338;
            o->pos.y += step;
            gCamera.pos.y += step;
            if (o->pos.y > d->t) {
                o->pos.y = d->t;
                d->state = 1;
                stop_sound_voice(D_80072C38);
                playSound(gLiftSfxPairs[i].d, (s32)&o->pos, 0);
            }
            break;
        case 4:
            o->pos.y -= gFrameDelta * *(f32 *)0x20333C;
            if (o->pos.y < d->t) {
                o->pos.y = d->t;
                d->state = 3;
                stop_sound_voice(D_80072C38);
                playSound(gLiftSfxPairs[i].d, (s32)&o->pos, 0);
            }
            break;
        }
        break;
    case 100:
        d->state = 4;
        d->t = d->pos.y;
        o->type = 1;
        D_80072C38 = playSound(gLiftSfxPairs[i].b, (s32)&o->pos, 1);
        break;
    case 200:
        d->t = d->pos.y + (f32)*speed * *(f32 *)0x203340;
        o->pos.y = d->t;
        d->state = 3;
        o->type = 1;
        break;
    }
}

