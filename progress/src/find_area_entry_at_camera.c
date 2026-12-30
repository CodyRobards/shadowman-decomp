typedef struct { s32 x, y, z; } V3i;
typedef struct { char pad0[0x24]; f32 x, y, z; char pad30[0x41]; s8 unk71; } G;
typedef struct { char pad0[0x18]; f32 rx, ry, rz; V3i pos; } T;
typedef struct { char pad0[8]; T *t; } H;
typedef struct { char pad0[0xC]; s32 id; char box[1]; } Obj;
typedef struct { V3i pos; f32 angle; u16 val; s16 snd; s16 idx; s16 pad; Obj *obj; } Ent;
typedef struct Node { struct Node *next; struct Node *prev; Ent *ent; } Node;
s32 point_inside_box(f32, f32, f32, void *);
void move_node_to_team_list(void *, s32);
extern Node **D_8002D494;
extern G gCamera;
extern H *D_8004EC90[];
extern u8 D_8004EC80[];
extern u16 D_8004EC20[];
extern u8 D_8007AFA4, D_8007AFE2;

s32 find_area_entry_at_camera(void) {
    Node *node;
    Ent *ent;
    Obj *obj;

    if (D_8002D494 != 0) {
        for (node = *D_8002D494; node != 0; node = node->next) {
            ent = node->ent;
            if (ent != 0) {
                obj = ent->obj;
                if (obj != 0 && obj->id == gCamera.unk71) {
                    if (D_8004EC90[ent->idx] != 0 && D_8004EC80[ent->idx] == 0 &&
                        point_inside_box(gCamera.x, gCamera.y + *(f32 *)0x101F60, gCamera.z, obj->box)) {
                        if ((ent->idx == 0 && D_8007AFE2 == 0) || (ent->idx == 2 && D_8007AFA4 == 0)) {
                            T *t = D_8004EC90[ent->idx]->t;
                            t->pos = ent->pos;
                            t->rx = 0;
                            t->ry = ent->angle;
                            t->rz = 0;
                            move_node_to_team_list(D_8004EC90[ent->idx], ent->snd);
                        }
                        D_8004EC20[ent->idx] = ent->val;
                        return ent->val;
                    }
                }
            }
        }
    }
    return 0xFFFF;
}
