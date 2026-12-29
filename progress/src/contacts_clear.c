extern int gCameraEventFlags;
extern char D_80044FB8[];

int contacts_clear(void) {
    int i;
    if (gCameraEventFlags & 1) return 1;
    for (i = 0; i < 5; i++) {
        char *e = D_80044FB8 + i * 12;
        if (*(int *)(e + 0x1C) == -1) break;
        if (*(unsigned char **)(e + 0x24) == 0) break;
        if ((*(unsigned char **)(e + 0x24))[1] & 0x20) return 0;
    }
    return 1;
}

