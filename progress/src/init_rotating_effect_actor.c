typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
extern void init_effect_lifetime(void *);
extern u32 random_next(void);
extern f32 random_offset(f32);
typedef struct { f32 x, y, z; } RotVec;
/* Effect actor layout also read by update_smoke_actor (rotation at +0x84,
 * angular speed at +0x90, started flag at +0x51, emission time at +0x60). */
typedef struct {
    char pad0[0x20];
    f32 field_20;
    char pad24[0x10];
    s32 field_34;
    char pad38[0x8];
    s32 field_40;
    char pad44[0xC];
    s8 flag_50;
    s8 started;
    s16 field_52;
    char pad54[0xC];
    f32 emissionTime;
    char pad64[0x20];
    RotVec rotation;
    RotVec angularSpeed;
} RotatingEffectActor;

/**
 * Initialises one rotating effect actor: sets its lifetime from the effect
 * definition (init_effect_lifetime), zeroes the state field at +0x34 and
 * the flags at +0x50/+0x51 (not started), loads the ROM constants at
 * +0x20/+0x60, sets the fields at +0x40 (0x27) and +0x52 (0x13), and gives
 * it a random rotation (each component random_next() % 360) with random
 * angular speeds (random_offset of the ROM scale at 0x216474 per axis).
 * Called through the actor table. The __repair_phase_x temporary and the
 * statement grouping are kept exactly as the match requires.
 */
void init_rotating_effect_actor(void *actor) {
 s32 randomX;
 s32 randomY;
 s32 randomZ;
 f32 scale;
 f32 angularComponent;
f32 __repair_phase_x;
 f32 emissionTimeConst;
 init_effect_lifetime(actor);
 (((RotatingEffectActor *) actor)->field_34)=0;
 (((RotatingEffectActor *) actor)->field_20)=*(f32 *)0x21646C;
 emissionTimeConst=*(f32 *)0x216470;
 (((RotatingEffectActor *) actor)->emissionTime)=emissionTimeConst;
 (((RotatingEffectActor *) actor)->flag_50)=0;
 (((RotatingEffectActor *) actor)->started)=0;
 randomX=random_next(); (((RotatingEffectActor *) actor)->rotation.x)=(f32)(randomX%360);
 randomY=random_next(); (((RotatingEffectActor *) actor)->rotation.y)=(f32)(randomY%360);
 randomZ=random_next(); (((RotatingEffectActor *) actor)->rotation.z)=(f32)(randomZ%360);
 scale=*(f32 *)0x216474;
 angularComponent=random_offset(scale); (((RotatingEffectActor *) actor)->angularSpeed.x)=angularComponent;
 angularComponent=random_offset(scale); (((RotatingEffectActor *) actor)->angularSpeed.y)=angularComponent;
 __repair_phase_x=random_offset(scale);
 (((RotatingEffectActor *) actor)->field_40)=0x27; (((RotatingEffectActor *) actor)->angularSpeed.z)=__repair_phase_x;
 (((RotatingEffectActor *) actor)->field_52)=0x13;
}
