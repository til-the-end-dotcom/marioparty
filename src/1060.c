// Start of the program: the first two threads.

#include "common.h"
#include "PR/os.h"

extern void HuMainThread(void);

extern OSThread gInitThread;
extern u8 gThread1Stack[];
extern OSThread gMainThread;
extern u8 gThread3Stack[];

void ultraMain(void);
void thread1_idle(void *arg);

// The program starts here: set the console up and start the first thread.
void ultraMain() {
    __osInitialize_common();
    osCreateThread(&gInitThread, 1, &thread1_idle, NULL, &gThread1Stack[2048], 10);
    osStartThread(&gInitThread);
}

// Start the main thread, then do nothing at the lowest priority.
void thread1_idle(void* arg) {
    osCreateThread(&gMainThread, 3, &HuMainThread, arg, gThread3Stack, 2);
    osStartThread(&gMainThread);
    osSetIntMask(0x3FFF01);
    osSetThreadPri(NULL, 0);

    // idle forever
    while (1) {}
}