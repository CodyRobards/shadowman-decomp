/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 play_sound();
s32 find_free_entity_slot();
s32 register_actor_spawn();
extern s32 gActiveModelId;
extern void *gCurrentLevel;
extern s32 gFrameCount;
extern s32 gEntityPool;

typedef struct { s16 f0; u8 pad_2[0x2]; f32 f4; f32 f8; f32 fC; f32 f10; f32 f14; f32 f18; s8 f1C; u8 f1D; u8 f1E; u8 pad_1F[0x1]; f32 f20; f32 f24; f32 f28; u8 pad_2C[0x4]; s32 f30; u8 pad_34[0x14]; f32 f48; } PtrRec_var_v1;
/**
 * For the actor reached through ownerNode+8: when its state is 1 it registers the actor's spawn point,
 * switches the state to 0x7F and plays the positional sound; in state 0x7F (and for the active model
 * on the current level) it keeps a pooled entity linked to this node - allocating and initialising a
 * fresh slot at the actor's position if none is linked, otherwise stamping the existing entity with
 * the current frame.
 */
void refresh_actor_spawn_entity(void *ownerNode) {
    f32 sharedFloatConst;
    s16 actorState;
    s32 freeSlot;
    void **entitySlotPtr;
    void *actor;
    void *entity;
    f32 actorPosZ;

    actor = (*(void **)((s8 *)ownerNode + 8));
    actorState = (*(s16 *)((s8 *)actor + 0x7A));
    if ((actorState == 1) || (actorState == 0x7F)) {
        if (actorState != 0x7F) {
            register_actor_spawn(actor, 0x7F);
            (*(s16 *)((s8 *)actor + 0x7A)) = 0x7F;
            play_sound(-1, actor + 0x24, 0);
        }
        entitySlotPtr = (*(void ***)((s8 *)actor + 0x6C));
        if (((*(s8 *)((s8 *)actor + 0x71)) == gActiveModelId) && (gEntityPool == (*(s32 *)((s8 *)gCurrentLevel + 0x10)))) {
            entity = *entitySlotPtr;
            if ((entity == NULL) || ((*(s32 *)((s8 *)entity + 0x2C)) != ownerNode)) {
                freeSlot = find_free_entity_slot();
                if (freeSlot != -1) {
                    sharedFloatConst = *(f32 *)0x202D80;
                    entity = gEntityPool + (freeSlot * 0x5C);
                    *entitySlotPtr = entity;
                    (*(void **)((s8 *)entity + 0x2C)) = ownerNode;
                    ((PtrRec_var_v1 *) entity)->f18 = sharedFloatConst;
                    ((PtrRec_var_v1 *) entity)->f48 = sharedFloatConst;
                    ((PtrRec_var_v1 *) entity)->f20 = (f32) ((PtrRec_var_v1 *) entity)->f4;
                    ((PtrRec_var_v1 *) entity)->f24 = (f32) ((PtrRec_var_v1 *) entity)->f8;
                    ((PtrRec_var_v1 *) entity)->f28 = (f32) ((PtrRec_var_v1 *) entity)->fC;
                    ((PtrRec_var_v1 *) entity)->f4 = *(f32 *)((s8 *)actor + 0x24);
                    ((PtrRec_var_v1 *) entity)->f8 = *(f32 *)((s8 *)actor + 0x28) - *(f32 *)0x202D84;
                    actorPosZ = *(f32 *)((s8 *)actor + 0x2C);
                    ((PtrRec_var_v1 *) entity)->f14 = *(f32 *)0x202D88;
                    ((PtrRec_var_v1 *) entity)->f10 = *(f32 *)0x202D8C;
                    ((PtrRec_var_v1 *) entity)->f0 = 6;
                    ((PtrRec_var_v1 *) entity)->f1C = 0x78;
                    ((PtrRec_var_v1 *) entity)->f1D = 0xC4;
                    ((PtrRec_var_v1 *) entity)->f1E = 0xFF;
                    ((PtrRec_var_v1 *) entity)->fC = actorPosZ;
                    goto block_10;
                }
            } else {
block_10:
                ((PtrRec_var_v1 *) entity)->f30 = (s32) (gFrameCount + 1);
            }
        }
    }
}
