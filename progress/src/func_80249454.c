int func_80108B30();
int randomNext();
void queue_sound(int, int, int);
void func_80249454(void *arg0) {
    if (*(short *)(*(char **)((char *)arg0 + 8) + 0x7A) == 0 && func_80108B30() == 0) {
        if (randomNext() & 0x100) {
            queue_sound(0x21, 0x3F, 0x7FFF);
        } else {
            queue_sound(0x20, 0x3F, 0x7FFF);
        }
    }
}

