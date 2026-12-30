typedef struct { f32 x, y, z; } VecF158;
typedef struct { u8 pad0[0x10]; f32 velY; u8 pad14[0x10]; VecF158 pos; u8 pad30[0x4E]; s16 flags; } BodyF158;
typedef struct { u8 pad0[8]; BodyF158 *body; u8 padC[8]; s16 type; } ObjF158;
f32 trace_collision(VecF158 *, VecF158 *, f32);
void dispatch_flagged_callbacks(s32, void *);
extern f32 gFrameDelta;
extern s32 gTraceResult;
extern u8 D_24F0E4[];

/**
 * Applies gravity to a falling body: while it is moving down, reduces its vertical velocity by the
 * frame delta, traces the fall against collision, stops or repositions it on a hit, and triggers the
 * splash callback for fast-falling objects of type 0x17B.
 */
void apply_gravity_to_falling_body(ObjF158 *object) {
    BodyF158 *body = object->body;
    u8 splash = 0;
    VecF158 nextPos;
    VecF158 traceOrigin;
    s32 oldFlags;
    f32 originYOffset;
    f32 hitDistance;

    if (body->velY < 0.0f) {
        if (object->type == 0x17B) {
            if (*(f32 *)0x2030E8 <= body->velY) {
                splash = 1;
            }
        }
        oldFlags = body->flags;
        body->flags &= ~1;
        {
            f32 frameDelta = gFrameDelta;
            body->velY = body->velY - frameDelta;
        }
        nextPos = body->pos;
        nextPos.y += body->velY;
        originYOffset = *(f32 *)0x2030EC;
        traceOrigin = body->pos;
        traceOrigin.y += originYOffset;
        hitDistance = trace_collision(&traceOrigin, &nextPos, 1.0f);
        if (hitDistance != 0.0f) {
            if (gTraceResult != 0) {
                if (originYOffset < hitDistance) {
                    body->pos.y -= hitDistance - originYOffset;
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
            dispatch_flagged_callbacks(2, D_24F0E4);
        }
    }
}

