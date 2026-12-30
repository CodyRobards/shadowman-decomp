typedef struct {
    u8 pad_00[0xC];
    f32 vx, vy, vz;
    f32 rx, ry, rz;
    f32 px, py, pz;
    u8 pad_30[0x4A];
    s16 unk_7A;
    u8 pad_7C[2];
    u16 unk_7E;
} Obj;
typedef struct { u8 pad_00[8]; Obj *unk_08; } Arg;

extern u32 gFallingObjectState;
extern f32 gFallingSpinX;
extern f32 gFallingSpinY;
extern f32 gFallingSpinZ;
extern void *jtbl_203168[];
void playSound(s32, void *, s32);
void register_actor_spawn(Obj *, s32);

void update_looping_falling_object(Arg *arg0) {
    static void *cases[] = { &&case_a, &&case_b, &&case_c, &&end };
    Obj *obj = arg0->unk_08;

    if (obj->unk_7A != 0) {
        gFallingObjectState = 1;
    }
    if (gFallingObjectState >= 5) {
        goto end;
    }
    goto *jtbl_203168[gFallingObjectState];
case_a:
    {
        f32 x = *(f32 *)0x20317C;
        f32 y = *(f32 *)0x203180;
        f32 z = *(f32 *)0x203184;

        obj->vx = x;
        obj->vy = y;
        obj->vz = z;
        if (obj->unk_7A == 0) {
            playSound(-1, &obj->px, 0);
            register_actor_spawn(obj, 1);
        }
        obj->unk_7A = 0;
        gFallingObjectState++;
        obj->unk_7E &= 0xFFFE;
    }
    goto end;
case_b:
    {
        f32 ax, ay, az;
        f32 bx, by, bz;

        obj->px += obj->vx * gFrameDelta;
        obj->py += obj->vy * gFrameDelta;
        obj->pz += obj->vz * gFrameDelta;
        obj->rx += gFallingSpinX * gFrameDelta;
        obj->ry += gFallingSpinY * gFrameDelta;
        obj->rz += gFallingSpinZ * gFrameDelta;
        obj->vy -= gFrameDelta;
        if (obj->py <= *(f32 *)0x203188) {
            obj->py = *(f32 *)0x203188;
            gFallingObjectState++;
        }
    }
    goto end;
case_c:
    {
        f32 x = *(f32 *)0x20318C;
        f32 y = *(f32 *)0x203190;
        f32 z = *(f32 *)0x203194;

        obj->rx = 0.0f;
        obj->ry = 0.0f;
        obj->rz = 0.0f;
        gFallingObjectState = 1;
        obj->px = x;
        obj->py = y;
        obj->pz = z;
    }
end:
    ;
}
