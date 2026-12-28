/* Minimal cooperative libultra runtime for the Shadowman 64-bit PC probe. */
#define _GNU_SOURCE
#include <pthread.h>
#include <execinfo.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

typedef struct PcAlias { unsigned int n64; void *host; } PcAlias;
extern PcAlias pc_aliases[];
extern unsigned char D_800285E0[];
static struct { char pad[4]; int pri; } pc_os_current = { {0}, 0 };

typedef struct PcThread PcThread;
typedef struct {
    void *mq;
    int msgCount;
    int validCount;
    int first;
    uintptr_t *buf;
    int used;
} PcQueue;

enum { T_CREATED, T_READY, T_WAITING, T_STOPPED, T_DONE };
#define MAX_QUEUES 256
#define MAX_EVENTS 32
#define STACK_SIZE (1024 * 1024)

struct PcThread {
    void *os;
    int id;
    int pri;
    int state;
    unsigned long long ready_at;
    void (*entry)(void *);
    uintptr_t raw_entry;
    uintptr_t arg;
    pthread_t host;
    int started;
    pthread_cond_t turn;
    void *waiting_on;
    int block_logged;
    PcThread *next;
};

static pthread_mutex_t pc_lock = PTHREAD_MUTEX_INITIALIZER;
static PcThread *pc_threads;
static PcThread *pc_running;
static _Thread_local PcThread *pc_self;
static unsigned long long pc_ticks;
static PcQueue pc_queues[MAX_QUEUES];
static void *pc_event_queue[MAX_EVENTS];
static uintptr_t pc_event_msg[MAX_EVENTS];
static unsigned int pc_count_clock = 0x100000;

static void *pc_resolve_entry(uintptr_t raw) {
    for (int i = 0; pc_aliases[i].host != NULL; i++)
        if ((uintptr_t)pc_aliases[i].n64 == raw) return pc_aliases[i].host;
    return NULL;
}

static PcThread *pc_find(void *os) {
    for (PcThread *p = pc_threads; p; p = p->next)
        if (p->os == os) return p;
    return NULL;
}

static void pc_make_ready(PcThread *p) {
    p->state = T_READY;
    p->waiting_on = NULL;
    p->ready_at = ++pc_ticks;
}

static void pc_schedule(void) {
    PcThread *best = NULL;
    for (PcThread *p = pc_threads; p; p = p->next)
        if (p->state == T_READY && (!best || p->pri > best->pri ||
            (p->pri == best->pri && p->ready_at < best->ready_at))) best = p;
    pc_running = best;
    pc_os_current.pri = best ? best->pri : 0;
    *(void **)D_800285E0 = &pc_os_current;
    if (best) pthread_cond_signal(&best->turn);
}

static void pc_wait_turn(PcThread *me) {
    while (pc_running != me || me->state != T_READY)
        pthread_cond_wait(&me->turn, &pc_lock);
}

static void pc_after_wake(PcThread *woken) {
    if (pc_self && woken && woken->pri > pc_self->pri) {
        pc_self->ready_at = ++pc_ticks;
        pc_schedule();
        pc_wait_turn(pc_self);
    } else if (!pc_self && woken) {
        if (!pc_running) pc_schedule();
    }
}

static PcThread *pc_wake_one(void *mq) {
    PcThread *best = NULL;
    for (PcThread *p = pc_threads; p; p = p->next)
        if (p->state == T_WAITING && p->waiting_on == mq && (!best || p->pri > best->pri)) best = p;
    if (best) pc_make_ready(best);
    return best;
}

static void *pc_host_entry(void *arg) {
    PcThread *me = (PcThread *)arg;
    pc_self = me;
    pthread_mutex_lock(&pc_lock);
    pc_wait_turn(me);
    pthread_mutex_unlock(&pc_lock);
    if (me->entry) me->entry((void *)me->arg);
    pthread_mutex_lock(&pc_lock);
    me->state = T_DONE;
    pc_self = NULL;
    pc_schedule();
    pthread_mutex_unlock(&pc_lock);
    return NULL;
}

