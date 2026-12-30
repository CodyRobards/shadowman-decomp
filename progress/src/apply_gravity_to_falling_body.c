typedef struct { f32 x, y, z; } VecF158;
typedef struct { u8 pad0[0x10]; f32 velY; u8 pad14[0x10]; VecF158 pos; u8 pad30[0x4E]; s16 flags; } BodyF158;
typedef struct { u8 pad0[8]; BodyF158 *body; u8 padC[8]; s16 type; } ObjF158;
f32 trace_collision(VecF158 *, VecF158 *, f32);
void func_80266D74(s32, void *);
extern f32 gFrameDelta;
extern s32 gTraceResult;
extern u8 D_24F0E4[];

void apply_gravity_to_falling_body(ObjF158 *obj) {
    BodyF158 *body = obj->body;
    u8 splash = 0;
    VecF158 to;
    VecF158 from;
    s32 oldFlags;
    f32 height;
    f32 hit;

    if (body->velY < 0.0f) {
        if (obj->type == 0x17B) {
            if (*(f32 *)0x2030E8 <= body->velY) {
                splash = 1;
            }
        }
        oldFlags = body->flags;
        body->flags &= ~1;
        {
            f32 g = gFrameDelta;
            body->velY = body->velY - g;
        }
        to = body->pos;
        to.y += body->velY;
        height = *(f32 *)0x2030EC;
        from = body->pos;
        from.y += height;
        hit = trace_collision(&from, &to, 1.0f);
        if (hit != 0.0f) {
            if (gTraceResult != 0) {
                if (height < hit) {
                    body->pos.y -= hit - height;
                }
                body->velY = 0.0f;
            }
        } else {
            if (gTraceResult != 0) {
                body->velY = 0.0f;
            } else {
                body->pos.y += body->velY;
            }
        }
        body->flags = oldFlags;
        if (splash) {
            func_80266D74(2, D_24F0E4);
        }
    }
}

