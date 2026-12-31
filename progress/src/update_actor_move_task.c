#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
void play_sound(s32, void *, s32);
void transform_vector(f32, f32, f32, f32 *, void *);
void send_nearby_actors_to_node(void *, f32);
void register_actor_spawn(void *, s32);
extern s32 gFrameTicks;
/**
 * Table-invoked actor move/spawn task: partner = *(task+8), its state block at partner+0x6C. State
 * 0->1; if partner mode (s16@0x7A) is 0x7F, set mode 1, move partner along its facing (@0x34) by
 * (f32)s16@0x7C, finish at state 3. State 1: if mode is 1, set timer to s16@0x7C, play sound 0x170 at
 * partner position (+0x24), register_actor_spawn(partner, 0x7F), go to state 2. State 2: move partner
 * along facing by 2*gFrameTicks per frame (final step is the remainder) until the timer expires, then
 * mode=1, state=3. Unless state is 1, nearby actors within distSq 40000 are sent to the partner's
 * node. M2C_FI
 */
void update_actor_move_task(void *task) {
    f32 moveVec[3];
    s32 state;
    s32 timer;
    s32 step;
    void *partner;
    void *partnerState;

    partner = M2C_FIELD(task, void **, 8);
    partnerState = M2C_FIELD(partner, void **, 0x6C);
    if (M2C_FIELD(partnerState, s32 *, 0) != 1) send_nearby_actors_to_node(partner, 40000.0f);
    state = M2C_FIELD(partnerState, s32 *, 0);
    switch ((u32)state) {
    case 0:
        M2C_FIELD(partnerState, s32 *, 0) = 1;
        if (M2C_FIELD(partner, s16 *, 0x7A) == 0x7F) {
            M2C_FIELD(partner, s16 *, 0x7A) = 1;
            transform_vector(0.0f, 0.0f, (f32) M2C_FIELD(partner, s16 *, 0x7C), &moveVec[0], (u8 *)partner + 0x34);
            M2C_FIELD(partner, f32 *, 0x24) = M2C_FIELD(partner, f32 *, 0x24) + moveVec[0];
            M2C_FIELD(partner, f32 *, 0x28) = M2C_FIELD(partner, f32 *, 0x28) + moveVec[1];
            M2C_FIELD(partner, f32 *, 0x2C) = M2C_FIELD(partner, f32 *, 0x2C) + moveVec[2];
            M2C_FIELD(partnerState, s32 *, 0) = 3;
            return;
        }
        return;
    case 1:
        if (M2C_FIELD(partner, s16 *, 0x7A) == 1) {
            M2C_FIELD(partnerState, s32 *, 0) = 2;
            M2C_FIELD(partnerState, s32 *, 4) = M2C_FIELD(partner, s16 *, 0x7C);
            play_sound(0x170, (u8 *)partner + 0x24, 0);
            register_actor_spawn(partner, 0x7F);
            return;
        }
        break;
    case 2:
        step = gFrameTicks * 2;
        timer = M2C_FIELD(partnerState, s32 *, 4) - step;
        M2C_FIELD(partnerState, s32 *, 4) = timer;
        if (timer < 0) {
            step += timer;
            M2C_FIELD(partner, s16 *, 0x7A) = 1;
            M2C_FIELD(partnerState, s32 *, 0) = 3;
        }
        transform_vector(0.0f, 0.0f, (f32) step, &moveVec[0], (u8 *)partner + 0x34);
        M2C_FIELD(partner, f32 *, 0x24) = M2C_FIELD(partner, f32 *, 0x24) + moveVec[0];
        M2C_FIELD(partner, f32 *, 0x28) = M2C_FIELD(partner, f32 *, 0x28) + moveVec[1];
        M2C_FIELD(partner, f32 *, 0x2C) = M2C_FIELD(partner, f32 *, 0x2C) + moveVec[2];
        break;
    }
}
