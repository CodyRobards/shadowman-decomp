typedef struct { u8 pad0[0x3B]; u8 unk3B; u8 pad3C[0x38]; f32 unk74; u8 pad78[0x2A]; s16 timer; u8 padA4[0x18]; f32 speed; } P80;
typedef struct { u8 pad0[0x10]; f32 unk10; u8 pad14[0x14]; f32 unk28; } C80;
extern C80 *gBody;
extern P80 *gActor;
extern s32 D_8007B120;
extern f32 D_8007B124;
s32 randomNext();
f32 func_80271E98(f32, u8);

void func_80280478(void) {
    f32 y = gBody->unk28;

    D_8007B124 = y;
    if (D_8007B120 != 0 && *(f64 *)0x214A08 < __builtin_fabs(gActor->unk74 - y)) {
        gActor->speed = *(f32 *)0x214A10;
        if (y < gActor->unk74) {
            gActor->speed = *(f32 *)0x214A28;
        }
    } else if (gActor->timer-- < 0) {
        if (D_8007B120 == 0) {
            f32 base = *(f32 *)0x214A14;
            f32 lim;
            f32 v;
            gActor->speed = base;
            if (randomNext() % 100 < 50) {
                gActor->speed = *(f32 *)0x214A18;
            }
            lim = *(f32 *)0x214A1C;
            v = func_80271E98(lim, gActor->unk3B);
            if (v != base) {
                gActor->timer = randomNext() % 25 + 0x37;
                if (v > 0.0f && v < lim) {
                    gActor->speed = *(f32 *)0x214A20;
                }
            }
        } else {
            s32 r = randomNext();
            gActor->speed = *(f32 *)0x214A24;
            gActor->timer = r % 30 + 0x32;
            if (randomNext() % 100 < 60) {
                gActor->speed = *(f32 *)0x214A28;
            }
        }
    }
    gBody->unk10 = gActor->speed;
}

