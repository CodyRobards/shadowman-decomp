/* context.h for Shadowman: shared by every function. Agents grow it with edit_context:
 * add a prototype or struct the moment you work one out, so the next function benefits. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef unsigned long uintptr_t;
typedef long intptr_t;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

typedef struct {
    f32 unk_00;
    u8 pad_04[0x10];
    f32 unk_14;
    u8 pad_18[0x10];
    f32 unk_28;
    f32 unk_2C;
    u8 pad_30[8];
    f32 unk_38;
    s32 unk_3C;
} S_func_8011393C_arg0;

typedef s16 S_func_8011393C_arg1;

typedef struct S_D_80044EB0 S_D_80044EB0;
f32 sqrtf(f32);
#ifdef PORT
void *memcpy(void *, const void *, unsigned long);
double fabs(double);
float fabsf(float);
#endif
f64 sqrt(f64);
extern f32 gFrameDelta;

typedef struct S_func_8029706C_arg1 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 unk_0C[0x40];
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    u8 unk_5C[0x10];
    s32 unk_6C;
    s16 unk_70;
    u8 unk_72;
    s8 unk_73;
} S_func_8029706C_arg1;

typedef struct S_func_80118D24_arg0 {
    s32 unk_00;
    s32 unk_04;
    u8 *unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    u8 unk_34;
    u8 pad_35[1];
    u16 unk_36;
} S_func_80118D24_arg0;
void format_convert(S_func_80118D24_arg0 *, s32 *, u8, u8 *);
s32 str_len(u8 *);
void format_number(S_func_80118D24_arg0 *, u8);
void format_float_stub();

extern void (*jtbl_218A50[])(void *);
extern void *jtbl_102378[];
extern void *jtbl_1026B8[];
extern const f32 D_0021428C;
extern f32 D_202E88;
extern f32 D_202E8C;
extern f32 D_202E90;
extern f32 D_202E94;

typedef struct S_D_80058F4C { s32 unk_00; s32 unk_04; s32 unk_08; s8 unk_0C; u8 unk_0D[0x3F]; s32 unk_4C; s32 unk_50; s32 unk_54; s32 unk_58; s32 unk_5C; s32 unk_60; u8 unk_64; u8 unk_65; } S_D_80058F4C;

extern s32 gTraceAnyHitOnly;
void update_camera_mode0(void *);

extern f32 D_80077CD0[];
extern f32 D_001020E0;
extern f32 D_00102458;

extern s32 D_001005F0[];

extern s32 jtbl_1006A0[];
extern void (*jtbl_202420[])(void *);

typedef struct S_func_8024727C_arg0 {
    u8 unk_00[0x18];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    u8 unk_34[0x30];
    void *unk_64;
    u8 unk_68[0x18];
    void *unk_80;
} S_func_8024727C_arg0;

extern s32 jtbl_202E18[];

extern s16 D_80044EB0_unk_16;

extern f32 D_1005E0;
extern f32 D_1005E4;
extern f32 D_1005E8;
f32 compute_slerp_sin_weight(f32, f32);

extern void (*jtbl_203008[])(void *);

/* Screen transition state at gScreenFadeState. */
typedef struct {
    u8 mode, requestedMode;
    u8 red, green, blue;
    s8 hold, trigger;
    u8 unk07;
    s16 remaining, duration;
    u8 *image;
} ScreenFadeState;

typedef struct {
    f32 x, y, z;
} S_D_80075568_Position;

typedef struct {
    u8 pad00[4];
    f32 unk04;
    u8 pad08[8];
    f32 unk10;
    u8 pad14[0x10];
    S_D_80075568_Position pos;
} S_D_80075568_Layout;

extern void *jtbl_202100[];

extern f32 D_216354;
extern f32 D_216358;
extern f32 D_21635C;
extern f32 D_216360;
extern f32 D_216364;
extern f32 D_216368;
extern f32 D_21636C;
extern f32 D_216370;
extern f32 D_216374;
extern f32 D_216378;
extern f32 D_21637C;
extern f32 D_216380;
extern f32 D_216384;
extern f32 D_216388;
extern f32 D_21638C;
extern f32 D_216390;


extern f32 D_202410;
extern f32 D_202414;

/* A 3-float vector: effect particle positions, velocities and spin angles. */
typedef struct {
    f32 x, y, z;
} EffectVec;

/* State of a camera particle-burst effect (0x201C bytes), worked out from
 * update_effect_particles' EffectState and spawn_particle_burst's accesses:
 *   0x0000 phase[256] / 0x0400 speed[256]  per-particle phase along the four lines
 *   0x0800 velocity[256]                   burst velocity per particle
 *   0x1400 rotation[256]                   spin angles turned into a matrix per particle
 *   0x2000 origin                          point the lines run toward
 *   0x200C sound, 0x2010 age, 0x2014 count, 0x2018 stage
 */
typedef struct {
    s32 phase[256];
    s32 speed[256];
    EffectVec velocity[256];
    EffectVec rotation[256];
    EffectVec origin;
    void *sound;
    s32 age;
    s32 count;
    s32 stage;
} ParticleEffectState;

/* Effect emitter record (0x78 bytes), spawned by spawn_effect_emitter and driven each
 * frame by update_effect_emitter:
 *   0x00 f32 pos[3]  world position, refreshed from the camera-motion anchor
 *   0x4C f32 strength  ramps up while the sound runs, decays while winding down
 *   0x54 f32 timer     seconds left before the next sound/particle decision
 *   0x72 u8  slot      emitter slot index (0/1): selects sound handle + state
 *   0x73 s8  mode      0 = running (loops sound, throws particles), 1 = winding down
 * gEffectState fields the emitter reads: 0x09 force-active flag, 0x14 frame
 * delta, 0x48 per-slot active flag. */

/* ---- effect system -------------------------------------------------- */

/* One 16-byte frame record of an acquired object (gLoadedObject[f]): the
 * frame's texel width/height at +4/+5, shifted into quad texture coords. */
typedef struct {
    u8 pad0[4];
    u8 width;
    u8 height;
    u8 pad6[10];
} EffectFrame;

/* Quad vertex as the effect drawers build it (N64 Vtx layout): position,
 * flags, texture coords and packed RGBA color. */
typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u32 color;
} EffectVertex;

/* Effect particle (0x74 bytes), created by spawn_effect_particle_full and stepped by
 * update_effect_particle:
 *   0x00 f32 pos[3]     0x0C f32 size       0x18 f32 vel[3]
 *   0x24 f32 rot[3]     0x30 f32 spin[3]    0x4C f32 scale
 *   0x50 f32 duration   0x54 f32 life       0x58 f32 frame
 *   0x5C f32 drag       0x68 u8 r,g,b       0x6C s32 object id
 *   0x72 u8 flags (bit0: no gravity, bit1: keep base RGB)  0x73 s8 state
 */
typedef struct {
    f32 x, y, z;
    f32 size;
    u8 pad10[8];
    f32 velX, velY, velZ;
    f32 rotX, rotY, rotZ;
    f32 spinX, spinY, spinZ;
    u8 pad3C[0x10];
    f32 scale;
    f32 duration;
    f32 life;
    f32 frame;
    f32 drag;
    u8 pad60[8];
    u8 r, g, b;
    u8 pad6B;
    s32 texture;
    u8 pad70[2];
    u8 flags;
    s8 state;
} EffectParticle;

/* gEffectState: the effect system's clock; delta (+0x14) is the frame's
 * timestep in seconds. Declare `extern EffectClock gEffectState;` locally. */
typedef struct {
    u8 pad0[0x14];
    f32 delta;
} EffectClock;

/* Node-selection codes: the second word of a gMoveScript step tells
 * run_actor_move_step which entry of the actor's 4-wide node table to use.
 * A value below 4 is used directly; these four are resolved at run time. */
#define NODE_SEL_NEAREST  0x60  /* the node nearest the camera */
#define NODE_SEL_FURTHEST 0x61  /* the node furthest from the camera */
#define NODE_SEL_RANDOM   0x62  /* a random entry of the first three */
#define NODE_SEL_GROUP    0x63  /* the node group picked last */

