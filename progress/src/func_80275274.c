extern u32 randomNext(void);
extern void set_actor_state(u8);
extern void playSound(s32, s32, s32);
extern void play_actor_anim(s32);
extern u8 set_state_if_anim_done(u8);
extern void reset_actor_attack_state(void);

typedef struct {
    u8 pad0[2];
    s16 unk2;
} Sound80275274;

typedef struct {
    s32 unk0;
    Sound80275274 *unk4;
} Anim80275274;

typedef struct {
    Anim80275274 *unk0;
    u8 pad4[0x34];
} Entry80275274;

typedef struct {
    u8 pad0[0x30];
    Entry80275274 *unk30;
} Model80275274;

typedef struct {
    u8 pad0[0x40];
    u8 unk40;
    u8 pad41[3];
    s32 unk44;
    u8 pad48[0xC];
    u8 unk54;
    u8 pad55[0xB7];
    Model80275274 *unk10C;
} Actor80275274;

typedef struct {
    u8 pad0[0xF];
    u8 unkF;
    u8 pad10[0x5C];
} Weapon80275274;

extern Weapon80275274 gWeaponInfo[];
extern s32 gBody;
extern Actor80275274 *gActor;

s32 func_80275274(s32 arg0, s32 arg1, s32 arg2) {
    u32 roll;
    Anim80275274 *anim;
    Sound80275274 *sound;

    gActor->unk54 = 0xA;
    if (!(gActor->unk44 & 0x1000)) {
        gActor->unk44 |= 0x1000;
        roll = (s32) randomNext() % 100;
        if (gWeaponInfo[gActor->unk40].unkF < roll) {
            set_actor_state(arg2);
            anim = gActor->unk10C->unk30[arg0].unk0;
            if (anim != 0) {
                sound = anim->unk4;
                if (sound != 0) {
                    if (sound->unk2 == -1) {
                        goto fail;
                    }
                    playSound(sound->unk2, gBody + 0x24, 0);
                }
            }
        }
        return 0;
    }
    gActor->unk44 |= 0x1000;
    play_actor_anim(arg0);
    if (set_state_if_anim_done(arg2) != 1) {
fail:
        return 0;
    }
    reset_actor_attack_state();
    gActor->unk44 |= 0x40;
    return 1;
}

