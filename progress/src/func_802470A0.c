typedef struct { f32 x, y, z; } V3;
static inline void set(V3 *a, f32 x, f32 y, f32 z) { a->x = x; a->y = y; a->z = z; }
typedef struct { u8 pad0[0x3C]; u16 flags; } Model;
typedef struct { u8 pad0[0x18]; V3 rot; V3 pos; u8 pad30[0x34]; Model *model; } Ent;
typedef struct { u8 pad0[8]; Ent *ent; u8 padC[4]; void *func; s16 id; } Obj;
typedef struct { Obj *obj; s32 id; s32 unk8; s32 unkC; } Rec;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x14]; } Info;
typedef struct { u8 pad0[0x2C]; u8 flags[4]; } S8007DB78;
extern Rec gActorSlots[];
extern const Info D_00203A10[];
extern u8 D_002473F0[];
extern void **D_80075510;
extern u8 gCameraPos[];
extern S8007DB78 gEffectState;
Obj *func_8026A828();
void func_802393D4(void *arg0, void **arg1);
void init_effect_channel(s32 arg0, s32 arg1);
void set_effect_channel_flag(s32 a, s32 b);

void func_802470A0(s32 arg0, s32 arg1) {
    Ent *ent;
    f32 r;

    gActorSlots[arg1].obj = func_8026A828(gCameraPos, gCameraPos - 0xC, arg0, 0, arg1);
    func_802393D4(gActorSlots[arg1].obj, D_80075510);
    gActorSlots[arg1].obj->func = D_002473F0;
    gActorSlots[arg1].obj->id = arg1;
    gActorSlots[arg1].id = arg0;
    ent = gActorSlots[arg1].obj->ent;
    ent->model->flags &= ~4;
    if (arg1 == 1) {
        ent->rot.x = 180.0f; ent->rot.y = 0.0f; ent->rot.z = 0.0f; ent->pos.x = D_00203A10[arg0].x; ent->pos.y = -D_00203A10[arg0].y; ent->pos.z = -D_00203A10[arg0].z;
        
        if (arg0 == 6) {
            ent->pos.y = -17.0f;
        }
        if (arg0 == 0x14) {
            ent->pos.y = -8.0f;
        }
        if (arg0 == 0x1D) {
            ent->pos.y = -8.0f;
        }
    } else {
        if (arg1 == 2) { f32 x, y, z; r = 180.0f; x = -((Info *)D_00203A10)[arg0].x; y = ((Info *)D_00203A10)[arg0].y; z = -((Info *)D_00203A10)[arg0].z; ent->rot.x = 0.0f; ent->rot.y = r; ent->rot.z = 0.0f; ent->pos.x = x; ent->pos.y = y; ent->pos.z = z; if (arg0 == 8) {
            ent->rot.x = 90.0f;
        } } else { f32 x, y, z; r = 180.0f; x = -((Info *)D_00203A10)[arg0].x; y = ((Info *)D_00203A10)[arg0].y; z = -((Info *)D_00203A10)[arg0].z; ent->rot.x = 0.0f; ent->rot.y = r; ent->rot.z = 0.0f; ent->pos.x = x; ent->pos.y = y; ent->pos.z = z; if (arg0 == 8) {
            ent->rot.x = 90.0f;
        } }
        
        
    }
    if (gEffectState.flags[arg1] & 1) {
        init_effect_channel(arg1, 0);
        set_effect_channel_flag(arg1, -1);
    }
}

