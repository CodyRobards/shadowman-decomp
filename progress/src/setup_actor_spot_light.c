extern int gActorSlots[];
extern char gYawMatrix[];
extern char D_80031C50[];
extern int gActorSpotLightActive;
extern char *gCameraTargets;
extern float gCameraYaw;
extern int gFixedSpotLightActive;
extern char D_8002DC0C[];
void apply_spot_light();
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void build_yaw_matrix(f32);

/**
 * Applies the fixed spotlight when active, then, if actor slot 1 or 5 is type 0xE, reads the position
 * from that camera-target entry (slots 13 or 9), marks the actor spotlight active, and applies it
 * under a yaw view matrix built from the current yaw float.
 */
void setup_actor_spot_light(void) {
    float light_pos[3];
    float *target;
    int *spotlight_data;
    int target_index;
    if (gFixedSpotLightActive != 0) apply_spot_light(D_80031C50);
    gActorSpotLightActive = 0;
    if (gActorSlots[1] == 0xE) {
        target_index = 0xD;
        goto body;
    }
    if (gActorSlots[5] == 0xE) {
        target_index = 9;
body:
        target = (float *)((target_index << 6) + (int)gCameraTargets);
        light_pos[0] = target[0x24 / 4];
        light_pos[1] = target[0x28 / 4];
        gActorSpotLightActive = 1;
        light_pos[2] = target[0x2C / 4];
        build_yaw_matrix(gCameraYaw);
        push_view_matrix((f32 *)&gYawMatrix);
        spotlight_data = (int *)&D_8002DC0C;
        pop_view_matrix((f32 *)spotlight_data);
        spotlight_data[-7] = *(int *)&light_pos[0];
        spotlight_data[-6] = *(int *)&light_pos[1];
        spotlight_data[-5] = *(int *)&light_pos[2];
        do { apply_spot_light(spotlight_data - 7, *(int *)&light_pos[0], *(int *)&light_pos[1], *(int *)&light_pos[2]); } while (0);
    }
}