/* ---- threads ---- */
static void pc_create_thread(void *t, int id, uintptr_t entry, uintptr_t arg, uintptr_t sp, int pri) {
    (void)sp;
    pthread_mutex_lock(&pc_lock);
    PcThread *p = pc_find(t);
    if (!p) {
        p = (PcThread *)calloc(1, sizeof(*p));
        pthread_cond_init(&p->turn, NULL);
        p->os = t;
        p->next = pc_threads;
        pc_threads = p;
    }
    p->id = id;
    p->pri = pri;
    p->raw_entry = entry;
    p->entry = NULL;
    p->arg = arg;
    p->state = T_CREATED;
    pthread_mutex_unlock(&pc_lock);
}

static void pc_start_thread(void *t) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = pc_find(t);
    if (p && (p->state == T_CREATED || p->state == T_STOPPED)) {
        if (!p->entry) {
            void *h = pc_resolve_entry(p->raw_entry);
            if (!h) fprintf(stderr, "[rt] UNRESOLVED thread entry 0x%lx (t=%p)\n", (unsigned long)p->raw_entry, t);
            p->entry = (void (*)(void *))h;
        }
        pc_make_ready(p);
        if (!p->started) {
            p->started = 1;
            pthread_attr_t attr;
            pthread_attr_init(&attr);
            void *stack = mmap(NULL, STACK_SIZE, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT | MAP_STACK, -1, 0);
            if (stack != MAP_FAILED) {
                pthread_attr_setstack(&attr, stack, STACK_SIZE);
            } else {
                pthread_attr_setstacksize(&attr, STACK_SIZE);
            }
            pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
            pthread_create(&p->host, &attr, pc_host_entry, p);
            pthread_attr_destroy(&attr);
        }
        pc_after_wake(p);
    }
    pthread_mutex_unlock(&pc_lock);
}

static void pc_set_thread_pri(void *t, int pri) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = t ? pc_find(t) : pc_self;
    if (p) {
        p->pri = pri;
        if (p == pc_self) { pc_os_current.pri = pri; *(void **)D_800285E0 = &pc_os_current; }
        if (pc_self && pc_self->state == T_READY) {
            pc_self->ready_at = ++pc_ticks;
            pc_schedule();
            pc_wait_turn(pc_self);
        }
    }
    pthread_mutex_unlock(&pc_lock);
}

static int pc_get_thread_pri(void *t) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = t ? pc_find(t) : pc_self;
    int pri = p ? p->pri : 0;
    pthread_mutex_unlock(&pc_lock);
    return pri;
}

static int pc_get_thread_id(void *t) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = t ? pc_find(t) : pc_self;
    int id = p ? p->id : 0;
    pthread_mutex_unlock(&pc_lock);
    return id;
}

static void pc_yield_thread(void) {
    pthread_mutex_lock(&pc_lock);
    if (pc_self) {
        pc_self->ready_at = ++pc_ticks;
        pc_schedule();
        pc_wait_turn(pc_self);
    }
    pthread_mutex_unlock(&pc_lock);
}

/* ---- message queues ---- */
static PcQueue *pc_queue(void *mq, int create) {
    for (int i = 0; i < MAX_QUEUES; i++)
        if (pc_queues[i].used && pc_queues[i].mq == mq) return &pc_queues[i];
    if (!create) return NULL;
    for (int i = 0; i < MAX_QUEUES; i++) {
        if (!pc_queues[i].used) {
            PcQueue *q = &pc_queues[i];
            memset(q, 0, sizeof(*q));
            q->used = 1;
            q->mq = mq;
            q->msgCount = 8;
            q->buf = (uintptr_t *)calloc(8, sizeof(uintptr_t));
            return q;
        }
    }
    return NULL;
}

static void pc_create_queue(void *mq, void *buf, int count) {
    (void)buf;
    pthread_mutex_lock(&pc_lock);
    PcQueue *q = pc_queue(mq, 1);
    if (q) {
        if (q->buf) free(q->buf);
        if (count <= 0) count = 1;
        q->msgCount = count;
        q->validCount = 0;
        q->first = 0;
        q->buf = (uintptr_t *)calloc(count, sizeof(uintptr_t));
    }
    pthread_mutex_unlock(&pc_lock);
}