/* Source record drawn by draw_fading_effect_copies (same layout the neighbouring
 * effect drawers use: lifeTotal/lifeRemaining at +0x2C/+0x30 drive alpha and the
 * life scale, state at +0x51 selects the chained-fading (0) or flashing (else)
 * drawing mode, position +0x54 is the origin, direction +0x6C builds the
 * orientation matrix and steps the copies, rotation +0x84 / rotationStep +0x90
 * are the per-copy rotation and its step). */
typedef struct {
    u8 pad00[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1D];
    s8 state;
    u8 pad52[2];
    EffectVec position;
    u8 pad60[0x0C];
    EffectVec direction;
    u8 pad78[0x0C];
    EffectVec rotation;
    EffectVec rotationStep;
} EffectCopySource;

/* Stack frame handed to draw_object by the chained-effect drawers (offsets are
 * the ones draw_object reads): rotation +0x18, position +0x24, scale +0x30,
 * matrix +0x34, model +0x64, alpha +0x70, acquired object +0x80. The two
 * trailing vectors are the running stepped position/rotation the chain walks. */
typedef struct {
    u8 pad00[0x18];
    EffectVec rotation;
    EffectVec position;
    f32 scale;
    f32 matrix[3][4];
    s32 model;
    s32 unused68;
    s32 unused6C;
    u8 alpha;
    u8 pad71[0x0F];
    s32 object;
    u8 pad84[0x0C];
    EffectVec steppedPosition;
    u8 pad9C[4];
    EffectVec steppedRotation;
    u8 padAC[4];
} EffectDrawFrame;

/* Source record drawn by draw_fading_effect_copies (same layout the neighbouring
 * effect drawers use: lifeTotal/lifeRemaining at +0x2C/+0x30 drive alpha and the
 * life scale, state at +0x51 selects the chained-fading (0) or flashing (else)
 * drawing mode, position +0x54 is the origin, direction +0x6C builds the
 * orientation matrix and steps the copies, rotation +0x84 / rotationStep +0x90
 * are the per-copy rotation and its step). */
typedef struct {
    u8 pad00[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1D];
    s8 state;
    u8 pad52[2];
    EffectVec position;
    u8 pad60[0x0C];
    EffectVec direction;
    u8 pad78[0x0C];
    EffectVec rotation;
    EffectVec rotationStep;
} S_draw_fading_effect_copies_source;

/* Stack frame handed to draw_object by the chained-effect drawers (offsets are
 * the ones draw_object reads): rotation +0x18, position +0x24, scale +0x30,
 * matrix +0x34, model +0x64, alpha +0x70, acquired object +0x80. The two
 * trailing vectors are the running stepped position/rotation the chain walks. */
typedef struct {
    u8 pad00[0x18];
    EffectVec rotation;
    EffectVec position;
    f32 scale;
    f32 matrix[3][4];
    s32 model;
    s32 unused68;
    s32 unused6C;
    u8 alpha;
    u8 pad71[0x0F];
    s32 object;
    u8 pad84[0x0C];
    EffectVec steppedPosition;
    u8 pad9C[4];
    EffectVec steppedRotation;
    u8 padAC[4];
} S_draw_fading_effect_copies_frame;

/* ---- actor turn state (update_actor_turn_state) --------------------- */

/* Plain 3-float world vector (a position), as distance_between_points and
 * yaw_between_points take. */
typedef struct {
    f32 x, y, z;
} ActorTurnVec3;

/* Per-actor yaw-turn state, pointed to by the actor node at +0x6C:
 *   state         turn phase 0..4 (see update_actor_turn_state)
 *   savedYaw      actor yaw captured when the turn started (case 0)
 *   turnDirection 0/1: which way the actor is turning (case 4 snap side)
 *   snapMode      nonzero: skip stepping, snap straight to savedYaw +/- offset */
typedef struct {
    s32 state;
    f32 savedYaw;
    s32 turnDirection;
    s32 padC;
    s32 snapMode;
} ActorTurnState;

/* Actor node driven by update_actor_turn_state: current yaw at +0x1C,
 * world position at +0x24, turn state pointer at +0x6C. */
typedef struct {
    u8 pad00[0x1C];
    f32 yaw;
    u8 pad20[0x24 - 0x20];
    ActorTurnVec3 position;
    u8 pad30[0x6C - 0x30];
    ActorTurnState *turnState;
} ActorTurnNode;

/* Sound/context object an actor entry points at (+0x0C); the byte at +0x28
 * selects which sound variant plays (3 = the 0x14C sound). */
typedef struct {
    u8 pad00[0x28];
    u8 soundType;
} ActorTurnSoundInfo;

/* ---- actor lowering behaviour (update_actor_lowering_sequence) ---- */

/* State for an actor that lowers its height (position.y) once and stops:
 *   state          0 = copy spawn position, 1 = armed, 2 = lowering, 3 = done
 *   savedPosition  actor position captured in state 0 (y is the spawn height)
 *   targetHeight   height to lower to; checked against each step in state 2
 *   soundVoice     looping voice started in state 1, stopped when lowered */
typedef struct {
    s32 state;
    EffectVec savedPosition;
    f32 targetHeight;
    s32 soundVoice;
} ActorLoweringState;

/* Actor node driven by the lowering behaviour: world position at +0x24
 * (y at +0x28 is the height being lowered), lowering state at +0x6C,
 * behaviour id at +0x7A (0x7F lowers part-way immediately in state 0),
 * flags at +0x7E (bit 0 cleared when lowering starts/finishes a step). */
typedef struct {
    u8 pad00[0x24];
    EffectVec position;
    u8 pad30[0x6C - 0x30];
    ActorLoweringState *loweringState;
    u8 pad70[0x7A - 0x70];
    s16 behaviourId;
    u8 pad7C[2];
    u16 flags;
} ActorLoweringNode;

/* Entry handed to the lowering update: the actor node is at +8. */
typedef struct {
    u8 pad00[8];
    ActorLoweringNode *actor;
} ActorLoweringEntry;

/* Actor entry handed to the turn update through the actor table:
 *   actor     actor node being turned
 *   soundInfo sound/context object for the turn sounds
 *   actorId   model/actor id; 0x1A6 is the special case that never starts
 *             a turn from idle and gets its own sound in case 1 */
typedef struct {
    u8 pad00[8];
    ActorTurnNode *actor;
    ActorTurnSoundInfo *soundInfo;
    u8 pad10[0x14 - 0x10];
    s16 actorId;
} ActorTurnEntry;

/* Menu text value (prefix): points at storage whose numeric type is given by valueType:
 * 0=u8, 1=s8, 2=u16, 3=s16, 4=u32 (read as s32 then corrected by +2^32 when negative),
 * 5=s32, 6=u64, 7=s64, 8=f32. The full menu TextValue continues at +8 with u16 flags,
 * s16 digits, f32 mask/high/low and a choices pointer. */
typedef struct {
    void *data;
    u32 valueType;
} TextValueRef;

/* ---- actor body / actor node (gBody / gActor) ----------------------- */

/* Current actor's body transform, pointed to by gBody:
 *   rotation  three angles in degrees at +0x18 (pitch, yaw at +0x1C, roll);
 *             the teleport helpers set yaw to a random 0..359 value
 *   position  world position at +0x24, fed to build_rotation_matrix */
typedef struct {
    u8 pad00[0xC];
    f32 velocity[3];
    f32 rotation[3];
    f32 position[3];
} ShadowmanActorBody;

