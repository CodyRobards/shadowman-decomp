extern s32 gInputHeld;
extern struct { char pad[0x44]; char *p; } D_80075518;
extern char gCamera;
void func_8023DF7C(void *, void *, int, int, int, int);
int get_state_value(int);
void func_802CD7F0(int);

void func_802CDEE0(void) {
    if (!(gInputHeld & 0x100) || get_state_value(3) == 0) {
        *(f32 *)(D_80075518.p + 0x14C) = *(f32 *)0x218828;
        func_8023DF7C(&gCamera, &D_80075518, 0xDE, 0xA, 0, 0);
    }
    func_802CD7F0(0);
}

