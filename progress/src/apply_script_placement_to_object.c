typedef struct { f32 x,y,z; } Vec3;
typedef struct { u8 pad[0xC]; Vec3 vec0C; f32 f18,f1c,f20; Vec3 pos; } PlacementObject;
typedef struct { s32 p0,p1; PlacementObject *object; s32 p3,p4; } ObjectTypeEntry;
typedef struct { s32 a,idx; Vec3 pos; f32 f14,f18,f1c; } ScriptPlacementStep;
extern ObjectTypeEntry gObjectTypeTable[]; extern PlacementObject gCamera; extern Vec3 gPrevCameraPos;

/**
 * Apply one script placement step (called through a pointer/table, no
 * direct callers) and return the next step. The step's idx selects an
 * entry of gObjectTypeTable; its object receives the step's position
 * (+0x24) and the three floats at +0x18/+0x1C/+0x20 (from the step's
 * +0x14/+0x18/+0x1C), and its vector at +0x0C is zeroed. If the object
 * is gCamera, the new position is also saved to gPrevCameraPos first.
 * The step/stepCopy temporaries below are kept as in the original.
 */
ScriptPlacementStep *apply_script_placement_to_object(ScriptPlacementStep *stepIn_in) {
 ScriptPlacementStep *stepIn;
 ScriptPlacementStep *step;
 PlacementObject *object;
 object=gObjectTypeTable[stepIn_in->idx].object;
 stepIn=stepIn_in;
 stepIn_in=0;
 step=stepIn;
 object->pos.x=step->pos.x; object->pos.y=step->pos.y; object->pos.z=step->pos.z;
 if(object==&gCamera) gPrevCameraPos=object->pos;
 object->f18=step->f14; object->f1c=step->f18; object->f20=step->f1c;
 object->vec0C.x=0; object->vec0C.y=0; object->vec0C.z=0;
 return step+1;
}
