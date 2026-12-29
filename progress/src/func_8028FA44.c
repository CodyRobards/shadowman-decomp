void func_8027003C();
void func_8027006C(void);
void turn_body_yaw(f32);
extern void *gActor;
typedef struct { unsigned char pad[0x44]; s32 value; unsigned char pad_48[0x56]; s16 field_9E; unsigned char pad_A0[4]; s16 field_A4; } __repair_record;
void func_8028FA44(void) {
 func_8027003C();
 ((__repair_record *)gActor)->field_A4=1;
 ((__repair_record *)gActor)->field_9E=0x19;
 ((__repair_record *)gActor)->value |= 0x08000008;
 ((__repair_record *)gActor)->value |= 0x20004;
 ((__repair_record *)gActor)->value |= 0x10080;
 turn_body_yaw(*((f32 *)0x21560C));
 func_8027006C();
}
