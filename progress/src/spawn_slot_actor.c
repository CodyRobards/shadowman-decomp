typedef struct { f32 x, y, z; } V3;
static inline void set(V3 *a, f32 x, f32 y, f32 z) { a->x = x; a->y = y; a->z = z; }
typedef struct { u8 pad0[0x3C]; u16 flags; } Model;
typedef struct { u8 pad0[0x18]; V3 rot; V3 pos; u8 pad30[0x34]; Model *model; } Ent;
typedef struct { u8 pad0[8]; Ent *ent; u8 padC[4]; void *func; s16 id; } Obj;
typedef struct { Obj *obj; s32 id; s32 unk8; s32 unkC; } Rec;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x14]; } Info;
typedef struct { u8 pad0[0x2C]; u8 flags[4]; } EffectFlagsView;
extern Rec gActorSlots[];
extern const Info D_00203A10[];
extern u8 D_002473F0[];
extern void **D_80075510;
extern u8 gCameraPos[];
extern EffectFlagsView gEffectState;
Obj *create_spawn_object();
void move_node_to_list_tail(void *arg0, void **arg1);
void init_effect_channel(s32 arg0, s32 arg1);
void set_effect_channel_flag(s32 a, s32 b);

/**
 * Creates the object for actor `actorId` in actor slot `slot`, registers it
 * in gActorSlots, and clears bit 4 of its model's flags. The entity is then
 * posed from info-table entry `actorId`: slot 1 faces 180 degrees about X
 * with Y/Z mirrored (and its Y position overridden for ids 6, 0x14, 0x1D),
 * while every other slot faces 180 degrees about Y with X/Z mirrored (id 8
 * also tips X by 90 degrees). Finally, if the effect-state flag for the slot
 * is set, the slot's effect channel is initialized.
 */
void spawn_slot_actor(s32 actorId, s32 slot) {
    Ent *entity;
    f32 yaw180;

    gActorSlots[slot].obj = create_spawn_object(gCameraPos, gCameraPos - 0xC, actorId, 0, slot);
    move_node_to_list_tail(gActorSlots[slot].obj, D_80075510);
    gActorSlots[slot].obj->func = D_002473F0;
    gActorSlots[slot].obj->id = slot;
    gActorSlots[slot].id = actorId;
    entity = gActorSlots[slot].obj->ent;
    entity->model->flags &= ~4;
    if (slot == 1) {
        entity->rot.x = 180.0f;
        entity->rot.y = 0.0f;
        entity->rot.z = 0.0f;
        entity->pos.x = D_00203A10[actorId].x;
        entity->pos.y = -D_00203A10[actorId].y;
        entity->pos.z = -D_00203A10[actorId].z;
        if (actorId == 6) {
            entity->pos.y = -17.0f;
        }
        if (actorId == 0x14) {
            entity->pos.y = -8.0f;
        }
        if (actorId == 0x1D) {
            entity->pos.y = -8.0f;
        }
    } else {
        if (slot == 2) {
            f32 x, y, z;
            yaw180 = 180.0f;
            x = -((Info *)D_00203A10)[actorId].x;
            y = ((Info *)D_00203A10)[actorId].y;
            z = -((Info *)D_00203A10)[actorId].z;
            entity->rot.x = 0.0f;
            entity->rot.y = yaw180;
            entity->rot.z = 0.0f;
            entity->pos.x = x;
            entity->pos.y = y;
            entity->pos.z = z;
            if (actorId == 8) {
                entity->rot.x = 90.0f;
            }
        } else {
            f32 x, y, z;
            yaw180 = 180.0f;
            x = -((Info *)D_00203A10)[actorId].x;
            y = ((Info *)D_00203A10)[actorId].y;
            z = -((Info *)D_00203A10)[actorId].z;
            entity->rot.x = 0.0f;
            entity->rot.y = yaw180;
            entity->rot.z = 0.0f;
            entity->pos.x = x;
            entity->pos.y = y;
            entity->pos.z = z;
            if (actorId == 8) {
                entity->rot.x = 90.0f;
            }
        }
    }
    if (gEffectState.flags[slot] & 1) {
        init_effect_channel(slot, 0);
        set_effect_channel_flag(slot, -1);
    }
}