/* Current actor node, pointed to by gActor (the node set_current_actor
 * loads from the actor entry at +0x6C). Fields used by the teleport and
 * attack setup helpers:
 *   mode          +0x38 byte: behaviour variant; values 1/2/3 select
 *                 attack animations in the teleport-attack setups
 *   attackType    +0x3B byte passed to commit_actor_attack
 *   flags         +0x44 / +0x48 bitfields (setup sets/clears bits 2 and 1
 *                 of the first and bit 6 of the second)
 *   field94       +0x94 short, set to 200 by the teleport-attack setup
 *   field96       +0x96 short, set to a random 255..510 there
 *   field9A       +0x9A short, set to 1 there
 *   teleportRange +0x9E short (200); the teleport helper takes
 *                 random_next() % teleportRange as its forward offset
 *   position      +0x70 current position (teleport helper target);
 *                 the B0 triple below is a second saved position
 *   teleportHome  +0x90 short toggle: 0 = next teleport lands at a random
 *                 spot, 1 = next teleport returns to savedPosition (the
 *                 random-spot helpers set it, the home helpers clear it)
 *   teleportTimer +0xA0 short countdown to the next teleport, reloaded
 *                 with a random delay by every teleport helper
 *   savedPosition +0xB0 home position triple, saved from the body before
 *                 teleporting and copied into position by the home helpers
 *   basePosition  +0xBC position triple the teleport offset is added to
 *   fieldD4       +0xD4 float, set to a random 127..637 there */
typedef struct {
    u8 pad00[0x20];
    /* Pending goal node (+0x20): update_actor_attack_or_move_to_goal_node copies it into the
     * actor's target-node slots when it is not -1. */
    s16 pendingGoalNode;
    u8 pad22[0x2C - 0x22];
    u16 savedYaw;
    u8 pad2E[0x38 - 0x2E];
    u8 mode;
    u8 pad39[2];
    u8 attackType;
    u8 pad3C[4];
    u8 weaponIndex;
    u8 pad41[3];
    s32 flags44;
    s32 flags48;
    u8 pad4C[0xE];
    u16 field5A;
    u8 pad5C[0x70 - 0x5C];
    f32 position[3];
    u8 pad7C[0x90 - 0x7C];
    u16 teleportHome;
    s16 field92;
    s16 field94;
    s16 field96;
    u8 pad98[2];
    s16 field9A;
    s16 field9C;
    s16 teleportRange;
    s16 teleportTimer;
    s16 fieldA2;
    u16 fieldA4;
    s16 fieldA6;
    u8 padA8[8];
    f32 savedPosition[3];
    f32 basePosition[3];
    u8 padC8[0xC];
    f32 fieldD4;
    u8 padD8[0x108 - 0xD8];
    s32 soundHandle;
} ShadowmanActorNode;

/* ---- actor vertical-advance behaviour (advance_actor_to_target) --- */

/* Behaviour state at actor+0x6C: tick age (0 on the first step, when the
 * current position is captured) and the position captured then, restored
 * when the actor reaches its trigger volume or times out. */
typedef struct {
    s32 age;
    EffectVec savedPosition;
} ActorAdvanceState;

/* Actor node driven by advance_actor_to_target: verticalStep at +0x10 is
 * decremented by the frame delta and added to position.y each step;
 * world position at +0x24; behaviour state at +0x6C. */
typedef struct {
    u8 pad00[0x10];
    f32 verticalStep;
    u8 pad14[0x10];
    EffectVec position;
    u8 pad30[0x3C];
    ActorAdvanceState *advanceState;
} ActorAdvanceNode;

/* Entry handed to advance_actor_to_target: actor node at +8, actor id
 * (+0x14; ids 0x3A/0x3B trigger the wanted-id callback below). */
typedef struct {
    u8 pad00[8];
    ActorAdvanceNode *actor;
    u8 pad0C[8];
    u16 actorId;
} ActorAdvanceEntry;

/* ROM asset archive descriptor, one per archive blob in the cartridge ROM.
 * Initialised by init_asset_archives at startup (called from start_unpack_thread_and_alloc_buffers
 * before the audio thread is created):
 *   base       cartridge ROM address (0xB0.../0xB1...) of the archive blob;
 *              loaders index it as base + entryId * 12 (see asset_length)
 *   entryCount number of entries in the archive
 * The loaders (load_model_from_archive, load_texture_bank, get_anim_track,
 * asset_length, ...) take the descriptor's address. Separate globals stay
 * separate symbols here - do not fold one into a neighbouring descriptor. */
typedef struct {
    void *base;
    s32 entryCount;
} AssetArchive;

/* Partner object moved by update_timed_partner_state: position Vec3 at +0x24,
 * rotation bytes at +0x34 (passed to transform_vector), gate flag s16 at +0x7A. */
typedef struct TimedStatePartner44924 {
    u8 pad0[0x24];
    f32 x, y, z;
    u8 pad30[4];
    u8 rotation[0x46];
    s16 flag;
} TimedStatePartner44924;
/* State object for update_timed_partner_state: state id at +8, partner pointer at +0xC,
 * movement limit at +0x18, tick accumulator at +0x38. The pad at +0x1C holds the
 * countdown timer fields at +0x30/+0x34 used by tick_countdown_timer. */
typedef struct TimedState44924 {
    u8 pad0[8];
    s32 state;
    TimedStatePartner44924 *partner;
    u8 pad10[8];
    s32 limit;
    u8 pad1C[0x1C];
    s32 accumulator;
} TimedState44924;

/* Chunked asset stream (0x2C bytes): the decompressed view of one archive
 * entry, read one byte at a time by stream_read_byte. Data comes in
 * 0x4000-byte blocks; block index = position >> 14, offset = position & 0x3FFF.
 *   position     current uncompressed position (stream_seek_to writes it)
 *   length       total uncompressed size; position >= length is end of stream
 *   flags        open flags (+0x0C); bit 1 set means close_stream frees the
 *                four owned allocations below
 *   blockTable   per-block table: in chunked mode entry [block] is the
 *                chunk's cartridge address, in raw mode entry [0] is the
 *                file offset the raw blocks are DMAed from (past an 8-byte header)
 *   mode         0 = chunked coded blocks, 1 = raw blocks DMAed straight in
 *   unpackState  decompressor state handed to unpack_chunk_checked
 *   blockBuffer  the 0x4000-byte block currently loaded
 *   currentBlock index of the block loaded in blockBuffer
 *   unpackScratch second decompressor scratch pointer handed to unpack_chunk_checked
 */
#define STREAM_BLOCK_SIZE 0x4000
#define STREAM_MODE_CHUNKED 0
#define STREAM_MODE_RAW 1
#define STREAM_EOF_BYTE 0xFF
#define CHUNK_MAGIC_RNX_V1 0x524E5801
#define CHUNK_MAGIC_RNC_V1 0x524E4301
#define CHUNK_MAGIC_RNC_V2 0x524E4302
#define CHUNK_MAGIC_FILL 0x46494C4C
#define CHUNK_MAGIC_RNX_V2 0x524E5802

typedef struct ChunkedStream {
    s32 unk00;
    u32 position;
    u32 length;
    s32 flags;
    s32 unk10;
    s32 *blockTable;
    s32 mode;
    s32 unpackState;
    u8 *blockBuffer;
    u32 currentBlock;
    s32 unpackScratch;
} ChunkedStream;

/* TLB page-group node (0x18 bytes) in the page-manager's singly linked list,
 * headed by the sentinel gPageNodeListHead:
 *   next      next group in the list (the head's next is the first real group)
 *   basePage  first page number of the group (message address >> 12)
 *   pageCount number of bytes in slotList
 *   slotList  TLB slot indices, one byte per page; 0xFF = free/unused slot.
 *             Each used slot's page record lives at gTlbPageNodes + slot*16
 *             (release_tlb_slot_page, which also reads the word at +8 and the
 *             slot byte at +0xB of that record). */
typedef struct TlbPageGroup TlbPageGroup;
struct TlbPageGroup {
    TlbPageGroup *next;
    u16 basePage;
    u16 pageCount;
    u32 field08;
    u32 field0C;
    u8 *slotList;
};

/* Thread control block handed to resume_thread and the exception handlers.
 * Offsets worked out from init_thread_control_block and the handlers:
 *   0x12  state       s16, set to 2 (runnable) by the fault handlers before resume_thread
 *   0x14  id          s32, create_thread's thread-id argument (1 = first/main thread)
 *   0x38  field38     s64, zeroed at creation; handle_unexpected_exception saves
 *                     gUnexpectedExceptionCount here when restarting thread 1
 *   0x11C entryPoint  saved thread entry PC (init stores the entry function here;
 *                     the unexpected-exception handler resets it to restart the thread)
 *   0x120/0x12C       saved-context words cleared on that restart
 */
