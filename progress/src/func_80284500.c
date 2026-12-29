typedef struct { u8 pad0[0x3B]; u8 state; u8 pad3C[0x54]; u16 u90; u8 pad92[0xE]; s16 a0, a2, a4, a6, a8; u8 padAA[0x1E]; f32 c8, cc, d0; } G45;
typedef struct { u8 pad0[0x24]; f32 pos[3]; } P45;
extern G45 *gActor;
extern P45 *gBody;
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
s32 playSound();
u32 randomNext(void);
void func_80270E0C(f32);
void apply_actor_damage(void);
s32 func_802745C4(s32, s32, s32, s32);
void func_80284744(void);
void func_80284A00(void);
void func_80284B3C(void);

void func_80284500(void) {
    apply_actor_damage();
    switch (gActor->state) {
    case 0:
        func_802745C4(-1, -1, -1, 0);
        return;
    case 1:
        if (gActor->a2 > 0) {
            if (gActor->a8 > 0) {
                gActor->a8--;
                return;
            }
            if (--gActor->a2 <= 0) {
                playSound(0x7F, gBody->pos, 0);
                gActor->a4 = (s32)randomNext() % 360 / 6;
                gActor->a6 = -6;
                if (randomNext() & 1) {
                    gActor->a6 = 6;
                }
            }
        }
        if (gActor->a4 > 0) {
            func_80270E0C(gActor->a6);
            if (--gActor->a4 <= 0) {
                gActor->a0 = 0;
                gActor->a2 = (randomNext() & 0x1F) + 0x1F;
                gActor->a8 = (randomNext() & 0x1F) + 0xF;
            }
            return;
        }
        gActor->a0--;
        if (distance_within_radius(gActor->c8, gActor->cc, gActor->d0, gBody->pos[0], gBody->pos[1], gBody->pos[2], *(f32 *)0x214DA0) == *(f32 *)0x214DA4 && gActor->a0 > 0) {
            break;
        }
        if (gActor->u90 == 0) {
            func_80284A00();
        } else {
            func_80284B3C();
        }
        break;
    }
    func_80284744();
}

