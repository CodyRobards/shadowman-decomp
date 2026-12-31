typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 count; u8 unk1; s16 unk2[2]; u16 first; s16 unk8[5]; } Mesh;
typedef struct { u16 index; s16 unk2; s16 unk4; } Tri;
typedef struct { s32 words[2]; } Copy8;
typedef struct { s32 words[4]; } Copy16;
typedef struct {
    u8 pad0[0x12];
    u16 radius;
    Mesh *meshes;
    Tri *verts;
    s32 m1C;
    Tri *tris;
    s32 m24;
    Copy8 *m28;
    s32 m2C;
    u16 meshCount;
    s16 m32;
    s16 m34;
    s16 m36;
    u16 m38;
    s16 m3A;
    s32 m3C;
    Copy16 m40;
} Model;
typedef struct {
    Vec3f center;
    s32 mC;
    s32 m10;
    s32 m14;
    Vec3f rot;
    Vec3f pos;
    u8 pad30[0x34];
    Model *model;
    u8 pad68[9];
    s8 m71;
    s16 m72;
    u8 m74, m75, m76, m77;
    u16 m78;
    u16 m7A;
    u16 m7C;
    u16 m7E;
    void *m80;
} Obj;
typedef struct { u8 pad0[0x18]; u16 flags; } Kind;
typedef struct { u8 pad0[8]; Obj *obj; Kind *kind; void *func; s16 id; } Actor;
typedef struct { u8 pad0[0x52]; s16 mode; } Game;
typedef struct { s32 pad[2]; s16 unk8; s16 unkA; u8 padC[0x28]; } Ent209890;

s32 play_sound();
u32 random_next();
void *set_mem();
f32 random_offset(f32);
f32 random_scaled(f32);
s32 angles_to_matrix();
Actor *spawn_object();
s32 retire_actor();
s32 task_is_active();
s32 get_state_value();
s32 register_actor_spawn();
s32 spawn_effect(s32, Vec3f *, Vec3f *, f32, f32, s32);
s32 spawn_static_particle();
s32 spawn_particle_scatter(Vec3f *, f32);
extern char gActorInfoTable[];
extern char D_2060BC[];
extern char D_247A20[];
extern char D_203CA4[];
extern char D_203EB4[];
extern char D_203F64[];
extern char D_203AEC[];
extern char D_203F90[];
extern s16 D_8002DC44;
extern s16 D_8002DC46;
extern s32 gFragLifeTicks;
extern s32 gSoundGroupIndex;
extern Model gFragmentModel;
extern Vec3f gFragVelocity[];
extern Actor *D_80073328;
extern f32 gFragRotation[][12];
extern Game *gEffectContactOwner;
extern s32 gLevelId;
extern Ent209890 gLevels[];

/**
 * Breaks an actor's model into falling fragments. It retires any previous fragment actor, plays the
 * destruction sound for this actor id, copies the model's meshes and triangles into the fragment model
 * (capped at 128 meshes / 512 tris) assigning each mesh a random velocity and rotation matrix, flags
 * the object as a fragment and swaps its update function/kind, then spawns the debris effects or
 * replacement objects for its type and restores the saved sound group.
 */
