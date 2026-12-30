typedef struct { f32 x, y, z; } TriggerVec3;
typedef struct ZoneTriggerObject ZoneTriggerObject;
typedef struct {
    s32 flags;      /* bit0: sphere test, bit5: reset on exit, bit7: auto-activate */
    u32 state;      /* 0 = idle, 1 = inside/active, 2 = spent, 0x7F = disabled */
    s32 unk8;
    s32 zone;       /* zone id this trigger belongs to */
    u8 box[0x18];   /* min/max box bounds for the box test */
    TriggerVec3 pos;
    s32 radius;     /* radius for the sphere test */
    u8 pad38[8];
    s32 (*check)(ZoneTriggerObject *);
} ZoneTrigger;
typedef struct { u8 pad[0x14]; s16 kind; } TriggerModelPart;
typedef struct { u8 pad0[0x7A]; s16 state; u8 pad7C[8]; TriggerModelPart *part84; TriggerModelPart *part88; } TriggerModel;
struct ZoneTriggerObject { u8 pad0[8]; s32 activated; TriggerModel *model; ZoneTrigger *trigger; u8 pad14[0x3C]; };
typedef struct { s32 flags; s32 state; u8 pad[0x54]; } AutoResetRecord;
typedef struct { u8 pad[0x24]; TriggerVec3 pos; } TriggerCamera;
extern s32 gZoneTriggerCount;
extern s32 gObjectRecordCount;
extern s32 gSoundGroupIndex;
extern ZoneTriggerObject gObjectRecordTable[];
extern AutoResetRecord gZoneTriggers[];
extern TriggerCamera gCamera;
extern u8 gCameraPos[];
s32 point_inside_box(f32, f32, f32, void *);
f32 point_within_radius(void *, TriggerVec3 *, s32);
void activate_object_record(ZoneTriggerObject *);

static __inline__ s16 trigger_can_activate(ZoneTrigger *trigger, TriggerModel *model) {
    s32 result = 0;
    if (trigger->flags & 0x80) {
        result = 1;
    } else if (model->part88 != NULL && model->part88->kind == 0xD9) {
        result = 1;
    }
    return result;
}

/**
 * Updates zone-trigger objects for the camera's current zone: each trigger
 * in the active zone tests whether the camera is inside its sphere (flag
 * bit0) or box, then runs its 0/1/2 state machine, activating the object
 * once via activate_object_record when it fires. A trailing table of
 * auto-flagged records is reset to state 0 or 2 by their reset flag.
 */
void update_object_zone_triggers(void) {
    s32 i;

    for (i = 0; i < gObjectRecordCount; i++) {
        ZoneTriggerObject *object = &gObjectRecordTable[i];
        ZoneTrigger *trigger = object->trigger;
        TriggerModel *model = object->model;
        s32 inside;
        TriggerVec3 pos;

        if (trigger == NULL || model == NULL || trigger->state == 0x7F) {
            continue;
        }
        if (model->state == 0x7F) {
            if (!(trigger->flags & 0x20)) {
                trigger->state = model->state;
            }
            continue;
        }
        model->part84->kind = 0;
        if (trigger->zone != gSoundGroupIndex) {
            continue;
        }
        if (trigger->flags & 1) {
            pos.x = trigger->pos.x;
            pos.y = trigger->pos.y;
            pos.z = trigger->pos.z;
            inside = point_within_radius(gCameraPos, &pos, trigger->radius);
        } else {
            inside = point_inside_box(gCamera.pos.x, gCamera.pos.y - *(f32 *)0x2027F0, gCamera.pos.z, trigger->box);
        }
        switch (trigger->state) {
        case 0:
            if (inside) {
                if (trigger->check(object)) {
                    trigger->state = 1;
                    if (trigger_can_activate(trigger, model) && object->activated == 0) {
                        activate_object_record(object);
                        object->activated = 1;
                    }
                }
            }
            break;
        case 1:
            if (object->activated == 0) {
                activate_object_record(object);
                object->activated = 1;
            }
            if (!inside) {
                trigger->state = 2;
                if (trigger->flags & 0x20) {
                    trigger->state = 0;
                }
            }
            break;
        case 2:
            if (trigger->flags & 0x20) {
                trigger->state = 0;
            }
            break;
        }
    }
    {
        s32 recordIndex;
        for (recordIndex = 0; recordIndex < gZoneTriggerCount; recordIndex++) {
            AutoResetRecord *record = &gZoneTriggers[recordIndex];
            if (record->flags & 0x80) {
                record->state = (record->flags & 0x20) ? 0 : 2;
            }
        }
    }
}
