#include "coremark.h"
#include "core_portme.h"

ee_u32 default_num_contexts = 1;

#if VALIDATION_RUN
volatile ee_s32 seed1_volatile = 0x3415;
volatile ee_s32 seed2_volatile = 0x3415;
volatile ee_s32 seed3_volatile = 0x66;
#elif PERFORMANCE_RUN
volatile ee_s32 seed1_volatile = 0x0;
volatile ee_s32 seed2_volatile = 0x0;
volatile ee_s32 seed3_volatile = 0x66;
#elif PROFILE_RUN
volatile ee_s32 seed1_volatile = 0x8;
volatile ee_s32 seed2_volatile = 0x8;
volatile ee_s32 seed3_volatile = 0x8;
#else
volatile ee_s32 seed1_volatile = 0x3415;
volatile ee_s32 seed2_volatile = 0x3415;
volatile ee_s32 seed3_volatile = 0x66;
#endif

volatile ee_s32 seed4_volatile = 1; // 1 iteration
volatile ee_s32 seed5_volatile = 0;

static ee_u8 static_memblk[TOTAL_DATA_SIZE];

void *portable_malloc(ee_size_t size) {
    return (void *)static_memblk;
}

void portable_free(void *p) {
    (void)p;
}

void portable_init(core_portable *p, int *argc, char *argv[]) {
    (void)argc;
    (void)argv;
    p->portable_id = 1;
}

void portable_fini(core_portable *p) {
    p->portable_id = 0;
}

CORE_TICKS get_time(void) {
    return 0;
}

void start_time(void) {}
void stop_time(void) {}

secs_ret time_in_secs(CORE_TICKS ticks) {
    (void)ticks;
    return 1;
}

void uart_send_char(char c) {
    volatile char *uart = (volatile char *)0xFFFFFFF4;
    *uart = c;
}

int ee_printf(const char *fmt, ...) {
    const char *p = fmt;
    while (*p) {
        uart_send_char(*p++);
    }
    return 0;
}