static int pc_mq_ready(PcQueue *q, int want_msg) { return want_msg ? q->validCount > 0 : q->validCount < q->msgCount; }

static int pc_block_on(PcQueue *q, int flag, int want_msg) {
    while (!pc_mq_ready(q, want_msg)) {
        if (flag == 0 || !pc_self) return -1;
        pc_self->state = T_WAITING;
        pc_self->waiting_on = q->mq;
        pc_schedule();
        pc_wait_turn(pc_self);
    }
    return 0;
}

static int pc_send_mesg(void *mq, uintptr_t msg, int flag, int jam) {
    pthread_mutex_lock(&pc_lock);
    PcQueue *q = pc_queue(mq, 1);
    if (!q) { pthread_mutex_unlock(&pc_lock); return -1; }
    if (pc_block_on(q, flag, 0) < 0) { pthread_mutex_unlock(&pc_lock); return -1; }
    if (jam) {
        q->first = (q->first + q->msgCount - 1) % q->msgCount;
        q->buf[q->first] = msg;
    } else {
        q->buf[(q->first + q->validCount) % q->msgCount] = msg;
    }
    q->validCount++;
    pc_after_wake(pc_wake_one(mq));
    pthread_mutex_unlock(&pc_lock);
    return 0;
}

static int pc_recv_mesg(void *mq, void *msg_out, int flag) {
    pthread_mutex_lock(&pc_lock);
    PcQueue *q = pc_queue(mq, 1);
    if (!q) { pthread_mutex_unlock(&pc_lock); return -1; }
    if (pc_block_on(q, flag, 1) < 0) { pthread_mutex_unlock(&pc_lock); return -1; }
    uintptr_t msg = q->buf[q->first];
    q->first = (q->first + 1) % q->msgCount;
    q->validCount--;
    if (msg_out) *(uint32_t *)msg_out = (uint32_t)msg;
    pc_after_wake(pc_wake_one(mq));
    pthread_mutex_unlock(&pc_lock);
    return 0;
}

static void pc_set_event_mesg(int event, void *mq, uintptr_t msg) {
    if (event < 0 || event >= MAX_EVENTS) return;
    pthread_mutex_lock(&pc_lock);
    pc_event_queue[event] = mq;
    pc_event_msg[event] = msg;
    pthread_mutex_unlock(&pc_lock);
}

void pc_post_event(int event) {
    if (event < 0 || event >= MAX_EVENTS) return;
    pthread_mutex_lock(&pc_lock);
    void *mq = pc_event_queue[event];
    uintptr_t msg = pc_event_msg[event];
    pthread_mutex_unlock(&pc_lock);
    if (mq) pc_send_mesg(mq, msg, 0, 0);
}

