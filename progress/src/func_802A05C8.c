s32 playSound(s32, void *, s32);
f32 randomScaled(f32);
s32 point_hits_box_list(void *, f32, s32);
void *spawn_particle(void *, s32, s32 *);
extern s32 D_80036D10;
extern f32 gEffectFrameTimes[];
typedef struct { char pad[12]; f32 scale; char pad2[0x44]; f32 timer; } TimerActor;
typedef struct { char pad[0x4C]; f32 a; char pad2[4]; f32 b; s32 c; f32 d; } SpawnActor;

void func_802A05C8(TimerActor *actor) {
    f32 timer = actor->timer;
    f32 step = gEffectFrameTimes[1];
    SpawnActor *spawn;

    if (timer <= step) {
        if (point_hits_box_list(actor, 100.0f, 0)) {
            playSound(0x10E, actor, 0);
            spawn = spawn_particle(actor, 0, &D_80036D10);
            if (spawn) {
                f32 random = randomScaled(*(f32 *)0x215EA4);
                f32 a = *(f32 *)0x215EA8;
                spawn->c = 0;
                spawn->b = *(f32 *)0x215EAC;
                spawn->d = *(f32 *)0x215EB0;
                spawn->a = random + a;
            }
        }
        actor->timer = actor->scale * (randomScaled(*(f32 *)0x215EB4) + *(f32 *)0x215EB8);
    } else {
        actor->timer = timer - step;
    }
}
