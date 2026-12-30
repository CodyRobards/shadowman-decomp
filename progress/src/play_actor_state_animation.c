typedef struct { u8 pad0[4]; s16 unk4; } Weapon;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[3]; s32 unk44; s32 unk48; u8 pad4C[9]; s8 unk55; s8 unk56; u8 pad57[0xB5]; Weapon *unk10C; } Actor;
extern Actor *gActor;
s32 force_play_actor_anim(s32, s32);
void start_actor_reaction(s32);
void func_802744E8(void);
void func_802745BC(void);
s32 func_802BA118(s32, u32);
s32 lookup_effect_kind(s32);
s32 play_actor_state_animation(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (gActor->unk56) {
    case 0:
        if (gActor->unk55 == 1) {
            switch (gActor->unk40) {
            case 2:
            case 3:
            case 4:
            case 9:
            case 10:
            case 13:
            case 14:
            case 36:
            case 39:
            case 54:
            case 55:
                func_802744E8();
                return -1;
            }
        }
        if (arg0 != -1 && gActor->unk10C->unk4 != arg0) {
            if (gActor->unk48 & 0x10) {
                force_play_actor_anim(arg0, arg3);
                return -1;
            }
            force_play_actor_anim(arg0, arg3);
            return 0;
        }
        if (lookup_effect_kind(gActor->unk40) == 3) {
            func_802744E8();
        }
        return 0;
    case 1:
        gActor->unk44 &= ~0x08000000;
        if (arg1 != -1 && gActor->unk10C->unk4 != arg1) {
            force_play_actor_anim(arg1, arg3);
        } else {
            start_actor_reaction(arg1);
        }
        return 1;
    case 2:
        gActor->unk44 &= ~0x08000000;
        if (arg2 != -1 && gActor->unk10C->unk4 != arg2) {
            force_play_actor_anim(arg2, arg3);
        } else {
            start_actor_reaction(arg2);
        }
        switch (func_802BA118(gActor->unk40, gActor->unk56)) {
        case 5:
        case 6:
            func_802745BC();
            break;
        }
        return 2;
    case -1:
    default:
        return -1;
    }
}