static void pc_map_zero(uintptr_t addr, size_t len) {
    void *p = mmap((void *)addr, len, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    if (p == MAP_FAILED) {
        fprintf(stderr, "[rt] mmap 0x%lx len 0x%zx failed\n", (unsigned long)addr, len);
    }
}

static unsigned long pc_sp_tasks;
static void *pc_vi_timer_thread(void *arg) {
    (void)arg;
    struct timespec ts = { 0, 16666667 };
    for (;;) {
        nanosleep(&ts, NULL);
        pthread_mutex_lock(&pc_lock);
        int active = 0;
        for (PcThread *p = pc_threads; p; p = p->next) if (p->state != T_DONE) active++;
        pthread_mutex_unlock(&pc_lock);
        if (active) pc_post_event(7);
    }
    return NULL;
}

static void pc_fixup_low_data(void) {
    /* Convert selected low-RAM data blocks from the raw big-endian ROM copy
       into the native little-endian values expected by the compiled C. */
    for (int i = 0; i < 13; i++) {
        unsigned char *p = (unsigned char *)0x2D6D80UL + i * 4;
        unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                         ((unsigned int)p[2] << 8) | p[3];
        *(unsigned int *)p = v;
    }
    for (int i = 0; i < 2; i++) {
        unsigned char *d = (unsigned char *)0x201FD0UL + i * 8;
        unsigned int pad = ((unsigned int)d[0] << 24) | ((unsigned int)d[1] << 16) |
                           ((unsigned int)d[2] << 8) | d[3];
        unsigned short w = (unsigned short)((d[4] << 8) | d[5]);
        unsigned short h = (unsigned short)((d[6] << 8) | d[7]);
        *(unsigned int *)(d + 0) = pad;
        *(unsigned short *)(d + 4) = w;
        *(unsigned short *)(d + 6) = h;
    }
}

static void pc_seed_rom_words(unsigned int ram, unsigned int end) {
    for (unsigned int a = ram; a < end; a += 4) {
        const unsigned char *s = (const unsigned char *)(uintptr_t)(0xB0000000UL + (a - 0x7FFFF400UL));
        unsigned int v = ((unsigned int)s[0] << 24) | ((unsigned int)s[1] << 16) |
                         ((unsigned int)s[2] << 8) | s[3];
        *(unsigned int *)(uintptr_t)a = v;
    }
}

static void pc_seed_n64_static(void) {
    /* Populate numeric KSEG0 addresses the game dereferences directly from
       low data tables.  RAM 0x80045e00..0x80046374 is loaded from ROM file
       offset 0x46a00..0x46f74 (first 1MB boot load) and is numeric data. */
    pc_seed_rom_words(0x80045e00u, 0x80046374u);
    /* OSTask templates at 0x8002C1C0 (two 0x40-byte tasks): type/flags and
       default ucode/stack sizes come from the initial data segment. */
    pc_seed_rom_words(0x8002C1C0u, 0x8002C240u);
}

static void pc_install_trampolines(void) {
    /* N64 overlays in this game run at low virtual addresses 0x0010xxxx..0x002Dxxxx
       (the low 28-bit aliases of the decomp function addresses).  Install an
       absolute-jump trampoline to the host implementation for every alias. */
    for (int i = 0; pc_aliases[i].host != NULL; i++) {
        unsigned int a = pc_aliases[i].n64;
        if (a >= 0x00100000u && a < 0x00300000u) {
            unsigned char *p = (unsigned char *)(uintptr_t)a;
            p[0] = 0xFF; p[1] = 0x25; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0;
            *(uintptr_t *)(p + 6) = (uintptr_t)pc_aliases[i].host;
        }
    }
}

static unsigned long pc_frames;
static unsigned long pc_swaps;
void pc_frame_tick(void) { pc_frames++; }
void pc_log(const char *s) { (void)s; }
void pc_log_hex(unsigned a, unsigned b) { (void)a; (void)b; }
void pc_fixup_payload(void *base, unsigned int size) {
    unsigned char *b = (unsigned char *)base;
    unsigned int i, str = size;
    if (!b || size < 8) return;
    for (i = 0; i + 4 <= size; i++) {
        int ok = 1;
        for (int j = 0; j < 4; j++) {
            unsigned char c = b[i + j];
            if (c < 0x20 || c >= 0x7f) { ok = 0; break; }
        }
        if (ok) { str = i; break; }
    }
    str &= ~3u;
    for (i = 0; i + 4 <= str; i += 4) {
        unsigned int v = ((unsigned int)b[i] << 24) | ((unsigned int)b[i + 1] << 16) |
                         ((unsigned int)b[i + 2] << 8) | b[i + 3];
        *(unsigned int *)(b + i) = v;
    }
}

/* ---- public runtime entry points used by generated game C ---- */
void pc_runtime_init(void) {
    /* N64 MMIO windows and low-RDRAM/KSEG0 aliases the decompiled code touches as raw addresses. */
    pc_map_zero(0x00100000, 0x00300000); /* low physical RAM below our 0x400000 executable */
    mprotect((void *)0x00100000UL, 0x00300000, PROT_READ | PROT_WRITE | PROT_EXEC);
    pc_map_zero(0x80000000, 0x00800000); /* KSEG0 RDRAM alias (game data symbols and 0x80600000 resource page) */
    pc_map_zero(0xA4000000, 0x01000000); /* RCP registers: VI/AI/SP/DP/PI/SI/MI */
    {
        int fd = open("/home/d00mnukem/Decomp/shadowman-decomp/baserom.z64", O_RDONLY);
        if (fd >= 0) {
            void *rom = mmap((void *)0xB0000000UL, 0x02000000, PROT_READ | PROT_WRITE,
                             MAP_PRIVATE | MAP_FIXED, fd, 0);
            if (rom == MAP_FAILED) fprintf(stderr, "[rt] ROM mmap at 0xB0000000 failed\n");
            close(fd);
        } else {
            fprintf(stderr, "[rt] could not open baserom.z64 for ROM mapping\n");
            pc_map_zero(0xB0000000, 0x02000000);
        }
    }
    /* Initial resource page copied by the game's boot code: ROM 0x1DEFBE0 -> RDRAM 0x80600000,
       also visible at low virtual 0x00200000.  Keep it raw (big-endian) as a PI DMA would. */
    {
        extern unsigned char D_80045C80[];
        const unsigned int *src = (const unsigned int *)0xB1DEFBE0UL;
        memcpy((void *)0x80600000UL, src, 0xDF000);
        memcpy((void *)0x00200000UL, src, 0xDF000);
        /* Low-address string constants referenced directly as symbols by generated C. */
        {
            extern unsigned char D_21B198[];
            extern unsigned char D_21B19C[];
            memcpy(D_21B198, (void *)0x21B198UL, 0x400);
            memcpy(D_21B19C, (void *)0x21B19CUL, 0x400);
        }
        /* Scene-name table at RAM 0x80045C80 comes from ROM 0x46880 (first 1MB boot load). */
        for (int i = 0; i < 0x4B; i++) {
            unsigned int a = ((const unsigned int *)0xB0046880UL)[i * 2];
            unsigned int b = ((const unsigned int *)0xB0046880UL)[i * 2 + 1];
            *(unsigned int *)(D_80045C80 + i * 8) = __builtin_bswap32(a);
            *(unsigned int *)(D_80045C80 + i * 8 + 4) = __builtin_bswap32(b);
        }
        {
            extern unsigned int D_8002D214[];
            extern unsigned int D_800278A0[];
            /* Video mode key-table pointer array (RAM 0x8002D214 from ROM 0x2DE14). */
            for (int i = 0; i < 12; i++)
                D_8002D214[i] = __builtin_bswap32(((const unsigned int *)0xB002DE14UL)[i]);
            /* VI register tables at RAM 0x800278A0 (ROM 0x284A0). */
            for (int i = 0; i < 0x1000 / 4; i++)
                D_800278A0[i] = __builtin_bswap32(((const unsigned int *)0xB00284A0UL)[i]);
        }
    }
    pc_fixup_low_data();
    pc_seed_n64_static();
    pc_install_trampolines();
    pthread_t vt;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&vt, &attr, pc_vi_timer_thread, NULL);
    pthread_attr_destroy(&attr);
    fprintf(stderr, "[rt] runtime init complete\n");
}