void shatter_actor_into_fragments(Actor *actor) {
    Vec3f pos;
    Vec3f rot;
    s32 total;
    Tri *verts;
    Tri *outTris;
    Actor *spawned;
    s32 saved;
    Obj *obj;
    Game *game;
    Mesh *mesh;
    Mesh *outMesh;
    Tri *outVert;
    Tri *dst;
    s32 n;
    s32 i, j;
    s32 sound;
    s32 cnt;

    n = 0;
    game = gEffectContactOwner;
    total = 0;
    set_mem(&rot, 0, 0xC);
    spawned = NULL;
    if (gFragLifeTicks != 0) {
        retire_actor(D_80073328);
    }
    saved = gSoundGroupIndex;
    obj = actor->obj;
    D_80073328 = actor;
    gFragLifeTicks = 0xC8;
    gSoundGroupIndex = obj->m71;
    if (actor->kind->flags & 0x10) {
        register_actor_spawn(obj, 0);
    }
    switch (actor->id) {
    case 0x29:
    case 0x2B:
        play_sound(0xE5, &obj->pos, 0);
        break;
    case 0xE2:
        spawned = spawn_object(&obj->pos, &obj->rot, 0xE1, 0, 0, D_2060BC);
        play_sound(0xD7, &obj->pos, 0);
        break;
    case 0x40:
    case 0x17A:
    case 0x1CE ... 0x1CF:
        play_sound(0x150, &obj->pos, 0);
        break;
    case 0x17C:
        play_sound(0x173, &obj->pos, 0);
        break;
    case 0x6B ... 0x6C:
    case 0x17B:
    case 0x1C1:
    case 0x1CD:
        play_sound(0xD7, &obj->pos, 0);
        break;
    case 0x34:
    case 0x71:
    case 0x171:
    case 0x1C5:
        play_sound(-1, &obj->pos, 0);
        break;
    default:
        play_sound(0xD2, &obj->pos, 0);
        break;
    }
    if (obj->m80 != NULL) {
        *gFragmentModel.m28 = *obj->model->m28;
        gFragmentModel.m24 = obj->model->m24;
        gFragmentModel.m38 = obj->model->m38;
        mesh = obj->model->meshes;
        verts = obj->model->verts;
        cnt = obj->model->meshCount;
        for (i = 0; i < cnt; i++, mesh++) {
            total += mesh->count;
        }
dst = gFragmentModel.tris;outVert = gFragmentModel.verts;outMesh = gFragmentModel.meshes;outTris = dst;if (outVert != NULL && dst != NULL && outMesh != NULL) {
            pos = obj->pos;
            pos.y += obj->model->radius;
            if (game != NULL) {
                if (game->mode == 3) {
                    for (i = 0; i < 8; i++) {
                        pos.x = obj->center.x + random_offset(obj->model->radius);
                        pos.y = obj->center.y + random_offset(obj->model->radius);
                        pos.z = obj->center.z + random_offset(obj->model->radius);
                        spawn_effect(0xF, &pos, &rot, random_scaled(4.0f) + 3.0f, random_scaled(0.2f) + 0.2f, 1);
                    }
                    D_8002DC44 = 2;
                } else {
                    D_8002DC44 = 0x19;
                }
            }
            spawn_effect(3, &obj->center, &rot, random_scaled(16.0f) + 4.0f, random_scaled(0.125f) + 0.1f, 1);
            mesh = obj->model->meshes;
            for (i = 0; (obj->model->meshCount < 0x80 ? obj->model->meshCount : 0x80) > i; i++, mesh++, outMesh++) {
                Tri *srcTri;
                *outMesh = *mesh;
                dst = &outTris[mesh->first];
                srcTri = &obj->model->tris[mesh->first];
                for (j = 0; j < mesh->count; j++, n++) {
                    dst[j] = srcTri[j];
                    *outVert = verts[srcTri[j].index];
                    outVert++;
                    dst[j].index = n;
                    dst[j].unk4 = 0;
                }
                gFragVelocity[i].x = (s32)random_next() % D_8002DC44 - D_8002DC44 * 0.5f;
                gFragVelocity[i].y = (s32)random_next() % D_8002DC44 - D_8002DC44 * 0.25f;
                gFragVelocity[i].z = (s32)random_next() % D_8002DC44 - D_8002DC44 * 0.5f;
                rot.x = (s32)random_next() % D_8002DC46 - D_8002DC46 * 0.5f;
                rot.y = (s32)random_next() % D_8002DC46 - D_8002DC46 * 0.5f;
                rot.z = (s32)random_next() % D_8002DC46 - D_8002DC46 * 0.5f;
                angles_to_matrix(&rot, gFragRotation[i]);
            }
gFragmentModel.m32 = cnt = total < 0x201 ? total : 0x200; gFragmentModel.m36 = cnt; gFragmentModel.m38 = cnt;            gFragmentModel.meshCount = obj->model->meshCount > 0x80 ? 0x80 : obj->model->meshCount;
            gFragmentModel.m1C = obj->model->m1C;
obj->m7E &= 0xFFFA; obj->m78 |= 2; obj->m7E |= 0x400; gFragmentModel.m40 = obj->model->m40;            obj->m72 = 0;
            obj->model = &gFragmentModel;
            actor->func = D_247A20;
            actor->id = 0;
            actor->kind = (Kind *)gActorInfoTable;
            switch ((s16)(obj->m7A - 2)) {
            case 31:
                if (get_state_value(3) > 0) {
                    if (gLevels[gLevelId].unk8 == 1) {
                        spawn_static_particle(&pos);
                    }
                }
                break;
            case 30:
                if (gLevels[gLevelId].unk8 == 1) {
                    spawn_particle_scatter(&pos, 10.0f);
                } else {
                    spawned = spawn_object(&obj->pos, &obj->rot, 0xF, 0, 0, D_203CA4);
                }
                break;
            case 33:
                if (task_is_active(0x1A) & 0xFF) {
                    spawned = spawn_object(&obj->pos, &obj->rot, 0x1B, 0, 0, D_203EB4);
                }
                break;
            case 32:
                if (task_is_active(0x1E) & 0xFF) {
                    spawned = spawn_object(&obj->pos, &obj->rot, 0x1F, 0, 0, D_203F64);
                }
                break;
            case 0:
                spawned = spawn_object(&obj->pos, &obj->rot, 5, 0, 0, D_203AEC);
                break;
            case 34:
                if ((task_is_active(0xC) & 0xFF) || (task_is_active(0xD) & 0xFF)) {
                    spawned = spawn_object(&obj->pos, &obj->rot, 0x20, 0, 0, D_203F90);
                }
                break;
            }
            if (spawned != NULL) {
                Obj *spawnedObj = spawned->obj;
                spawnedObj->m71 = obj->m71;
                spawnedObj->m74 = obj->m74;
                spawnedObj->m75 = obj->m75;
                spawnedObj->m76 = obj->m76;
                spawnedObj->m77 = obj->m77;
                if (obj->m7E & 0x20) {
                    spawnedObj->m7E |= 0x20;
                }
            }
            gSoundGroupIndex = saved;
        }
    }
}