typedef struct ThreadControlBlock {
    u8 pad00[0x12];
    s16 state;
    s32 id;
    u8 pad18[0x20];
    s64 field38;
    u8 pad40[0xDC];
    void *entryPoint;
    s32 field120;
    u8 pad124[8];
    s32 field12C;
} ThreadControlBlock;

/* SP task descriptor (0x40 bytes) copied by make_physical_sp_task_copy into a
 * static buffer and DMAed by load_sp_task to the last 0x40 bytes of SP DMEM
 * (0x04000FC0); the microcode it points at is DMAed to SP IMEM (0x04001000).
 * Fields the loaders use:
 *   flags     +0x04 bit0: take fields at +0x38/+0x3C as the +0x18/+0x1C pair
 *             (and clear bit0 in the caller's original task)
 *             bit2: reload +0x10 from the word at (original +0x38) + 0xBFC,
 *             read uncached (0xA0000000 | addr)
 *   ucode     +0x08 microcode in DRAM (physical addr taken by sp_dma_transfer)
 *   ucodeSize +0x0C microcode length in bytes
 *   field10   +0x10 pointer word made physical in the copy; see flags bit2
 *   field18/field1C +0x18/+0x1C pair overwritten from field38/field3C when
 *             flags bit0 is set
 * The remaining words are pointer/length pairs made physical by
 * make_physical_sp_task_copy (+0x20/+0x28/+0x2C/+0x30/+0x38) or untouched
 * here; their individual meanings are not known from the loaders. */
typedef struct SpTaskLoadCopy {
    s32 type;
    s32 flags;
    void *ucode;
    s32 ucodeSize;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
} SpTaskLoadCopy;

/* SP memory-map addresses the task loader uses. */
#define SP_DMEM_TASK_ADDR 0x04000FC0 /* last 0x40 bytes of SP DMEM */
#define SP_IMEM_ADDR      0x04001000 /* SP IMEM start (ucode entry point) */

/* ---- level sector BSP tree (get_sector_at_point) ------------------ */

/* Point/vector in level space, relative to gLevelOrigin. */
typedef struct {
    f32 x, y, z;
} LevelSectorVec3;

/* Splitting plane of a sector BSP node: a point is on the front side
 * when x*px + y*py + z*pz + offset > 0, on the back side otherwise. */
typedef struct {
    f32 x, y, z;
    f32 offset;
} LevelSectorPlane;

/* One node of the level's sector BSP tree. frontChild/backChild are
 * indexes into the node table; a negative value ends the walk and
 * ~value is the sector (leaf) index. */
typedef struct {
    s16 planeIndex;
    s16 frontChild;
    s16 backChild;
    s16 pad06[14];
} LevelSectorNode;

/* Level model holding the sector planes table. */
typedef struct {
    u8 pad00[0x1C];
    LevelSectorPlane *planes;
} LevelSectorModel;

/* Current level (gCurrentLevel): sector BSP nodes plus the model that
 * owns the planes those nodes refer to. */
typedef struct {
    s32 unk00;
    LevelSectorNode *nodes;
    u8 pad08[0xC];
    LevelSectorModel *model;
} LevelSectorTree;

/* ---- object-type motion script step (run_object_type_motion_step) -- */

/* Motion state held by an object-type table entry: the current motion id
 * of each of the three start_motion slots (slot*2 bytes into the state,
 * -1 = none), and the motion-data pointer word at +0x34 that start_motion
 * uses as the base of its per-motion texture-entry table. */
typedef struct {
    s16 slot0Motion;
    s16 slot1Motion;
    s16 slot2Motion;
    u8 pad06[0x2E];
    s32 motionData;
} ObjTypeMotionState;

/* One entry (0x14 bytes) of gObjectTypeTable, indexed by a motion script
 * step's objectTypeIndex: the object start_motion animates, its motion
 * state, and a trailing word this step does not read. */
typedef struct {
    u8 pad00[8];
    void *object;
    ObjTypeMotionState *motionState;
    s32 unk10;
} ObjTypeTableEntry;

/* One 5-word step of the object-type motion script handed to
 * run_object_type_motion_step, which returns the next step:
 *   opcode          dispatch word, read by the caller, not here
 *   objectTypeIndex index into gObjectTypeTable
 *   motionId        new motion started in slot 2
 *   motionArg       passed through to start_motion as its arg4
 *   motionData      stored into the entry's motion state at +0x34 */
typedef struct {
    s32 opcode;
    s32 objectTypeIndex;
    s32 motionId;
    s32 motionArg;
    s32 motionData;
} ObjTypeMotionStep;

/* Quaternion in the game's [w, x, y, z] layout (euler_triple_to_quaternion
 * stores cos in w and sin in the axis component). */
typedef struct {
    f32 w, x, y, z;
} Quaternion;

/* Libultra-style audio filter chain types (unique Audio* names: some matched
 * sources define their own local ALFilter/ALEnvMixer copies). */
typedef struct AudioParam AudioParam;
struct AudioParam {
    AudioParam *next;
};
typedef struct AudioFilter AudioFilter;
struct AudioFilter {
    AudioFilter *source;
    void *handler;
    s32 (*setParam)(AudioFilter *, s32, void *);
};
typedef struct AudioEnvMixer AudioEnvMixer;
struct AudioEnvMixer {
    AudioFilter *source;
    void *handler;
    s32 (*setParam)(AudioFilter *, s32, void *);
    u8 pad0C[8];
    void *state;
    s16 pan;
    s16 volume;
    s16 cvolL;
    s16 cvolR;
    s16 dryamt;
    s16 wetamt;
    u16 lratl;
    s16 lratm;
    s16 ltgt;
    u16 rratl;
    s16 rratm;
    s16 rtgt;
    s32 delta;
    s32 segEnd;
    s32 first;
    AudioParam *ctrlList;
    AudioParam *ctrlTail;
    AudioFilter **sources;
    s32 motion;
};
#define AUDIO_FILTER_SET_SOURCE 1
#define AUDIO_FILTER_ADD_UPDATE 3
#define AUDIO_FILTER_RESET 4
#define AUDIO_FILTER_SET_PITCH 7
#define AUDIO_FILTER_SET_UNITY_PITCH 8
#define AUDIO_FILTER_START 9

/* Libultra resampler filter (al_resampler_param / its pull handler):
 * the AudioFilter header (source at +0x00, setParam at +0x08), then the
 * resample state at +0x14 and the pitch-ratio word at +0x18 (read as f32
 * by the pull handler and initialised to 1.0; SET_PITCH stores the raw
 * param word there). upitch (+0x1C) is the unity-pitch flag, delta
 * (+0x20) the sample-position accumulator, first (+0x24) marks the first
 * sample after a reset, ctrlList/ctrlTail (+0x28/+0x2C) hold queued
 * ALParam updates, motion (+0x30) is set by START and cleared by RESET. */
typedef struct AudioResampler AudioResampler;
struct AudioResampler {
    AudioFilter *source;
    void *handler;
    s32 (*setParam)(AudioFilter *, s32, void *);
    u8 pad0C[8];
    void *state;
    s32 pitchRatio;
    s32 unityPitch;
    s32 delta;
    s32 first;
    AudioParam *ctrlList;
    AudioParam *ctrlTail;
    s32 motion;
};

/* ---- sprite record pool (alloc_sprite_record) --------------------- */

/* One queued sprite record (0x1C bytes) carved out of a sprite buffer
 * block and filled by queue_sprite/queue_sprite_quad/queue_sprite_rect. */
#define SPRITE_RECORD_SIZE 0x1C
#define SPRITE_RECORDS_PER_BLOCK 0x100
/* 8-byte block header + 256 records of 0x1C bytes. */
#define SPRITE_BLOCK_SIZE 0x1C08