void pc_runtime_wait(double seconds) {
    struct timespec ts = { 0, 10000000 };
    int loops = (int)(seconds * 100.0);
    for (int i = 0; i < loops; i++) {
        nanosleep(&ts, NULL);
        pthread_mutex_lock(&pc_lock);
        int active = 0, total = 0;
        for (PcThread *p = pc_threads; p; p = p->next) { total++; if (p->state != T_DONE) active++; }
        pthread_mutex_unlock(&pc_lock);
        if (total && active == 0) break;
    }
    pthread_mutex_lock(&pc_lock);
    int active = 0, total = 0;
    for (PcThread *p = pc_threads; p; p = p->next) {
        total++;
        if (p->state != T_DONE) active++;
    }
    pthread_mutex_unlock(&pc_lock);
    fprintf(stderr, "[rt] wait done: frames=%lu sp_tasks=%lu swaps=%lu threads=%d/%d active\n",
            pc_frames, pc_sp_tasks, pc_swaps, active, total);
}

/* Auto-named libultra functions called by the decompiled C. */
void func_80116790(void *t, int id, uintptr_t entry, uintptr_t arg, uintptr_t sp, int pri) {
    pc_create_thread(t, id, entry, arg, sp, pri);
}
void func_801171A0(void *t) { pc_start_thread(t); }
void func_80117040(void *t, int pri) { pc_set_thread_pri(t, pri); }
void func_80116D80(void *mq, void *msg, int flag) { pc_recv_mesg(mq, msg, flag); }
void func_80116EB0(void *mq, uintptr_t msg, int flag) { pc_send_mesg(mq, msg, flag, 0); }
void func_80116C40(void *mq, uintptr_t msg, int flag) { pc_send_mesg(mq, msg, flag, 1); }
void func_80116FE0(int event, void *mq, uintptr_t msg) { pc_set_event_mesg(event, mq, msg); }
void osCreateMesgQueue(void *mq, void *buf, int count) { pc_create_queue(mq, buf, count); }

