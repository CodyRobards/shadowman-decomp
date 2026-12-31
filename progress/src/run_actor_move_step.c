typedef struct { f32 x, y, z; } Vec;
typedef struct { s32 unk0; Vec pos; u8 pad10[0x24]; } Node;
typedef struct { u8 pad0[0x24]; Vec pos; } Obj;
typedef struct {
    u8 pad00[0x0C];
    s16 (*nodeGrid)[4];
    u8 pad10[0x60];
    Vec pos;
    u8 pad7C[0x18];
    u16 nodeRow;
    u16 nodeCol;
    u8 pad98[2];
    u16 step;
    u8 pad9C[2];
    s16 command;
    s16 target;
    u16 param2;
    u8 padA4[0x1C];
    f32 fleeing;
} State;

extern State *gActor;
extern u16 gMoveScript[][3];
extern s32 jtbl_2153C0[];
extern Node *gNodes;
extern Obj *gBody;
extern u16 gFurthestIdx;
extern u8 gNodeGroup;
extern u16 gNearestIdx;
extern s32 random_next(void);
extern void pick_camera_node_targets(void);
extern s32 actor_near_body(f32);
extern s32 play_actor_anim(s32, s32);

/**
 * Runs one step of an actor's move script. It reads the next gMoveScript
 * entry (wrapping at the -1 terminator), stores the entry's command and node
 * selection on the actor and executes the command: 1-3 and 5 re-pick a target
 * node relative to the camera, 0 teleports the actor onto the chosen node of
 * the 4-wide node grid, and 4 takes that node's height while following the
 * body's x/z and plays an animation unless the actor has reached the body.
 * The actor update calls it whenever the previous command has finished
 * (command is -1).
 */
void run_actor_move_step(void) {
    u16 scriptCmd;
    u16 temp_v1; /* unused; the original frame declared it */
    s32 cmd;
    s16 nodeIdx;

    scriptCmd = gMoveScript[gActor->step][0];
    gActor->command = scriptCmd;
    if ((s16) scriptCmd == -1) {
        gActor->step = 0;
        gActor->command = gMoveScript[0][0];
    }
    gActor->target = gMoveScript[gActor->step][1];
    gActor->param2 = gMoveScript[gActor->step][2];
    cmd = gActor->command;
    gActor->step = gActor->step + 1;
    if ((u32) cmd >= 6U) {
        return;
    }
    switch (cmd) {
    case 0:
        if (gActor->fleeing != 0.0f) {
            gActor->target = NODE_SEL_FURTHEST;
        }
        if (gActor->target == NODE_SEL_FURTHEST) {
            gActor->target = gFurthestIdx;
        }
        if (gActor->target == NODE_SEL_NEAREST) {
            gActor->target = gNearestIdx;
        }
        if (gActor->target == NODE_SEL_RANDOM) {
            gActor->target = random_next() % 3;
            if (gActor->target >= 3) {
                gActor->target = 0;
            }
        }
        {
            State *state = gActor;
            s16 column = state->target;
            s16 *indices = *(s16 **volatile)&state->nodeGrid + column;
            u16 row = *(volatile u16 *)&state->nodeRow;
            indices += row * 4;
            *(volatile u16 *)&state->nodeCol = *(volatile u16 *)&state->target;
            nodeIdx = *indices;
        }
        gActor->pos.x = gNodes[nodeIdx].pos.x;
        gActor->pos.y = gNodes[nodeIdx].pos.y;
        gActor->pos.z = gNodes[nodeIdx].pos.z;
        if (gActor->target != gFurthestIdx) {
            break;
        }
        if (gActor->nodeCol != gNearestIdx) {
            break;
        }
        if ((u8) actor_near_body(*(f32 *) 0x2153D8) == 1) {
            gActor->command = -1; break;
        }
        break;
    case 5:
        if (gActor->fleeing != 0.0f) {
            gActor->command = -1;
        }
        /* fall through */
    case 1:
    case 2:
    case 3:
        pick_camera_node_targets();
        break;
    case 4:
        if (gActor->fleeing != 0.0f) {
            gActor->target = NODE_SEL_GROUP;
        }
        if (gActor->target == NODE_SEL_GROUP) {
            gActor->target = gNodeGroup;
        }
        if (gActor->target == NODE_SEL_RANDOM) {
            gActor->target = random_next() % 3;
            if (gActor->target >= 3) {
                gActor->target = 0;
            }
        }
        pick_camera_node_targets();
        {
            State *state = gActor;
            s16 *tbl = *(s16 *volatile *)&state->nodeGrid;
            u16 col = *(volatile u16 *)&state->nodeCol;
            s16 *indices = tbl + col;
            u16 row = state->target;
            state->nodeRow = row;
            nodeIdx = *(s16 *)((u32)indices + (state->nodeRow << 3));
        }
        gActor->pos.x = gBody->pos.x;
        gActor->pos.z = gBody->pos.z;
        gActor->pos.y = gNodes[nodeIdx].pos.y;
        {
            u8 group = gNodeGroup;
            if (gActor->target == group &&
                gActor->nodeRow == gNodeGroup &&
                (u8)actor_near_body(*(f32 *)0x2153DC) == 1) {
                gActor->command = -1;
            } else {
                play_actor_anim(5, 100);
            }
        }
        break;
    default:
        break;
    }
    return;
}
