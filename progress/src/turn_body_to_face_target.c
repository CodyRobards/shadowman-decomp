void turn_body_yaw_scaled(f32);
extern void *gBody;

/* Script helper (command 25): turn the body to face a target point. Returns 1
   once the body is within arrival_range of the target (3D distance check).
   Otherwise it normalises the XZ direction to the target in to_target, takes
   its dot with the actor basis vectors at +4/+0xC to derive and clamp the yaw
   turn, stores a clamped yaw rate at actor+0x20, and when the +0x10/+0x18 dot
   lies in the band below the constant at 0x101FD4 it turns the other way. */
s32 turn_body_to_face_target(void *actor, void *target_pos, f32 arrival_range) {
    f32 delta[3];
    f32 to_target[3];
    f32 dy;
    f32 dir_x;
    f32 yaw_rate;
    f32 dir_z;
    f32 turn_base;
    f32 turn_step;
    f32 dz;
    f32 turn_bias;
    f32 dx;
    f32 work_dot;
    f32 yaw_turn;

    dx = *(f32 *)((u8 *)target_pos + 0) - *(f32 *)((u8 *)gBody + 0x24);
    delta[0] = dx;
    dy = *(f32 *)((u8 *)target_pos + 4) - *(f32 *)((u8 *)gBody + 0x28);
    delta[1] = dy;
    dz = *(f32 *)((u8 *)target_pos + 8) - *(f32 *)((u8 *)gBody + 0x2C);
    work_dot = (dx * dx) + (dz * dz);
    delta[2] = dz;
    if ((work_dot + (dy * dy)) <= (arrival_range * arrival_range)) {
        return 1;
    }
    work_dot = (f32)(*(f64 *)0x101FB0 / sqrt((f64)work_dot));
    dir_x = dx * work_dot;
    dir_z = dz * work_dot;
    delta[1] = 0.0f;
    to_target[0] = dir_x;
    to_target[1] = 0;
    to_target[2] = dir_z;
    work_dot = (*(f32 *)((u8 *)actor + 4) * dir_x) + (*(f32 *)((u8 *)actor + 0xC) * dir_z);
    turn_bias = *(f32 *)0x101FB8;
    turn_step = *(f32 *)0x101FBC;
    turn_base = *(f32 *)0x101FC0;
    yaw_turn = turn_base - ((work_dot + turn_bias) * turn_step);
    if (turn_base < yaw_turn) {
        yaw_turn = turn_base;
    }
    if (yaw_turn < turn_bias) {
        yaw_turn = delta[1];
    } else if (yaw_turn < turn_step) {
        yaw_turn = turn_step;
    }
    yaw_rate = (work_dot + *(f32 *)0x101FC4) * *(f32 *)0x101FC8;
    work_dot = *(f32 *)0x101FCC;
    *(f32 *)((u8 *)actor + 0x20) = yaw_rate;
    if (work_dot < yaw_rate) {
        *(f32 *)((u8 *)actor + 0x20) = work_dot;
    }
    work_dot = (*(f32 *)((u8 *)actor + 0x10) * to_target[0]) + (*(f32 *)((u8 *)actor + 0x18) * to_target[2]);
    if (!(*(f32 *)0x101FD0 < work_dot)) {
        if (work_dot < *(f32 *)0x101FD4) {
            yaw_turn = -yaw_turn;
            turn_body_yaw_scaled(yaw_turn);
        }
    } else {
        turn_body_yaw_scaled(yaw_turn);
    }
    return 0;
}