/* Header of a sprite buffer block allocated by alloc_buffer(SPRITE_BLOCK_SIZE):
 *   next       next (newer) block in the list headed by gSpriteListHead;
 *              NULL on the newest block, gSpriteCurrentBlock
 *   capacity   records per block (SPRITE_RECORDS_PER_BLOCK)
 *   usedCount  records handed out so far from this block (starts at 1:
 *              the first record is returned when the block is allocated)
 * Records follow the header at +8, SPRITE_RECORD_SIZE apart. The pool
 * cursor gSpriteNextRecord points at the next free record in the current
 * block and is NULL when that block is full. */
typedef struct SpriteBufferBlock SpriteBufferBlock;
struct SpriteBufferBlock {
    SpriteBufferBlock *next;
    s16 capacity;
    u16 usedCount;
};

/* One 0x1C-byte DBOX record from the level stream (array at
 * gCurrentLevel+0xC, count at gCurrentLevel+0x22, read by
 * stream_level_dboxes): two shorts, then six floats whose individual
 * axis roles are not yet pinned down. */
typedef struct {
    s16 unk00;
    s16 unk02;
    f32 values[6];
} LevelDboxRecord;

/* Bit-reader state for the archive decompressor (unpack_stream and helpers):
 *   bitsRemaining bits left in bitBuffer; 0 triggers a refill of the next
 *                 four stream bytes (16 bits consumed, in advances by 2)
 *   in            next unconsumed compressed byte; out/end bound the
 *                 decompressed output (written by unpack_stream)
 *   bitBuffer     little-endian refill word, read LSB-first
 *   tables        the three Huffman decode tables rebuilt per block
 *                 (literal run length, match distance, match length) */
typedef struct BitReaderState {
    u8 bitsRemaining;
    u8 pad01[3];
    u8 *in;
    u8 *out;
    u8 *end;
    u32 bitBuffer;
    u8 literalTable[0x100];
    u8 distanceTable[0x100];
    u8 matchLengthTable[0x100];
} BitReaderState;

/* Effect owner ticked by tick_effect_owner (the object update_effect and
 * finish_expired_effect step): type at +8, lifeRemaining at +0x30 counted
 * down by the frame delta and clamped at 0 (finish_expired_effect stops the
 * looped sound when it expires), state index at +0x44 into the type's state
 * table, world velocity at +0x6C (velocity.y is the field gravity decays). */
typedef struct EffectTickState EffectTickState;
struct EffectTickState {
    u8 pad00[0x33];
    u8 moveFlags;
    u8 pad34[0x1C];
};
typedef struct EffectTickClass EffectTickClass;
struct EffectTickClass {
    u8 pad00[8];
    EffectTickState *states;
};
typedef struct EffectTickOwner EffectTickOwner;
struct EffectTickOwner {
    u8 pad00[8];
    EffectTickClass *type;
    void *ownedBlock; /* +0x0C auxiliary heap block owned by this effect subtype (e.g. trail history), freed on expiry */
    u8 pad10[0x20];
    f32 lifeRemaining;
    u8 pad34[0x10];
    s32 state;
    u8 pad48[0x24];
    EffectVec velocity;
};

/* One palette-cycle slot (12 bytes, 8 slots at gPaletteCycleSlots): four
 * bytes and a doubled s16 are loaded from the level stream by
 * load_palette_cycle_slots; reset_palette_cycle_slots zeroes byte0/+6/+0xA
 * and sets +8 to 1 before the load (runtime fields keep those defaults). */
typedef struct PaletteCycleSlot PaletteCycleSlot;
struct PaletteCycleSlot {
    s8 byte0;
    s8 byte1;
    s8 byte2;
    s8 byte3;
    s16 streamValue;
    s16 field06;
    s16 field08;
    s16 field0A;
};

/* 4x4 single-precision matrix, row-major (each row is four consecutive
 * floats). transform_by_matrix_column reads column 0/1/2 plus the
 * translation row, i.e. it applies the transposed matrix to a point. */
typedef struct {
    f32 m[4][4];
} Matrix4f;

/* ---- motion transform (transform_motion_point) --------------------- */

/* One motion transform (0x40 bytes): a 3x3 matrix plus the translation
 * applied after it. transform_motion_point computes, for input point p,
 *   out.x = p.x*m[0][0] + p.y*m[0][1] + p.z*m[0][2] + translation.x
 * (and likewise for y/z with rows 1/2). */
typedef struct {
    f32 matrix[3][3];
    f32 translation[3];
    u8 pad30[0x10];
} MotionTransform;

/* Video viewport configuration at gViewportConfig (0x800597B0): the two
 * heap ranges carved for the display buffers at startup
 * (setup_framebuffers_and_video_mode), and the current video resolution
 * index at +8 (the same word other code knows as gVideoResolutionIndex,
 * reset to -1 before the video mode is re-applied). */
typedef struct {
    s32 firstCarvedRange;
    s32 secondCarvedRange;
    s16 resolutionIndex;
} ViewportConfig;

/* Object owning a motion-transform table, pointed to at +0x40 (the
 * camera-motion and actor-motion objects callers pass to
 * transform_motion_point). */
typedef struct {
    u8 pad00[0x40];
    MotionTransform *transforms;
} MotionTransformOwner;

/* ---- falling object behaviour (update_falling_object_yaw) ------- */

/* Behaviour state for a falling object: savedYaw at +4 tracks the actor's
 * yaw while the fall is inactive; while falling, the yaw advances until it
 * passes savedYaw plus a ROM limit constant. */
typedef struct {
    s32 pad00;
    f32 savedYaw;
} FallingObjectState;

/* Actor node driven by update_falling_object_yaw: yaw at +0x1C (the same
 * slot the turn behaviours use), behaviour state pointer at +0x6C. */
typedef struct FallingObjectActor FallingObjectActor;
struct FallingObjectActor {
    u8 pad00[0x1C];
    f32 yaw;
    u8 pad20[0x6C - 0x20];
    FallingObjectState *state;
};

/* Entry handed to update_falling_object_yaw: actor node at +8. */
typedef struct {
    u8 pad00[8];
    FallingObjectActor *actor;
} FallingObjectEntry;

/* One entry (0x50 bytes) of gObjectRecordTable, walked by
 * update_object_records: the word at +0xC is the owner object handed to
 * dispatch_owner_record_tasks (kept s32 here to preserve the ROM layout;
 * 0 = no owner, entry skipped). */
typedef struct ObjectRecordEntry {
    s32 pad00[3];
    s32 owner;
    s32 pad10[16];
} ObjectRecordEntry;

/* One step (0x10 bytes) of a camera-offset script, eaten by
 * run_camera_offset_step which returns the next step: axis (0=X, 1=Y, 2=Z)
 * selects which timed camera offset to set, offset is its magnitude and
 * duration its starting timer value (counted down per frame by
 * apply_camera_offset). The leading word is the dispatch opcode the caller
 * reads to pick this handler; this step does not read it. */
typedef struct CameraOffsetStep {
    s32 opcode;
    s32 axis;
    f32 offset;
    s32 duration;
} CameraOffsetStep;

/* ---- menu page / item list (resolve_current_menu_item) ------------ */

/* One menu item (0x3C bytes) in a page's item list: flags at +0x1E
 * (draw: 1/0x10 positioning, 0x80 dim-when-unselected, 0x100 hidden
 * unless a button-code toggle is on; activate: 2 finish, 4 cancel,
 * 8 transition), value at +0x28, onActivate at +0x2C and nextMenu at
 * +0x30 (see activate_menu_item, whose local MenuItem/TextLine copies
 * describe the same record), and next item in the list at +0x34. */
typedef struct ShadowmanMenuItem ShadowmanMenuItem;
struct ShadowmanMenuItem {
    u8 pad00[0x1E];
    u16 flags;
    u8 pad20[0x14];
    ShadowmanMenuItem *next;
    u8 pad38[4];
};

/* Menu page (gMenuState+0x28 current / +0x30 incoming): first item of
 * the list at +4, the resolved current item cached at +8, and the
 * selected item's index into the list at +0x15 (-1 = none resolved). */
