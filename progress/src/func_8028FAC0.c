typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad00[0x38];
    u8 field38;
    u8 pad39[2];
    u8 mode;
    u8 pad3C[0x70 - 0x3C];
    Vec3 pos;
    u8 pad7C[0x84 - 0x7C];
    f32 angle;
    u8 pad88[8];
    u16 field90;
    u8 pad92[6];
    u16 field98;
    s16 field9A;
    s16 field9C;
    u8 pad9E[2];
    s16 fieldA0;
    u8 padA2[2];
    s16 fieldA4;
    s16 fieldA6;
    s16 fieldA8;
    s16 fieldAA;
    s16 fieldAC;
    u8 padAE[0xC8 - 0xAE];
    Vec3 home;
    f32 fieldD4;
} Player;
typedef struct {
    u8 pad0[0x10];
    f32 speed;
    u8 pad14[8];
    f32 angle;
    u8 pad20[4];
    Vec3 pos;
} Obj;

s32 playSound(s16, Vec3 *, s32);
s32 randomNext(void);
void set_actor_state(u8);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void func_80270E0C(f32);
void apply_actor_damage(void);
u8 func_80272144(f32, u8);
void func_802745C4(s32, s32, s32, s32);
void func_802776D8(u8);
u8 func_8029001C(void);
void func_80290098(f32);
void func_80290320(void);
void func_8029045C(void);

extern Player *gActor;
extern Obj *gBody;
extern Obj gCamera;

void func_8028FAC0(void)
{
    f32 angle;

    gBody->speed = 0.0f;
    gActor->fieldD4 -= 1.0f;
    if (gActor->fieldD4 <= 0.0f) {
        if (gActor->field38 == 1) {
            gActor->fieldD4 = randomNext() % 63 + 63;
        }
        if (gActor->fieldD4 > 227.0f || gActor->field38 == 1) {
            if (gActor->fieldD4 > 227.0f) {
                playSound(0xB1, &gBody->pos, 0);
            } else {
                playSound(randomNext() % 3 + 0x8E, &gBody->pos, 0);
            }
        }
    }
    if (gActor->field98 != 0) {
        gActor->field98--;
    }
    apply_actor_damage();
    switch (gActor->mode) {
    case 0:
        func_802745C4(-1, -1, -1, 0);
        break;
    case 1:
        if (gActor->field38 == 1) {
            if (func_80272144(1000.0f, 1) != 0 && func_8029001C() == 0) {
                set_actor_state(0x14);
            }
        } else {
            set_actor_state(2);
        }
        break;
    case 0x14:
        gActor->pos.x = gCamera.pos.x;
        gActor->pos.y = gCamera.pos.y;
        gActor->pos.z = gCamera.pos.z;
        angle = gActor->angle + 180.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        gBody->angle = angle;
        func_802776D8(gActor->mode);
        gActor->fieldAC = 0x32;
        gActor->fieldAA = 0xFA;
        gActor->fieldA0 = 0xC8;
        gActor->fieldD4 = randomNext() & 0xF;
        set_actor_state(2);
        break;
    case 2:
        if (gActor->fieldAC != 0) {
            gActor->fieldAC--;
            func_80270E0C((s8)gActor->field9C);
        }
        if (gActor->fieldA4 != 0) {
            gActor->fieldA4--;
            gBody->speed = 9.75f;
        } else {
            gBody->speed = 0.0f;
            if (gActor->fieldA6 != 0) {
                gActor->fieldA8--;
                if (gActor->fieldA8 < 0) {
                    gActor->fieldA6--;
                    gBody->speed = -9.75f;
                }
            }
        }
        if (gActor->fieldA4 == 0 && gActor->fieldA6 == 0) {
            gActor->fieldA6 = gActor->fieldA4 = (randomNext() & 0xF) + 0xF;
            gActor->fieldA8 = randomNext() & 0x1E;
        }
        gActor->fieldA0--;
        if (gActor->fieldAA != 0) {
            gActor->fieldAA--;
            if (gActor->fieldAA <= 0) {
                gActor->fieldAA = randomNext() & 0x16;
                gActor->fieldAC = randomNext() & 0x16;
                if (randomNext() % 100 > 50) {
                    gActor->field9C = (randomNext() & 7) + 7;
                } else {
                    gActor->field9C = -((randomNext() & 7) + 7);
                }
            }
        }
        if (distance_within_radius(gActor->home.x, gActor->home.y, gActor->home.z, gBody->pos.x, gBody->pos.y, gBody->pos.z, 200.0f) != -1.0f || gActor->fieldA0 <= 0) {
            gActor->field38 = 0;
            if (gActor->field90 == 0) {
                func_80290320();
            } else {
                func_8029045C();
            }
        }
        if (gActor->field38 == 1) {
            func_80290098(25.0f);
        } else {
            func_80290098(17.0f);
        }
        gActor->field9A = 0;
        break;
    }
}
