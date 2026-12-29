typedef struct {
    u8 pad00[8];
    const s16 mode;
    u8 pad0A[0x2A];
} StageEntry;
typedef struct {
    s32 unk00;
    s32 first;
    s32 firstBusy;
    u8 pad0C[8];
    s32 second;
    s32 secondBusy;
} PendingPair;
typedef struct { s32 first, second; } ActivePair;
typedef struct { s16 first, second, request; } RequestPair;

void func_8023DF7C(void *, void *, s32, s32, s32, s32);
void func_80246F50(s32, s32);
s32 func_8025FE34(s32);
s32 func_80268AF8(s32);
void func_802C074C(s32, s32, s32);
void func_802C0C1C(s32);
void func_802C0C58(s32);
void func_802C0C90(s32, s32);
void func_802C0D88(s32, s32);
void func_802C0E80(s32);
void func_802C0F54(s32);
s32 func_802C13A8(void);
void load_first_slot_actor(s32);
void load_second_slot_actor(s32);
void start_slot_sound(s32);
void stop_slot_sound(s32);

extern const StageEntry D_209890[];
extern s32 gInputHeld;
extern s32 gInputPressed;
extern PendingPair gActorSlots;
extern s32 D_8002DBE4;
extern s32 D_8002DBE8;
extern s32 D_80030E34;
extern ActivePair D_80044E84;
extern s32 D_80044E88;
extern s16 D_80044E9A;
extern s32 D_800458F0;
extern s32 gLevelId;
extern RequestPair D_80075518;
extern u8 gCamera;
extern s32 D_800755F8;
extern s32 D_8007BD90;
extern u8 D_8007DB98;

void update_actor_slot_input(void) {
    s32 stageIdx, index;
    const StageEntry *stages;
    RequestPair *requests;
    
    stages = D_209890;
    index = gLevelId;

    { if (D_209890[index].mode == 1 && func_80268AF8(3)) {
        if (!func_80268AF8(4)) {
            stop_slot_sound(0);
            stop_slot_sound(1);
        }
        if ((gInputHeld & 0x200) && D_8002DBE4 == 7) {
            start_slot_sound(1);
        } else {
            stop_slot_sound(1);
        }
        if ((gInputHeld & 0x100) && gActorSlots.first == 7) {
            start_slot_sound(0);
        } else {
            stop_slot_sound(0);
        }
    }
    if (D_800458F0 != 0) {
        return;
    } }
    if (D_8007DB98 == 0) {
        PendingPair *pending;
        pending = &gActorSlots;
        if (pending->first != 0x1D && pending->second != 0x1D) {
            if (pending->first == -1 && pending->second == pending->first) {
                if (D_80044E84.first != pending->second) {
                    if (pending->firstBusy == 0 && func_8025FE34(D_80044E84.first)) {
                        func_80246F50(D_80044E84.first, 0);
                        func_802C074C(D_80044E84.first, 0, 0x14);
                    }
                    D_80044E84.first = -1;
                }
                if (D_80044E84.second != -1) {
                    if (D_8002DBE8 == 0 && func_8025FE34(D_80044E84.second)) {
                        func_80246F50(D_80044E84.second, 1);
                        func_802C074C(D_80044E84.second, 1, 0x14);
                    }
                    D_80044E88 = -1;
                }
            } else {
                D_80044E84.second = -1;
                D_80044E84.first = -1;
            }
        }
    }
    if ((gInputPressed & 0x100) && D_80030E34 < 3 && D_800755F8 == 0) {
        load_first_slot_actor(1);
    }
    if ((gInputPressed & 0x200) && D_80030E34 < 3) {
        if (D_800755F8 != 0) {
            goto check_pending;
        }
        load_second_slot_actor(1);
    }
    if (D_800755F8 == 0 && !(gInputHeld & 0x800)) {
        if (gActorSlots.first == 6) {
            requests = &D_80075518;
            if (requests->request != 0x7F && (gInputPressed & 0x100)) {
                func_8023DF7C(&gCamera, requests, 0x7F, 0xA, 0x28, 2);
                func_8023DF7C(&gCamera, requests, -1, 0xA, 0x28, 0);
            }
        }
        if (D_8002DBE4 == 6) {
            requests = &D_80075518;
            if (requests->request != 0x80 && (gInputPressed & 0x200)) {
                func_8023DF7C(&gCamera, requests, 0x80, 0xA, 0x28, 2);
                func_8023DF7C(&gCamera, requests, -1, 0xA, 0x28, 1);
            }
        }
        if (gActorSlots.first == 3 && D_80075518.first == -1) {
            if (D_80075518.request != 0x81) {
                func_8023DF7C(&gCamera, &D_80075518, 0x100, 0xA, 0x28, 0);
            }
        }
        if (D_8002DBE4 == 3 && D_80075518.second == -1) {
            if (D_80075518.request != 0x82) {
                func_8023DF7C(&gCamera, &D_80075518, 0x101, 0xA, 0x28, 1);
            }
        }
    }
check_pending:
    if (!((D_80044E9A | gInputPressed) & 0x700) || !func_802C13A8()) {
        return;
    }
    if ((u16)D_80044E9A & 0x400) {
        PendingPair *pending;
        pending = &gActorSlots;
        if (pending->first != -1 || (stageIdx = pending->second) != pending->first) {
            func_802C0C1C(0);
        } else {
            func_802C0C58(0);
            if (pending->first == stageIdx && pending->second == pending->first) {
                func_802C0C90(1, 0);
            }
        }
    }
    if (gInputPressed & 0x200) {
        if (D_8002DBE4 != -1) {
            if (gInputHeld & 0x800) {
                func_802C0F54(0);
            }
        } else {
            func_802C0C90(1, 0);
            if (!(gInputHeld & 0x800)) {
                D_8007BD90 = 1;
            }
        }
    }
    if (gInputPressed & 0x100) {
        if (gActorSlots.first != -1) {
            if (gInputHeld & 0x800) {
                func_802C0E80(0);
            }
        } else {
            func_802C0D88(1, 0);
            if (!(gInputHeld & 0x800)) {
                D_8007BD90 = 1;
            }
        }
    }
}