typedef struct {
    u8 pad00[4];
    ShadowmanMenuItem *firstItem;
    ShadowmanMenuItem *currentItem;
    void *spriteList;
    s16 textX;
    s16 textY;
    u8 flags;
    s8 selectedIndex;
} ShadowmanMenuPage;

/* Current actor (gActor) fields used by set_actor_state:
 *   stateId   +0x3B byte: current actor state/action id (the same slot
 *             ShadowmanActorNode calls attackType); set_actor_state(newState)
 *             writes it unless flags44 bit 0x10000000 is set
 *   field3D   +0x3D byte: set to 0x28 when the state changes
 *   field3E   +0x3E byte: cleared when the state changes
 *   flags44   +0x44 bitfields: bit 0x10000000 blocks set_actor_state,
 *             bit 0x400 is cleared by every successful call
 *   field6C   +0x6C f32: reset to the ROM constant at 0x213F40 on every call */
typedef struct {
    u8 pad00[0x3B];
    u8 stateId;
    u8 pad3C;
    s8 field3D;
    s8 field3E;
    u8 pad3F[0x44 - 0x3F];
    s32 flags44;
    u8 pad48[0x6C - 0x48];
    f32 field6C;
} SetActorStateActor;

/* 3x4 transform (48 bytes): a row-major 3x3 rotation in rotation[3][3]
 * followed by translation[3], the fourth row multiply_3x4_matrices reads
 * through the flat 12-float layout. gYawMatrix at 0x8002D390 is one (48 bytes
 * up to gZRotationMatrix); transform_vec3 reads only the 3x3 part. */
typedef struct {
    f32 rotation[3][3];
    f32 translation[3];
} Matrix3x4;

/* Actor node behind the random sound-variant behaviour (play_random_actor_sound_variant):
 * the s16 state/behaviour id at +0x7A (the same slot the sound-trigger and
 * lowering behaviours switch on) must be 0 for the sound to play. */
typedef struct {
    u8 pad00[0x7A];
    s16 state;
} ActorSoundVariantActor;

/* Entry handed to play_random_actor_sound_variant: actor node at +8. */
typedef struct {
    u8 pad00[8];
    ActorSoundVariantActor *actor;
} ActorSoundVariantEntry;

/* ---- actor position-capture behaviour ---------------------------- */

/* Behaviour state at actor+0x6C for the actors that capture their world
 * position when a phase starts (update_actor_saved_position_sound, which
 * also stores its sound handle at +0x1C, and update_actor_position_capture):
 * the position's y/z components truncated to integers, the full position
 * copied into savedPosition, and the counter at +0x18 cleared. */
typedef struct {
    s32 phase;
    s32 capturedPosY;
    s32 capturedPosZ;
    EffectVec savedPosition;
    s32 counter;
    s32 soundHandle;
} ActorPositionCaptureState;

/* Actor node driven by the position-capture behaviours: world position
 * at +0x24, capture state at +0x6C. */
typedef struct {
    u8 pad00[0x24];
    EffectVec position;
    u8 pad30[0x3C];
    ActorPositionCaptureState *captureState;
} ActorPositionCaptureNode;

/* Entry handed to the position-capture behaviours: actor node at +8. */
typedef struct {
    u8 pad00[8];
    ActorPositionCaptureNode *actor;
} ActorPositionCaptureEntry;

/* Audio synth driver as samples_for_duration reads it: the synth's
 * output sample rate (samples per second) at +0x44, converted to float
 * and multiplied by a microsecond duration to get a sample count.
 * The same offset/field is Synth.outputRate in set_fx_delay_param. */
typedef struct {
    u8 pad00[0x44];
    s32 outputRate;
} SamplesDurationSynth;

/* Audio synth driver (_collect_p_voices' view of Synth; run_synth_frame
 * defines its own fuller Synth locally):
 *   voices        +0x04 list head (&synth->voices is passed to alLink) of
 *                 the collected voices
 *   pendingVoice  +0x14 head of the voices queued during rendering;
 *                 alUnlink advances this head as each voice is moved */
typedef struct {
    void *unk00;
    void *voices;
    u8 pad08[0xC];
    void *pendingVoice;
} SynthVoiceLists;

/* Behaviour phase state pointed to at actor+0x6C: only its first word,
 * the phase, is read/written by update_actor_behaviour_phase. */
typedef struct {
    s32 phase;
} BehaviourPhaseState;

/* Actor node for update_actor_behaviour_phase: behaviour state at +0x6C. */
typedef struct {
    u8 pad00[0x6C];
    BehaviourPhaseState *state;
} BehaviourPhaseActor;

/* Entry handed to update_actor_behaviour_phase: actor node at +8. */
typedef struct {
    u8 pad00[8];
    BehaviourPhaseActor *actor;
} BehaviourPhaseEntry;

/* ---- camera object / camera motion (gCamera / gCameraMotion) ----- */

/* Camera object whose pointers the default-camera globals save
 * (save_current_camera_pointers_as_defaults stores these fields into
 * gDefaultCameraObject/gDefaultCameraTextureBuffer; the camera object
 * is freed/repointed by restore_default_camera_pointers):
 *   cameraObject   +0x64 object owning the camera texture-heap slots
 *   textureBuffer  +0x80 buffer whose texture-heap slots are freed too
 * Declare `extern ShadowmanCameraObject gCamera;` locally in a file. */
typedef struct ShadowmanCameraObject {
    u8 pad00[0x64];
    void *cameraObject;
    u8 pad68[0x18];
    void *textureBuffer;
} ShadowmanCameraObject;

/* Camera-motion object: motionObject (+0x48) and motionBuffer (+0x4C)
 * are the two pointers saved into gDefaultCameraMotionObject/
 * gDefaultCameraMotionBuffer and freed/restored alongside the camera.
 * Declare `extern ShadowmanCameraMotion gCameraMotion;` locally. */
typedef struct ShadowmanCameraMotion {
    u8 pad00[0x48];
    void *motionObject;
    void *motionBuffer;
} ShadowmanCameraMotion;

/* Linear bump heap handed to alloc_from_heap (libultra-style audio heaps):
 *   base      start address of the heap storage
 *   nextFree  next free address; alloc_from_heap bumps it by the 16-byte
 *             aligned request (count * itemSize, rounded up) and returns
 *             the old value, or 0 if base+size would be exceeded
 *   size      heap size in bytes (base + size is the end bound) */
typedef struct ShadowmanHeap {
    u32 base;
    u32 nextFree;
    u32 size;
} ShadowmanHeap;

/* TLB page manager counters at gTlbPageManager+4 (9 words), copied as a
 * block by copy_tlb_page_manager_stats for the debug timing display:
 *   faultCount/compressedLoadCount/rawLoadCount  load counts from
 *     handle_tlb_page_fault, lastFaultAddress the page that faulted last
 *   unk14/unk18  counters not yet identified
 *   maxNodeCounter/minNodeCounter/headNodeCounter  per-node use counters
 *     from update_tlb_page_node_counter_stats (manager+0x1C/+0x20/+0x24) */
typedef struct {
    s32 faultCount;
    s32 compressedLoadCount;
    s32 rawLoadCount;
    u32 lastFaultAddress;
    s32 unk14;
    s32 unk18;
    u32 maxNodeCounter;
    u32 minNodeCounter;
    s32 headNodeCounter;
} TlbPageManagerStats;

/* One pooled entity record (0x5C bytes) in gEntityPool: state at +0x00
 * (s16; -1 = free slot, 6 = freshly allocated by find_free_entity_slot
 * callers such as refresh_actor_spawn_entity, which also fills the
 * position floats at +4/+8/+0xC). gEntityPoolCount is the slot count. */
typedef struct {
    s16 state;
    u8 pad02[0x5A];
} EntityPoolSlot;

/* Record configured by apply_record_settings (called through a pointer/table):
 *   value38  +0x38 f32; set from the argument, or from the ROM float default
 *            at 0x217C8C when the argument is 0.0f
 *   byte48   +0x48 s8, byte49 +0x49 s8, byte4A +0x4A u8: three setting bytes
 *   flags50  +0x50 bit0 set on configure (active flag) */
