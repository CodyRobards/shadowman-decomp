s32 random_next(void);
f32 random_offset(f32);
void spawn_scatter_particle(void *, f32 *, f32, f32, s32);
void run_contact_callback(void *, void *);
void record_contact_hit(s32, void *, void *);

/**
 * Contact-event handler, dispatched through a pointer/table (no direct
 * callers found). eventKind 1 (hit): records the hit with
 * record_contact_hit using the other object at contact+8 (its +0x6C field
 * and itself, against owner), then spawns 32 scatter particles at
 * owner+0x54 with random directions scaled by the ROM constant at
 * 0x216670, directionScale 0.95, particleSize 15.0 and kindFlag 3 or 4.
 * eventKind 2 (contact): runs the contact's callback with owner as the
 * effect-contact owner, then clears the word at owner+0x30. Other event
 * kinds do nothing.
 */
void dispatch_contact_event(void *owner, s32 eventKind, void *contact) {
    void *otherObject;
    f32 scatterRange;
    f32 direction[3];
    u32 i;

    if (eventKind == 1) {
        otherObject = *(void **)((char *)contact + 8);
        scatterRange = *(f32 *)0x216670;
        record_contact_hit(*(s32 *)((char *)otherObject + 0x6C), otherObject, owner);
        for (i = 0; i < 32; i++) {
            direction[0] = random_offset(scatterRange);
            direction[1] = random_offset(scatterRange);
            direction[2] = random_offset(scatterRange);
            spawn_scatter_particle((char *)owner + 0x54, direction, 0.95f, 15.0f, (random_next() % 2) + 3);
        }
    } else if (eventKind == 2) {
        run_contact_callback(owner, contact);
        *(s32 *)((char *)owner + 0x30) = 0;
    }
}
