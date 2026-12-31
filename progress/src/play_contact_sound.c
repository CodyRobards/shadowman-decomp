typedef struct { u8 pad0[2]; u8 categoryId; } ContactSoundConfig;
typedef struct { u8 pad0[0x80]; s32 field80; } ContactObject;
typedef struct { u8 pad0[0x20]; s32 soundBlocked; u8 pad24[4]; u8 soundCategory; } ContactSoundInfo;
typedef struct { u8 pad0[8]; ContactObject *object; ContactSoundInfo *soundInfo; u8 pad10[8]; s32 contactKind; } SweepContact;
typedef struct { u8 pad0[0x78]; s32 hasResult; u8 pad7C[0x14]; ContactSoundConfig *config; u8 pad94[4]; SweepContact *contact; } SweepSoundState;
extern SweepSoundState gSweepState;
extern u8 gContactCategoryTable[];
extern s32 gTextureEntries;
s32 random_next(void);
void play_sound_by_index(void *, s32);
void play_sound(s32, void *, s32);

/**
 * Play the contact sound for an effect instance (its position is at +0x54).
 * The sound category comes from the gContactCategoryTable table indexed by the sweep
 * config's categoryId, when the sweep has a result; for a kind-2 contact it
 * is overridden by the contacted object's sound category unless that object
 * blocks sound (soundInfo->soundBlocked), which silences the contact.
 * Categories 1, 3, 6, 7, 12, 14, 15 and 18 play a random sound id in
 * 0x37..0x3C at the effect position, and categories 2 and 17 call
 * play_sound(-1, effect + 0x54, 0); any other category plays nothing.
 */
void play_contact_sound(u8 *effect)
{
    u8 type = 0;

    if (gSweepState.hasResult != 0) {
        type = gContactCategoryTable[gSweepState.config->categoryId];
        if (gSweepState.contact != 0 && gSweepState.contact->contactKind == 2) {
            SweepContact *contact = gSweepState.contact;
            ContactSoundInfo *soundInfo = contact->soundInfo;
            s32 soundBlocked = soundInfo->soundBlocked;
            ContactObject *object = contact->object;
            if (soundBlocked != 0) {
                return;
            }
            if (object->field80 != gTextureEntries) {
                type = soundInfo->soundCategory;
            }
        }
    }
    switch (type) {
        case 1:
        case 3:
        case 6:
        case 7:
        case 12:
        case 14:
        case 15:
        case 18:
            play_sound_by_index(effect, random_next() % 6 + 0x37);
            break;
        case 2:
        case 17:
            play_sound(-1, effect + 0x54, 0);
            break;
    }
}
