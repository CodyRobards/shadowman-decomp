typedef struct { s16 pad[4]; s16 unk8; u8 padA[0x34 - 0xA]; } E209890;
typedef struct { u8 pad[6]; s16 unk6; u8 pad8[0x6C - 8]; } E212078;
typedef struct {
    u8 pad0[0x40];
    u8 unk40;
    u8 pad41[7];
    s32 unk48;
    u8 pad4C[0xB];
    s8 unk57;
    s8 unk58;
    u8 pad59;
    s16 unk5A;
} S75D50;
extern const E209890 gLevels[];
extern E212078 gWeaponInfo[];
extern s32 gLevelId;
extern S75D50 *gActor;
extern u8 D_80052777;
extern void apply_weapon_model(s32);

static inline s32 clear75D50(s32 flags) {
    return flags & ~0x20000;
}

void update_weapon_model_blink(u8 arg0, u8 arg1) {
    if (gLevels[gLevelId].unk8 == 1) {
        if (gActor->unk5A < gWeaponInfo[gActor->unk40].unk6) {
            gActor->unk48 |= 0x28000;
            apply_weapon_model(arg0);
        } else {
            gActor->unk48 = clear75D50(gActor->unk48 & ~0x8000);
            apply_weapon_model(arg1);
        }
    } else if (gActor->unk48 & 0x10000) {
        gActor->unk58 = 7;
        gActor->unk57 = 1;
    }
    if (gActor->unk57 != 0) {
        gActor->unk57 -= D_80052777;
        if (gActor->unk57 <= 0) {
            gActor->unk58--;
            if (gActor->unk58 == 0) {
                if (gActor->unk48 & 0x8000) {
                    gActor->unk48 |= 0x20000;
                    apply_weapon_model(arg0);
                } else {
                    gActor->unk48 &= ~0x20000;
                    apply_weapon_model(arg1);
                }
                {
                    S75D50 *p = gActor;
                    p->unk58 = 0;
                    p->unk57 = 0;
                }
            } else {
                gActor->unk57 = gActor->unk58;
                if (gActor->unk48 & 0x20000) {
                    gActor->unk48 &= ~0x20000;
                    apply_weapon_model(arg1);
                } else {
                    gActor->unk48 |= 0x20000;
                    apply_weapon_model(arg0);
                }
            }
        }
    }
}
