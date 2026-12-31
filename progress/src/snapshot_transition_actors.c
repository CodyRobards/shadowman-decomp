typedef struct { f32 x, y, z; } SnapshotVec;
typedef struct {
    s32 active;
    s32 pad4, pad8;
    SnapshotVec pos;
    s32 field18;
} SnapActorData;
typedef struct {
    u8 pad0[0x24];
    SnapshotVec pos;
    u8 pad30[0x3C];
    SnapActorData *data;
    u8 pad70;
    s8 listIndex;
} SnapActor;
typedef struct {
    s32 unk0;
    s32 unk4;
    SnapActor *actor;
} SnapNode;
typedef struct {
    s32 unk0;
    SnapActor *actors[8];
    SnapshotVec deltas[8];
} TransitionSnapshot;

SnapNode *find_list_node_by_key_and_id(s32, s32, s32);
extern s32 *gObjectListHeads;
extern SnapActor *D_80072CAC;
extern SnapActor gCamera;

/**
 * Snapshots two actors' positions relative to self for a level transition:
 * the camera (slot 0) and the special actor found by list index
 * self->listIndex with key 2 / id 0x21F (slot 1). A found actor is stored
 * in D_80072CAC; if its data is active it is deactivated, field18 cleared
 * and its position reset to its data position. The sibling
 * restore_snapshot_actor_positions later writes self->pos + deltas back into the actors.
 */
void snapshot_transition_actors(SnapActor *self, TransitionSnapshot *out) {
    SnapActor *found;
    SnapNode *node;
    SnapActorData *data;
    s32 i;

    out->actors[0] = &gCamera;
    out->deltas[0].x = gCamera.pos.x - self->pos.x;
    out->deltas[0].y = gCamera.pos.y - self->pos.y;
    {
        s32 *table = gObjectListHeads;
        out->deltas[0].z = gCamera.pos.z - self->pos.z;
        found = 0;
        i = 1;
        node = find_list_node_by_key_and_id(table[self->listIndex], 2, 0x21F);
    }
    if (node != 0) {
        found = node->actor;
        data = found->data;
        D_80072CAC = found;
        if (data->active != 0) {
            data->active = 0;
            data->field18 = 0;
            found->pos = data->pos;
        }
    }
    out->actors[i] = found;
    out->deltas[i].x = found->pos.x - self->pos.x;
    out->deltas[i].y = found->pos.y - self->pos.y;
    out->deltas[i].z = found->pos.z - self->pos.z;
}