typedef struct S_func_802B6F5C_arg0 {
    u8 pad00[0x38];
    f32 value38;
    u8 pad3C[0xC];
    s8 byte48;
    s8 byte49;
    u8 byte4A;
    u8 pad4B[5];
    u8 flags50;
} S_func_802B6F5C_arg0;

/* ---- sound player voice slots (sndp_free_sound, sndp_alloc_sound) ---- */

/* One voice slot (0x30 bytes) in a sound player's slot array
 * (ShadowmanSndPlayer.slots, allocated by sndp_alloc_sound):
 *   sound    +0x1C sound descriptor pointer; NULL = free slot
 *   priority +0x20 s16 priority set to 5 on allocation
 *   volume   +0x24 f32 volume set on allocation
 *   state    +0x28 s32 voice state: 0 = idle/stopped (alSndpPlay queues
 *            a play event for the current voice only while this is 0,
 *            sndp_sound_state returns it, and sndp_free_sound only frees
 *            a slot whose state is 0); nonzero while the voice is active.
 *            Zeroed by sndp_alloc_sound. */
typedef struct ShadowmanSndSlot {
    u8 pad00[0x1C];
    void *sound;
    s16 priority;
    u8 pad22[2];
    f32 volume;
    s32 state;
    u8 pad2C[4];
} ShadowmanSndSlot;

/* Sound player (the ALSndPlayer other files define locally): an indexed
 * array of voice slots plus the index of the current/target voice.
 *   currentVoice +0x3C slot index the play/pitch/volume events target
 *                (set by sndp_set_sound, read by sndp_sound_state);
 *                -1 = none (sndp_free_sound clears it when freeing
 *                the current voice's slot)
 *   slots        +0x40 array of ShadowmanSndSlot, 0x30 bytes each
 *   slotCount    +0x44 number of slots in the array */
typedef struct ShadowmanSndPlayer {
    u8 pad00[0x3C];
    s32 currentVoice;
    ShadowmanSndSlot *slots;
    s32 slotCount;
} ShadowmanSndPlayer;

/* Libultra VI context (gOsViContext), the display state osViSwapBuffer
 * updates with interrupts masked:
 *   control     +0x00 u16 status/control word; osViSwapBuffer sets bit
 *               0x10 when installing a new framebuffer
 *   frameBuffer +0x04 address of the buffer currently being displayed */
typedef struct ShadowmanOsViContext {
    u16 control;
    u16 pad02;
    void *frameBuffer;
} ShadowmanOsViContext;

/* Pool-light record whose bounding sphere is_light_sphere_visible tests:
 * centre xyz at +4/+8/+0xC and radius at +0x10. */
typedef struct LightSphereRecord {
    u8 pad00[4];
    f32 centerX;
    f32 centerY;
    f32 centerZ;
    f32 radius;
} LightSphereRecord;

/* Intrusive doubly-linked-list node (libultra ALLink shape):
 *   next      next node in the list (reused as the free-list link by
 *             free_list_node once the node is unlinked)
 *   prevSlot  address of the slot that points at this node - either the
 *             list head variable or the previous node's next field - so
 *             unlink_and_free_list_node can splice this node out in O(1) */
typedef struct ListLink ListLink;
struct ListLink {
    ListLink *next;
    ListLink **prevSlot;
};

/* Actor structs shared by table-dispatched actor behaviours (the entry is
 * passed to handlers such as update_lift_trip_platform). */
typedef struct ShadowmanActorInfo {
    u8 pad00[0xC];
    f32 x;          /* 0x0C */
    f32 y;          /* 0x10 */
    f32 z;          /* 0x14 */
    u8 pad18[0x10];
    u8 kind;        /* 0x28 */
    u8 pad29[3];
} ShadowmanActorInfo; /* 0x2C bytes, one gActorInfoTable entry */
typedef struct ShadowmanActorEntity {
    u8 pad00[0x6C];
    void *sequenceState; /* 0x6C */
    u8 pad70[0xA];
    s16 mode;            /* 0x7A */
    u8 pad7C[2];
    u16 flags;           /* 0x7E; bit 0 cleared on sequence advance/contact */
} ShadowmanActorEntity; /* at least 0x80 bytes */
typedef struct ShadowmanActorEntry {
    u8 pad00[8];
    ShadowmanActorEntity *entity; /* 0x08 */
    ShadowmanActorInfo *info;     /* 0x0C */
    void *updateFunc;             /* 0x10 */
    s16 actorId;                  /* 0x14 */
} ShadowmanActorEntry;

/* Type-3 actor object (gType3Object) weapon fields:
 *   currentWeaponIndex  +0x56 weapon model index currently applied
 *   queuedWeaponIndex   +0x57 second model index update_weapon_model_sequence applies later
 *   savedWeaponIndex0/1 +0x58/+0x59 saved primary weapon indices for two saved pairs
 *   savedQueuedWeaponIndex0/1 +0x5A/+0x5B saved queued indices for those pairs
 * The selectors copy a saved pair into the current pair and apply the primary. */
typedef struct Type3ObjectWeaponState {
    u8 pad00[0x56];
    u8 currentWeaponIndex;
    u8 queuedWeaponIndex;
    u8 savedWeaponIndex0;
    u8 savedWeaponIndex1;
    u8 savedQueuedWeaponIndex0;
    u8 savedQueuedWeaponIndex1;
} Type3ObjectWeaponState;

/* One-shot effect particle spawned by spawn_effect_once: life at +0x54
 * counts down to expiry, and motionSlot at +0x6C indexes
 * gOneShotEffectFlags (set on spawn, cleared on expiry by
 * free_expired_one_shot_effect_particle). */
typedef struct OneShotEffectParticle {
    u8 pad00[0x54];
    f32 life;
    u8 pad58[0x6C - 0x58];
    s32 motionSlot;
} OneShotEffectParticle;

/* Sound id remap callback: called by play_sound with a sound id, returns
 * the id to use instead. A NULL slot is skipped. */
typedef s16 (*ShadowmanSoundIdRemap)(s16);

/* One entry (12 bytes) of gSoundTable, indexed by sound id (< 0x1FF):
 *   innerDistSq  squared inner distance used for volume falloff
 *   idRemap1     first optional callback that may rewrite the sound id
 *   idRemap2     second optional callback that may rewrite the sound id
 *                (set_sound_table_id_remap2 writes this slot) */
typedef struct ShadowmanSoundTableEntry {
    s32 innerDistSq;
    ShadowmanSoundIdRemap idRemap1;
    ShadowmanSoundIdRemap idRemap2;
} ShadowmanSoundTableEntry;

/* One hidden button-code (cheat) sequence, 12 bytes: a table of the pad codes to press
 * in order, the gate button that must be held, and how far through the table progress is.
 * There are two of them (gButtonCodeSequences); completing one toggles the matching
 * gButtonCodeToggleFlags slot. See update_button_code_sequences. */
struct ButtonCodeSequenceState {
    s32 *codes;          /* +0x00 code table (s32 pad codes); 0xFFFF ends the sequence */
    u32 pad04;           /* +0x04 not touched by update/reset_button_code_sequences */
    u16 gateMask;        /* +0x08 gate button bit that must match */
    u16 sequenceProgress; /* +0x0A index of the next expected code */
};

/* Music sequencer state at gMusicState (the layout update_music,
 * queue_music_track and is_music_playing_or_queued share):
 *   state         sequencer phase: 0 idle, 1 playing, 2 stopping, 3 stopping, 4 starting
 *   sound         sound-player voice slot for the music stream
 *   command       pending one-shot music command (MusicCommand in update_music), or NULL
 *   stream        stream id opened for the current track
 *   volume        applied output volume; requestedVolume is the target before
 *                 the global volume scaling
 *   loop          1 when the current track loops, 0 for a one-shot command track
 *   track         track currently playing/loaded, -1 = none
 *   queuedTrack   track queued to play next, -1 = none; queuedVolume/fadeTime/
 *                 fadeLeft/repeats are its volume, fade-out time and remaining
 *                 repeats (-1 = loop forever), set by queue_music_track */