/* Standard libultra names too, in case a matched C file calls them directly. */
void osCreateThread(void *t, int id, void (*entry)(void *), void *arg, void *sp, int pri) {
    pc_create_thread(t, id, (uintptr_t)entry, (uintptr_t)arg, (uintptr_t)sp, pri);
}
void osStartThread(void *t) { pc_start_thread(t); }
void osSetThreadPri(void *t, int pri) { pc_set_thread_pri(t, pri); }
int  osGetThreadPri(void *t) { return pc_get_thread_pri(t); }
int  osGetThreadId(void *t) { return pc_get_thread_id(t); }
void osYieldThread(void) { pc_yield_thread(); }
int  osRecvMesg(void *mq, void *msg, int flag) { return pc_recv_mesg(mq, msg, flag); }
int  osSendMesg(void *mq, uintptr_t msg, int flag) { return pc_send_mesg(mq, msg, flag, 0); }
int  osJamMesg(void *mq, uintptr_t msg, int flag) { return pc_send_mesg(mq, msg, flag, 1); }
void osSetEventMesg(int event, void *mq, uintptr_t msg) { pc_set_event_mesg(event, mq, msg); }

/* Basic CPU/OS probes. */
void func_80116920(void) { fprintf(stderr, "[rt] OS init\n"); }
unsigned int __osGetSR(void) { return 0; }
void __osSetSR(unsigned int v) { (void)v; }
int  __osDisableInt(void) { return 0; }
void __osRestoreInt(int v) { (void)v; }
void __osSetCompare(unsigned int v) { (void)v; }
unsigned int osGetCount(void) { return pc_count_clock += 12345; }
unsigned int func_801168A0(void) { return pc_count_clock += 12345; }
void func_80116200(void *mode) { (void)mode; }
/* Synchronous cartridge/ROM transfer helper (matches func_801062CC's call signature). */
void func_801062CC(uintptr_t src, void *dst, unsigned int size) {
    const unsigned char *s = (const unsigned char *)src;
    unsigned char *d = (unsigned char *)dst;
    if (!d || !s) return;
    memmove(d, s, size);
    /* N64 low virtual 0x00200000 is an alias of RDRAM 0x80600000 (copied resource page). */
    if ((uintptr_t)d >= 0x80600000UL && (uintptr_t)d < 0x80600000UL + 0x400000UL) {
        unsigned char *alias = (unsigned char *)((uintptr_t)d - 0x80400000UL);
        memmove(alias, s, size);
        pc_fixup_low_data();
        pc_install_trampolines();
    }
}
void osSpTaskStartGo(void *task) {
    (void)task;
    pc_sp_tasks++;
    pc_post_event(4);
    pc_post_event(9);
}
void osViSwapBuffer(uintptr_t framebuffer) {
    unsigned int vc = *(volatile unsigned int *)(uintptr_t)0x80027784U;
    pc_swaps++;
    if (vc) {
        *(volatile unsigned short *)(uintptr_t)vc = (unsigned short)(*(volatile unsigned short *)(uintptr_t)vc | 0x10);
        *(volatile unsigned int *)(uintptr_t)(vc + 4) = (unsigned int)framebuffer;
    }
}
void osUnmapTLB(int idx) { (void)idx; }
void osWritebackDCacheAll(void) {}
int  osSetTimer(void *timer, unsigned long long count, unsigned long long interval, void *mq, uintptr_t msg) {
    (void)timer; (void)count; (void)interval;
    if (mq) pc_send_mesg(mq, msg, 0, 0);
    return 0;
}
int __osSiRawStartDma(int dir, void *ram) {
    (void)dir; (void)ram;
    pc_post_event(5);
    return 0;
}
