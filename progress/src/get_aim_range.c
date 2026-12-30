extern s32 gLevelId;
extern s32 get_state_value(s32);
typedef struct { u8 pad0[8]; s16 aimRangeOverride; u8 padA[0x2A]; } LevelEntryAim;
typedef struct { u8 pad0[0x20]; f32 rangeScale; f32 rangePerUnit; } AimRangeObject;
extern LevelEntryAim gLevels[];
#define AIM_RANGE_OBJ(x) (*(AimRangeObject **)(x))
#define RETURN_AIM_RANGE(x) { AimRangeObject *obj = AIM_RANGE_OBJ(x); return obj->rangePerUnit * obj->rangeScale; }
/**
 * Returns the auto-aim range for an actor-slot type (the slot's type id, e.g. the
 * values passed from update_aim_targets for each player slot). Most types use a
 * fixed range object: rangePerUnit * rangeScale. Types 7 and 25 instead use the
 * default range object when the current level entry has no aim-range override,
 * or scale their range by a gauge value (get_state_value(4) / 1000) plus a base
 * of 40. Unhandled types have no aim range (0).
 */
f32 get_aim_range(s32 actorSlotType) {
    s32 gaugePerThousand;
    switch (actorSlotType) {
    case 7: case 25:
        if (gLevels[gLevelId].aimRangeOverride == 0) { extern AimRangeObject *gDefaultAimRangeObject; return gDefaultAimRangeObject->rangePerUnit * gDefaultAimRangeObject->rangeScale; }
        gaugePerThousand = get_state_value(4) / 1000;
        return (AIM_RANGE_OBJ(0x217834)->rangePerUnit * (f32)gaugePerThousand + 40.0f) * AIM_RANGE_OBJ(0x217834)->rangeScale;
    case 26: RETURN_AIM_RANGE(0x217814)
    case 3: RETURN_AIM_RANGE(0x217914)
    case 11: RETURN_AIM_RANGE(0x217854)
    case 18: RETURN_AIM_RANGE(0x2178D4)
    case 2: RETURN_AIM_RANGE(0x217954)
    case 30: RETURN_AIM_RANGE(0x217994)
    case 12: RETURN_AIM_RANGE(0x2179D4)
    case 13: RETURN_AIM_RANGE(0x2179B4)
    default: return 0.0f;
    }
}
