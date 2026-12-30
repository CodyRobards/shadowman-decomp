typedef struct { f32 x, y, z; } V3L;
typedef struct { u8 pad0[0x24]; V3L pos; } ObjL;
typedef struct { u8 pad0[4]; s16 unk4; } SubL;
typedef struct { u8 pad0[0x44]; s32 unk44; u8 pad48[9]; s8 unk51; u8 pad52[0x40]; s16 unk92; u8 pad94[0xE]; s16 unkA2; u8 padA4[0x68]; SubL *unk10C; } PlL;
extern ObjL *gBody;
extern s32 gLevelId;
extern ObjL gCamera;
extern PlL *gActor;
extern s32 gActorTriggerCooldown;
s32 randomNext(void);
void play_actor_anim(s32, s32);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void playSound(s32, void *, s32);
void set_actor_state(s32);
s16 func_802721D8(s32);

void func_8027F07C(void) {
    if (gActor->unkA2 == 0) {
        if (gActor->unk10C->unk4 != 5) {
            gActor->unkA2 = (randomNext() & 0x3F) + 0x3F;
            play_actor_anim(5, 0x64);
        }
    } else {
        gActor->unkA2--;
    }
    if (gLevelId != 0x17 || --gActorTriggerCooldown <= 0) {
        if (distance_within_radius(gCamera.pos.x, gCamera.pos.y, gCamera.pos.z,
                          gBody->pos.x, gBody->pos.y, gBody->pos.z,
                          *(f32 *)0x2148CC) != *(f32 *)0x2148D0) {
            playSound(0x62, &gBody->pos, 0);
            play_actor_anim(1, 0x64);
            gActor->unk92 = 2;
            set_actor_state(3);
        } else if ((s16)(func_802721D8(0xFF) % 200) == 0) {
            playSound(0x62, &gBody->pos, 0);
            play_actor_anim(1, 0x64);
            { PlL *p = gActor; p->unk51 = 3; p->unk92 = 2; }
            gActor->unk44 &= ~1;
            set_actor_state(3);
        }
    }
}

