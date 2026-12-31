/* 3-float vector used for spawn positions and directions. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SpawnVec;

/* Sound reference stored as a word: .half.low is the id, -1 means none. */
typedef union {
    s32 word;
    struct {
        s16 high;
        s16 low;
    } half;
} SpawnSound;

/* One entry of a SpawnDef's entry table. */
typedef struct {
    s32 id;
    s32 mode;
    f32 unk08;
    u8 pad0C[4];
    f32 unk10;
    u8 pad14[8];
    f32 minScale;
    f32 maxScale;
    u8 pad24[0xE];
    u8 flags;
    u8 pad33[5];
    SpawnSound sound38;
    u8 pad3C[0x10];
    SpawnSound sound4C;
} SpawnEntry;

typedef struct SpawnNode SpawnNode;

/* Spawn/effect definition: type, entry table and optional init hook. */
typedef struct {
    u16 type;
    u16 subtype;
    u32 count;
    SpawnEntry *entries;
    void (*init)(SpawnNode *);
} SpawnDef;

/* One spawned instance; linked into gActiveSpawnNodes while it lives. */
struct SpawnNode {
    SpawnNode *next;
    SpawnNode *prev;
    SpawnDef *def;
    u8 pad0C[0xC];
    s32 unk18;
    void *sound;
    u8 pad20[4];
    f32 unk24;
    u8 pad28[0x14];
    u32 unk3C;
    u8 pad40[4];
    u32 index;
    u8 pad48[4];
    u16 unk4C;
    s16 unk4E;
    u8 flags;
    u8 unk51;
    u16 subtype;
    SpawnVec pos;
    u8 pad60[0xC];
    SpawnVec dir;
    u8 pad78[0x24];
};

extern SpawnVec gParticleVelBase; /* position/direction used when the caller passes NULL */
extern s32 D_800458F0[];    /* flag array; [0] gates the spawn sound below */

/* Current id copied into each new node's unk4C. */
typedef struct {
    u16 value;
} GlobalU16;
extern GlobalU16 D_8005EA0E;

/* View transform (rotation plus 3x3 matrix) used for direction offsets. */
typedef struct {
    SpawnVec rot;
    u8 pad0C[0x1C];
    f32 m[3][3];
} View;
extern View D_80075574;

extern SpawnNode *gFreeSpawnNodes;
extern SpawnNode *gActiveSpawnNodes;

s32 play_sound(s16, s32, s32);
void *play_sound_at(s32, s32, s16);
s8 *set_mem(s8 *, s8, s32);
f32 random_scaled(f32);
void transform_vec3(void *, void *, void *);
void transform_vector(f32, f32, f32, void *, void *);
void vec3_normalize(void *);
void play_effect_sound(void *, s32);
s32 can_spawn_effect(SpawnDef *);

static inline SpawnNode *popNode(void) {
    SpawnNode *n = gFreeSpawnNodes;
    gFreeSpawnNodes = n->next;
    set_mem((s8 *) n, 0, 0x9C);
    return n;
}
/**
 * Spawns one effect instance from a spawn definition: takes a node from the
 * free list (or gives up when the list is empty or the definition fails its
 * quota check), picks the entry to use, fills position, direction and flags,
 * applies the optional random-scale and view-space direction offsets, runs the
 * definition's init hook, and links the node into the active list.
 * The odd `*&find` spelling is load-bearing: it changes how the parameters
 * are allocated to registers and must stay for the byte match.
 */
SpawnNode *spawn_effect_at(SpawnVec *pos, SpawnVec *dir, SpawnDef *def, s32 flags, s32 find, s32 id) {
    SpawnDef *info = def;
    SpawnNode *node;
    u32 i;
    f32 scale;
    SpawnVec projected;
    SpawnVec offset;

    if (gFreeSpawnNodes == NULL) {
        return NULL;
    }
    if (info == NULL) {
        return NULL;
    }
    if (!(u8) can_spawn_effect(info)) {
        if (info->entries[0].sound4C.word != -1) {
            play_sound(info->entries[0].sound4C.half.low, (s32)(uintptr_t) pos, 0);
        }
        return NULL;
    }
    node = popNode();
    if (*&find != 1) {
        node->index = 0;
    } else {
        for (i = 0; i < info->count; i++) {
            if (info->entries[i].id == id) {
                node->index = i;
                break;
            }
        }
        node->index = 0;
    }
    node->subtype = node->unk4C = D_8005EA0E.value;
    if (pos != NULL) {
        node->pos = *pos;
    } else {
        node->pos = gParticleVelBase;
    }
    if (dir != NULL) {
        node->dir = *dir;
    } else {
        node->dir = gParticleVelBase;
    }
    node->flags = flags;
    node->def = def;
    node->unk4E = 0;
    node->unk51 = 0;
    node->unk18 = 0;
    node->flags &= 0xFB;
    if (info->entries[node->index].flags & 1) {
        vec3_normalize(&node->dir);
        scale = random_scaled(info->entries[node->index].maxScale - info->entries[node->index].minScale) + info->entries[node->index].minScale;
        node->dir.x *= scale;
        node->dir.y *= scale;
        node->dir.z *= scale;
    }
    if (info->entries[node->index].flags & 2) {
        transform_vec3(&D_80075574, &projected, D_80075574.m);
        transform_vector(0.0f, 0.0f, projected.z, &offset, D_80075574.m);
        node->dir.x += offset.x;
        node->dir.y += offset.y;
        node->dir.z += offset.z;
    }
    if (info->init != NULL) {
        info->init(node);
    }
    node->unk3C = info->entries[node->index].unk10;
    node->unk24 = info->entries[node->index].unk08;
    node->subtype = info->subtype;
    if (D_800458F0[0] == 0 || (s16) node->subtype != 2) {
        play_effect_sound(node, 0);
        if (node->def->entries[node->index].sound38.word != -1) {
            node->sound = play_sound_at((s32)(uintptr_t) &node->pos, 0x7F, node->def->entries[node->index].sound38.half.low);
        }
    }
    node->next = gActiveSpawnNodes;
    if (gActiveSpawnNodes != NULL) {
        gActiveSpawnNodes->prev = node;
    }
    node->prev = NULL;
    gActiveSpawnNodes = node;
    return node;
}
