typedef struct { u8 p0[0xC]; f32 unkC; f32 unk10; s32 unk14; u8 p18[0xC]; f32 unk24; u8 p28[0x10]; } E8010CDA8;
typedef struct { u8 p0[4]; s16 unk4; u8 p6[0x16]; u16 unk1C; u8 p1E[0x12]; E8010CDA8 *unk30; } O8010CDA8;
typedef struct { u8 p0[0x10C]; O8010CDA8 *unk10C; } G8010CDA8;
typedef struct { u8 p0[0xC]; f32 pos[3]; u8 p18[0x1C]; u8 unk34[4]; } C8010CDA8;
typedef struct { u8 p0[0x20]; f32 unk20; } A8010CDA8;
typedef struct { s32 unk0; s32 unk4; } T8010CDA8;
void move_body_with_collision(s32, A8010CDA8 *, f32 *);
void transform_vector(f32, f32, s32, f32 *, u8 *);
extern T8010CDA8 gFrameCounters;
extern C8010CDA8 *gBody;
extern G8010CDA8 *gActor;

/**
 * Advances the current actor body along the current entry's local vector: transforms the entry vector
 * by the body's rotation matrix, adds it to the body position scaled by the frame counter, scales x/z
 * by the action's +0x20 float (and y by the entry's scale when the actor object has flag 0x20), then
 * moves the body with collision.
 */
void advance_actor_body_along_vector(s32 unusedActor, A8010CDA8 *action) {
    f32 movement[3];
    f32 verticalScale;
    f32 frameScale;
    O8010CDA8 *actorObject;
    E8010CDA8 *currentEntry;

    actorObject = gActor->unk10C;
    currentEntry = (E8010CDA8 *)(actorObject->unk4 * sizeof(E8010CDA8) + (u32)actorObject->unk30);
    verticalScale = currentEntry->unk24;
    transform_vector(currentEntry->unkC, currentEntry->unk10, currentEntry->unk14, movement, gBody->unk34);
    frameScale = gFrameCounters.unk4;
    gBody->pos[0] += movement[0] * frameScale;
    gBody->pos[1] += movement[1] * frameScale;
    gBody->pos[2] += movement[2] * frameScale;
    gBody->pos[0] *= action->unk20;
    gBody->pos[2] *= action->unk20;
    if (gActor->unk10C->unk1C & 0x20) {
        gBody->pos[1] *= verticalScale;
    }
    move_body_with_collision(unusedActor, action, gBody->pos);
}
