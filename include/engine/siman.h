#ifndef _SIMAN_H
#define _SIMAN_H

#include "PR/os.h"

#define HOS_PRIORITY_SIMGR 0x5A

// How RequestSIFunction waits for the result.
#define SI_WAIT_NONE 0
#define SI_WAIT_BLOCK 1 // the whole thread waits
#define SI_WAIT_SLEEP 2 // the process sleeps

typedef s32 (*HuSiFuncVoid)(void);
typedef s32 (*HuSiFunc)(void *);

typedef struct functionListEntryt {
    struct functionListEntryt *child;
    HuSiFuncVoid func;
    s16 type;
} functionListEntry;

typedef struct {
    HuSiFunc func;
    //functionListEntry *pFuncListEntry;
    void * arg;
    s32 ret;
    OSMesgQueue *recvQueue;
} HuSiMessage;

// Somebody who gets a message when an event of the scheduler happens
typedef struct SchedClient {
    /* 0x00 */ struct SchedClient *next;
    /* 0x04 */ OSMesgQueue *mq;
    /* 0x08 */ s32 mask; // the events it wants
} SchedClient; //sizeof 0x0C

void SIProc(void* arg0);

extern OSMesg siEventMesgBuf;
extern OSMesg HuSiMesgBuf;
extern OSThread HuSiThread;

extern functionListEntry *siClientList;
extern functionListEntry *siClientListHead;

extern OSMesgQueue siEventMesgQ;
extern OSMesgQueue HuSiMesgQ;

// Functions of nnsched.c
void AddSchedulerClient(SchedClient *c, OSMesgQueue *mq, s32 mask);
void RemoveSchedulerClient(SchedClient *c);

#endif
