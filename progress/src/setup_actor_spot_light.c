extern int gActorSlots[];
extern char gYawMatrix[];
extern char D_80031C50[];
extern int gActorSpotLightActive;
extern char *gCameraTargets;
extern float D_80075584;
extern int gFixedSpotLightActive;
extern char D_8002DC0C[];
void apply_spot_light();
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void buildYawMatrix(f32);

void setup_actor_spot_light(void) {
    float sp10[3];
    float *p;
    int *q;
    int i;
    if (gFixedSpotLightActive != 0) apply_spot_light(D_80031C50);
    gActorSpotLightActive = 0;
    if (gActorSlots[1] == 0xE) {
        i = 0xD;
        goto body;
    }
    if (gActorSlots[5] == 0xE) {
        i = 9;
body:
        p = (float *)((i << 6) + (int)gCameraTargets);
        sp10[0] = p[0x24 / 4];
        sp10[1] = p[0x28 / 4];
        gActorSpotLightActive = 1;
        sp10[2] = p[0x2C / 4];
        buildYawMatrix(D_80075584);
        push_view_matrix((f32 *)&gYawMatrix);
        q = (int *)&D_8002DC0C;
        pop_view_matrix((f32 *)q);
        q[-7] = *(int *)&sp10[0];
        q[-6] = *(int *)&sp10[1];
        q[-5] = *(int *)&sp10[2];
        do { apply_spot_light(q - 7, *(int *)&sp10[0], *(int *)&sp10[1], *(int *)&sp10[2]); } while (0);
    }
}

