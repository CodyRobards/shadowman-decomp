typedef struct { f32 x, y, z; } V3;
typedef struct { char pad0[0x3C]; u16 flags; } Model;
typedef struct { char pad0[0x18]; V3 rotation; V3 position; char pad30[0x34]; Model *model; } Obj;
typedef struct { char pad0[0x18]; V3 rotation; V3 position; char pad30[0x34]; Model *model; } Obj2;
typedef struct { char pad0[0x8]; Obj *obj; char padC[0x4]; void *updateFunc; } Node;
typedef struct { char pad[0x2C]; } Def;
void move_node_to_list_tail(void *, void *);
Node *spawn_object(void *, void *, s32, s32, s32, void *);
extern Def D_2041F8[];
extern u8 D_2BF5B4[];
extern u8 D_2BF78C[];
extern void *D_80075510;
extern u8 gCameraPos[];
extern s32 gCameraObjectTextureLevel;
extern V3 gCameraObjectOffset;
static inline void set(V3 *a, f32 x, f32 y, f32 z) { a->x = x; a->y = y; a->z = z; }
/**
 * Spawns the two camera-attached objects used when the level has camera objects (called from camera
 * init): type 0x2E at offset (0, 2, 11) and type 0x2F at offset (-0.5, 11, 24), both rotated 180
 * degrees about Y, each with its own per-frame update function and model flag 4 cleared. The first
 * spawn also resets the camera-object texture level and offset.
 */
void spawn_camera_attached_objects(void) {
    Node *node;
    Obj *obj;
    node = spawn_object(gCameraPos, gCameraPos - 0xC, 0x2E, 0, 0, &D_2041F8[0]);
    move_node_to_list_tail(node, D_80075510);
    obj = node->obj;
    node->updateFunc = D_2BF5B4;
    obj->position.x = 0.0f; obj->position.y = 2.0f; obj->position.z = 11.0f; obj->rotation.x = 0.0f; obj->rotation.y = 180.0f; obj->rotation.z = 0.0f; gCameraObjectTextureLevel = -1; obj->model->flags &= ~4; gCameraObjectOffset.x = 0.0f; gCameraObjectOffset.y = 8.0f; gCameraObjectOffset.z = 7.0f;
    node = spawn_object(gCameraPos, gCameraPos - 0xC, 0x2F, 0, 0, &D_2041F8[1]);
    move_node_to_list_tail(node, D_80075510);
    obj = node->obj;
    node->updateFunc = D_2BF78C;
    obj->position.x = -0.5f; obj->position.y = 11.0f; obj->position.z = 24.0f; obj->rotation.x = 0.0f; obj->rotation.y = 180.0f; obj->rotation.z = 0.0f; obj->model->flags &= ~4;
}
