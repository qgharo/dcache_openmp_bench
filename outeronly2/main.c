#include "config.h"
#include "riscv.h"
#include "skot.h"

#define THREAD_VAL (*(unsigned int*) 0x800ffc00)

extern int main(void *data);
void add_hooks(void);

__attribute__((section(".skot")))
int sam_start(int argc, char **argv) {
    /**
     * Get the number of threads
     */
    unsigned int threads = THREAD_VAL;
    skd_init(threads, add_hooks);

    // Scheduler runs in main() to mimic #pramga
    // for (int i=0; i < threads; i++) {
    // skd_add_thread(&main, (void*)(long long)i);
    // }

    // skd_run();
    main(0);

    return 0;
};
