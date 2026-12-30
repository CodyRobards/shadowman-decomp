typedef struct Sub { u8 pad0[0x3E]; s16 f3E; u8 pad40[4]; s32 f44; } Sub;
typedef struct Obj {
    u8 pad0[0xC];
    s16 *fC;
    u8 pad10[0x34];
    s32 f44;
    s32 f48;
    u8 pad4C[0x44];
    u16 f90;
    u8 pad92[0x7A];
    Sub *f10C;
} Obj;
typedef struct Glob { u8 pad[0x15C]; s32 f15C; void *f160; } Glob;
extern Glob gObjectTypeTable;
extern s8 D_8007AFBC;
extern Obj *gActor;
extern u16 gNodeIdList[];
s32 memBlockAllocZeroed(s32, s32, s32);
void apply_weapon_model(s32);
void set_current_actor(void);
void restore_current_actor(void);
void force_play_actor_anim(s32, s32);

void func_80291AD0(s32 arg0) {
    s16 *p;
    u16 v;

    set_current_actor();
    gObjectTypeTable.f15C = arg0;
    D_8007AFBC = 0;
    gObjectTypeTable.f160 = gActor->f10C;
    gActor->f48 |= 0x4000;
    gActor->f44 |= 0x22088;
    force_play_actor_anim(0x13, 0x4B);
    gActor->f44 |= 0x10;
    apply_weapon_model(0x30);
    apply_weapon_model(0x3D);
    p = gActor->fC;
    D_8007AFBC = 0;
    if (p != 0) {
        p++;
        v = *p;
        if (*p != -1) {
            do {
                gNodeIdList[gActor->f90] = v;
                p++;
                gActor->f90++;
                v = *p;
            } while (*p != -1);
        }
    }
    gActor->f10C->f44 = memBlockAllocZeroed(gActor->f10C->f3E * 0x30, 2, 0);
    restore_current_actor();
}

