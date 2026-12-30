typedef struct {
    u8 pad00[0xC]; s16 *list; u8 pad10[0x34];
    s32 flags; s32 flags2; u8 pad4C[0x24];
    f32 pos[3]; u8 pad7C[0x14];
    u16 node; u8 pad92[2]; u16 count; u8 pad96[6]; s16 mode; u8 pad9E[0x22];
    f32 unkC0; f32 unkC4; u8 padC8[8]; f32 unkD0; f32 unkD4;
} S_8E250;
typedef struct { u8 pad0[4]; f32 x, y, z; u8 pad10[0x24]; } R_8E250;
typedef struct { u8 pad0[0x1C]; f32 unk1C; u8 pad20[8]; f32 unk28; } A_8E250;
void set_current_actor(void *);
void restore_current_actor(void);
void commit_actor_attack(s32);
extern R_8E250 *gNodes;
extern A_8E250 *gBody;
extern S_8E250 *gActor;

void func_8028E250(void *arg0)
{
    s16 *list;

    set_current_actor(arg0);
    list = gActor->list;
    gActor->unkD0 = *(f32 *)0x215518;
    gActor->flags &= ~2;
    gActor->flags2 |= 0x1000;
    gActor->flags |= 0x10080;
    gActor->flags &= ~0x08000000;
    gActor->flags2 |= 0x2000;
    gActor->unkD4 = gBody->unk28;
    gActor->unkC4 = 0.0f;
    gActor->mode = 4;
    gActor->count = 0;
    gActor->flags |= 4;
    gActor->unkC0 = gBody->unk1C;
    if (list != NULL) {
        gActor->node = *list;
        gActor->pos[0] = gNodes[gActor->node].x;
        gActor->pos[1] = gNodes[gActor->node].y;
        gActor->pos[2] = gNodes[gActor->node].z;
        gActor->flags &= ~0x40;
        commit_actor_attack(1);
        gActor->unkC4 = *(f32 *)0x21551C;
        list++;
        while (*list != -1) {
            gActor->count++;
            list++;
        }
    }
    restore_current_actor();
}

