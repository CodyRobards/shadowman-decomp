typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x3B]; u8 flag; u8 pad3C[0x9C - 0x3C]; s16 timer; } Obj;
extern Obj *gActor;
extern s32 random_next(void);
extern void build_yaw_matrix(f32 arg0);

/**
 * Actor behaviour called through a table: while the flag byte at gActor+0x3B is set, counts down the
 * s16 timer at +0x9C; when it expires, rearms the timer to random_next()%255 + 0x7F and rebuilds the
 * global yaw matrix from the fixed ROM angle at 0x2143DC. The two stack vectors it fills from ROM
 * constants at 0x2143D0..D8 are never read (dead stores kept from the original code; they are in the
 * ROM assembly).
 */
void update_actor_periodic_yaw(void) {
    Vec firstVector;
    Vec secondVector;

    if (gActor->flag != 0) {
        if (--gActor->timer <= 0) {
            gActor->timer = (random_next() % 255) + 0x7F;
            secondVector.x = 0.0f;
            secondVector.y = *(f32 *)0x2143D0;
            secondVector.z = 0.0f;
            firstVector.x = *(f32 *)0x2143D4;
            firstVector.y = *(f32 *)0x2143D8;
            firstVector.z = 0.0f;
            build_yaw_matrix(*(f32 *)0x2143DC);
        }
    }
}
