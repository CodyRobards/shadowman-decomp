typedef struct { f32 x, y, z; } Vec3f;

typedef struct {
    s16 minX, maxX, minY, maxY, minZ, maxZ;
} SweepBounds;

typedef struct {
    Vec3f n;
    f32 w;
} SweepPlane;

typedef struct {
    s16 planeIndex;
    s16 child0;
    s16 child1;
    u8 pad_06[8];
    SweepBounds bounds;
    u8 pad_1A[8];
} InternalBspNode;

typedef struct {
    s16 firstTri;
    s16 triCount;
    u8 pad_04[8];
    SweepBounds bounds;
    u8 pad_18[0x10];
} LeafBspNode;

typedef struct {
    u8 pad_00[4];
    InternalBspNode *internalNodes;
    LeafBspNode *leafNodes;
} LevelBsp;

typedef struct {
    u8 pad_00[0x1C];
    SweepPlane *planes;
} SweepMesh;

typedef struct {
    f32 start[3];
    f32 end[3];
    f32 radius;
    f32 dir[3];
    u8 pad_28[0x30];
    f32 length;
    u8 pad_5C[0x1C];
    s32 hit;
} SweepState;

s32 sweep_test_bounds(SweepBounds *);
u16 sweep_test_tris(u16, u16);
extern LevelBsp *gCurrentLevel;
extern SweepMesh *gActiveModel;
extern SweepState gSweepState;

/**
 * Recursively sweeps the current trace through the level BSP, starting at
 * node `nodeIndex` (a negative index selects a leaf node, `~nodeIndex`).
 * Returns immediately when the sweep already has a hit. A leaf tests its
 * triangles when its bounds overlap the sweep; an internal node first
 * culls by bounds, then visits its two children in the order given by the
 * sweep start point's signed distance to the node's plane, so the nearer
 * side is traversed first.
 */
void sweep_level_bsp(s32 nodeIndex) {
    LeafBspNode *leaf;
    InternalBspNode *internalNode;
    SweepPlane *plane;
    SweepState *state;
    f32 planeDist;
/* Inferred frame reservation; original purpose unknown. */
char __repair_stack_padding[8];

    state = &gSweepState;
    if (state->hit == 0) {
        if (nodeIndex < 0) {
            leaf = &gCurrentLevel->leafNodes[~nodeIndex];
            if (sweep_test_bounds(&leaf->bounds) != 0) {
                sweep_test_tris(leaf->firstTri, leaf->triCount);
            }
        } else {
            internalNode = &gCurrentLevel->internalNodes[nodeIndex];
            if (sweep_test_bounds(&internalNode->bounds) != 0) {
                plane = &gActiveModel->planes[internalNode->planeIndex];
                planeDist = (state->start[0] * plane->n.x) + (state->start[1] * plane->n.y) + (state->start[2] * plane->n.z) + plane->w;
                *(f32 *)((u8 *)__builtin_frame_address(0) + 0x10) = planeDist;
                if (planeDist < 0.0f) {
                    sweep_level_bsp(internalNode->child1);
                    sweep_level_bsp(internalNode->child0);
                } else {
                    sweep_level_bsp(internalNode->child0);
                    sweep_level_bsp(internalNode->child1);
                }
            }
        }
    }
}
