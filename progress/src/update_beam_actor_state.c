s32 play_sound(s32, void *, s32);
s32 get_level_flag_id(s32);
s32 decrement_actor_instance_count(s32);
s32 set_flag(s32);
s32 flag_is_set(s32);
typedef struct { s32 unk0; s32 id; s32 unk8; s32 unkC; } Slot8025A3D8;
typedef struct { u8 pad0[0x24]; u8 pos[0x54]; u16 unk78; s16 unk7A; u8 pad7C[2]; u16 unk7E; } Obj8025A3D8;
extern s32 D_25A550;
extern Slot8025A3D8 gActorSlots[];
extern s32 gBeamSounds[];
extern u8 gBeamActiveFlag;
extern s32 gLevelId;
extern s16 gBeamVoicePlayer1;
extern s16 gBeamVoicePlayer2;

/**
 * Beam-actor state machine. State 0 arms the actor (behaviour id at +0x7A cleared, bit 0 of the +0x78
 * flags set), clears the five gBeamSounds slots and, if this level's flag
 * (get_level_flag_id(gLevelId)) is already set, clears flag bit 0x400 at +0x7E and finishes (state 2).
 * State 1, when the behaviour id is 1 and the beam-active byte gBeamActiveFlag is set, clears the 0x400
 * bit, finishes, releases actor id 0x14 from whichever player slot holds it (invalidating that
 * player's beam voice s16), sets the level flag and plays beam sound 0xEA at the actor position
 * (+0x24). Every call resets the entry's next
 */
void update_beam_actor_state(void *entry) {
    Obj8025A3D8 *beamObj;
    s32 *stateObj;
    s32 slotIndex;

    beamObj = *(Obj8025A3D8 **)((u8 *)entry + 8);
    stateObj = *(s32 **)((u8 *)beamObj + 0x6C);
    switch (*stateObj) {
    case 0:
        beamObj->unk7A = 0;
        beamObj->unk78 |= 1;
        *stateObj = 1;
        for (slotIndex = 0; slotIndex < 5; slotIndex++) {
            gBeamSounds[slotIndex] = 0;
        }
        if (flag_is_set(get_level_flag_id(gLevelId)) != 0) {
            beamObj->unk7E &= ~0x400;
            *stateObj = 2;
        }
        break;
    case 1:
        if (beamObj->unk7A == 1) {
            if (gBeamActiveFlag != 0) {
                beamObj->unk7E &= ~0x400;
                *stateObj = 2;
                beamObj->unk7A = 0;
                if (gActorSlots[0].id == 0x14) {
                    decrement_actor_instance_count(0x14);
                    gBeamVoicePlayer1 = -1;
                } else if (gActorSlots[1].id == 0x14) {
                    decrement_actor_instance_count(0x14);
                    gBeamVoicePlayer2 = -1;
                }
                set_flag(get_level_flag_id(gLevelId));
                play_sound(0xEA, beamObj->pos, 0);
            }
        }
        break;
    }
    *(s32 **)((u8 *)entry + 0x10) = &D_25A550;
}