typedef struct ShadowmanMusicState {
    u32 state;
    s16 sound;
    u8 pad06[2];
    void *command;
    s32 stream;
    s16 volume;
    s16 requestedVolume;
    s16 loop;
    s16 track;
    s16 queuedTrack;
    u16 queuedVolume;
    s16 fadeTime;
    s16 fadeLeft;
    s16 repeats;
} ShadowmanMusicState;

/* Libultra save filter (al_save_param's setParam handler): the AudioFilter
 * header (source at +0x00, handler at +0x04, setParam at +0x08), then the
 * DRAM output buffer word at +0x14 that param 6 (SET_DRAM) stores into.
 * Param 1 (AUDIO_FILTER_SET_SOURCE) stores the new source filter at +0x00. */
#define AUDIO_FILTER_SET_DRAM 6
typedef struct AudioSaveFilter AudioSaveFilter;
struct AudioSaveFilter {
    AudioFilter *source;
    void *handler;
    s32 (*setParam)(AudioFilter *, s32, void *);
    u8 pad0C[8];
    void *dram;
};

/* Stored channel command (24 bytes), the message layout queue_camera_command
 * builds for the channel handler: type, reply, channel, then three float
 * parameters. queue_stored_camera_command forwards channel + params from
 * this saved copy (type/reply are rebuilt when queued).
 * Declare `extern StoredChannelCommand gStoredChannelCommand;` locally. */
typedef struct StoredChannelCommand {
    s32 type;
    s32 reply;
    s32 channel;
    f32 paramX;
    f32 paramY;
    f32 paramZ;
} StoredChannelCommand;

/* Intrusive doubly-linked list (head/tail pair, e.g. gTlbMappedNodeList):
 * link_list_node appends at the tail, prepend_list_node inserts at the
 * head. Node layout matches the first two words both functions touch;
 * a node's own payload follows at +8 in its owning record. */
typedef struct DoublyLinkedListNode DoublyLinkedListNode;
struct DoublyLinkedListNode {
    DoublyLinkedListNode *next;
    DoublyLinkedListNode *prev;
};
typedef struct {
    DoublyLinkedListNode *head;
    DoublyLinkedListNode *tail;
} DoublyLinkedList;

/* One synth parameter-update record (libultra ALParam): only its first
 * word, the free-list/queue link `next`, is touched while it sits on the
 * driver's free list; the remaining fields are written by the voice
 * setters that allocate it (__alloc_param) before queueing it. */
typedef struct SynthParamRecord SynthParamRecord;
struct SynthParamRecord {
    SynthParamRecord *next;
};

/* Synthesizer driver (gSynthDriver) as __alloc_param reads it: the head
 * of the free parameter-record list at +0x2C. */
typedef struct {
    u8 pad00[0x2C];
    SynthParamRecord *paramFreeList;
} SynthDriverParamList;

/* Header of a packed (RNC/RNX) chunk in the scratch buffer (see
 * unpack_chunk_checked's local PackedChunkHeader for the same layout):
 *   tag              +0x00 chunk magic (e.g. CHUNK_MAGIC_RNC_V1)
 *   unpackedLength   +0x04 decompressed size; unpack_init sets the
 *                    bit-reader's end pointer to output + this
 *   packedLength     +0x08 stored size
 *   expectedChecksum +0x0C checksum of the decompressed data
 * The packed bitstream itself starts at +0x12 (unpack_init points the
 * bit-reader's `in` there). */
typedef struct UnpackChunkHeader {
    u32 tag;
    u32 unpackedLength;
    u32 packedLength;
    u32 expectedChecksum;
    u16 pad10;
    u8 packedData[1];
} UnpackChunkHeader;

/* Menu state machine fields (gMenuState; the menu callbacks take its
 * address): current menu page pointer at +0x28, a pending page at +0x2C
 * (consumed when flags bit 0x40 is set) and the pending next page at
 * +0x30 (consumed when bit 0x20 is set) by rotate_menu_pending_result,
 * stack depth s16 at +0x34, and the flags word at +0x36. Bit 0x100 is
 * the pending-result/transition-in-progress flag the rotator acts on;
 * queue_next_menu_if_not_transitioning sets bits 0x282 (0x200|0x80|0x2)
 * and set_incoming_menu_entry sets 0x488 when queueing at +0x30. */
typedef struct MenuTransitionState {
    u8 pad00[0x28];
    s32 currentMenu;
    s32 pendingMenu;
    s32 pendingNextMenu;
    s16 stackDepth;
    u16 flags;
} MenuTransitionState;
#define MENU_STATE_FLAG_PENDING_TRANSITION 0x100
#define MENU_STATE_FLAG_PENDING_AT_30 0x20
#define MENU_STATE_FLAG_PENDING_AT_2C 0x40

/* One entity-pool light entry (0x5C bytes, in gEntityPool; dispatched by
 * kind at +0 by emit_entity_pool_lights, kind-2 selecting the handler):
 *   kind       +0x00 s16 light kind (kind-2 < 9 dispatched); -1 = free/
 *              inactive slot (deactivate_light_pool_entry sets it)
 *   field02    +0x02 s16, cleared on deactivation
 *   owner      +0x2C s32 owner object pointer (PuzzleEffect.owner);
 *              cleared on deactivation
 *   frameStamp +0x30 s32 frame the light was submitted for; the kind
 *              handlers deactivate the entry when it is stale
 *   field34    +0x34 s32 kind-specific word, cleared on deactivation
 *              only when nonzero */
typedef struct EntityPoolLightEntry {
    s16 kind;
    s16 field02;
    u8 pad04[0x28];
    s32 owner;
    s32 frameStamp;
    s32 field34;
} EntityPoolLightEntry;

/* Looping underwater ambience sound (gUnderwaterSound at 0x8004DF42):
 * update_level_music starts it (play_sound 0x149/0x141) while the player
 * is underwater and stops it on surfacing.
 *   active  nonzero while the loop is running (handle holds its voice)
 *   handle  sound voice handle returned by play_sound (-1 = failed) */
typedef struct {
    s8 active;
    s8 handle;
} UnderwaterSoundState;

/* Sphere-sweep trace state (0xA0 bytes) at gSweepState (0x8006A510; a second
 * copy is kept at 0x8006A5C0 by trace_sweep). Initialised per sweep by
 * init_trace_sweep/init_level_relative_sweep from the segment endpoints and
 * radius, then filled in by the sweep tests on a hit:
 *   start/end   segment endpoints (+0x00/+0x0C); hitPos (+0x80) starts as a
 *               copy of end and is overwritten with the hit position
 *   radius      sweep sphere radius (+0x18); dir (+0x1C) is end-start
 *   fromMin/fromMax/toMin/toMax (+0x28..+0x57) radius-expanded bounds at both
 *               ends, read as float boxes [10..21] by sweep_test_bounds
 *   length/lengthSq/invLengthSq/reach (+0x58..+0x67) segment length, its
 *               square/reciprocal, and length+radius; reach and bestReach
 *               start equal, so bestReach == reach afterwards means no hit
 *   middle/diameter (+0x68/+0x74) segment midpoint and 2*length
 *   hit         +0x78 s32 hit flag (some callers call it active)
 *   bestReach   +0x7C f32 distance along the segment of the closest hit
 *   mesh/tri    +0x8C/+0x90 hit model/world and triangle (target) pointers
 *   planeY      +0x94 hit triangle plane's normal Y
 *   count/t     +0x98/+0x9C collision count cleared on init / hit parameter */
typedef struct {
    f32 start[3];
    f32 end[3];
    f32 radius;
    f32 dir[3];
    f32 fromMin[3];
    f32 fromMax[3];
    f32 toMin[3];
    f32 toMax[3];
    f32 length;
    f32 lengthSq;
    f32 invLengthSq;
    f32 reach;
    f32 middle[3];
    f32 diameter;
    s32 hit;
    f32 bestReach;
    f32 hitPos[3];
    void *mesh;
    void *tri;
    f32 planeY;
    s32 count;
    f32 t;
} ShadowmanSweepState;
