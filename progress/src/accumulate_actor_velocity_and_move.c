typedef struct { f32 x; f32 y; f32 z; } Vec;
typedef struct { u8 pad0[0xC]; f32 unkC; f32 unk10; f32 unk14; u8 pad18[0xC]; f32 unk24; u8 pad28[0x10]; } Entry;
typedef struct { u8 pad0[4]; s16 unk4; u8 pad6[0x16]; s16 unk1C; u8 pad1E[0x12]; Entry *unk30; } Anim;
typedef struct { u8 pad0[0x44]; s32 unk44; u8 pad48[0xC4]; Anim *unk10C; } Actor;
typedef struct { u8 pad0[0xC]; Vec vel; u8 pad18[0x1C]; u8 unk34[4]; } Camera;
typedef struct { u8 pad0[0x1C]; Vec unk1C; } Out;
extern void transformVector(f32, f32, f32, Vec *, void *);
extern void move_body_with_sweep_collision(void);
extern void move_actor(f32, f32, f32, s16);
extern s32 D_80052770[];
extern Camera *gBody;
extern Out *D_8007AFDC;
extern Actor *gActor;

void accumulate_actor_velocity_and_move(void) {
    Vec accel;
    f32 x, y, z;
    f32 sumX, sumY, sumZ;
    f32 damp;
    s32 i;
    Anim *anim;
    Entry *e;
    Camera *cam;

    if (!(gActor->unk44 & 0x10000000)) {
        sumY = 0.0f;
        sumX = sumY;
        sumZ = sumY;
        cam = gBody;
        anim = gActor->unk10C;
        x = cam->vel.x;
        y = cam->vel.y;
        z = cam->vel.z;
        damp = anim->unk30[anim->unk4].unk24;
        transformVector(anim->unk30[anim->unk4].unkC, anim->unk30[anim->unk4].unk10, anim->unk30[anim->unk4].unk14, &accel, cam->unk34);
        for (i = 0; i < D_80052770[1]; i++) {
            x += accel.x;
            y += accel.y;
            z += accel.z;
            x *= damp;
            z *= damp;
            if (gActor->unk10C->unk1C & 0x20) {
                y *= damp;
            }
            sumX += x;
            sumY += y;
            sumZ += z;
        }
        gBody->vel.x = x;
        gBody->vel.y = y;
        gBody->vel.z = z;
        if (!(gActor->unk44 & 0x100000)) {
            move_actor(sumX, sumY, sumZ, gActor->unk10C->unk1C);
        } else {
            D_8007AFDC->unk1C.x = sumX;
            D_8007AFDC->unk1C.y = sumY;
            D_8007AFDC->unk1C.z = sumZ;
            move_body_with_sweep_collision();
        }
    }
}

