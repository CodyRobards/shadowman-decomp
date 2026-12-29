typedef struct { char pad[4]; u16 flags; char pad2[0x32]; } Ent;
typedef struct {
    s16 a;
    s16 b;
    char pad[0x18];
    u16 flags;
    char pad2[0x12];
    Ent *ents;
} S75518;
extern S75518 gCameraMotion;
extern s32 D_8002DBDC;
extern s32 D_8002DBEC;
extern s32 D_80072BEC;
void update_actor_slot_input(void);

void func_802C1DA0(void) {
    if (!(gCameraMotion.flags & 4)) {
        update_actor_slot_input();
        if (gCameraMotion.a != -1 && gCameraMotion.a != 0x102 && (gCameraMotion.ents[gCameraMotion.a].flags & 2)) {
            D_8002DBDC = 1;
            D_80072BEC = 0;
        }
        if (gCameraMotion.b != -1 && gCameraMotion.b != 0x103 && (gCameraMotion.ents[gCameraMotion.b].flags & 2)) {
            D_8002DBEC = 1;
            D_80072BEC = 1;
        }
    }
}

