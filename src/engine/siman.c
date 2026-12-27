// The SI thread: does every access to the controllers, the Controller Paks and the EEPROM one after the other.
// Mario Party 2: part of 7E850.c.

#include "common.h"
#include "PR/os.h"
#include "engine/process.h"
#include "engine/siman.h"

// Creates the queues and the thread that talks to controllers, Rumble Paks and the EEPROM.
void InitSI(void) {
    siClientList = NULL;
    siClientListHead = NULL;
    osCreateMesgQueue(&siEventMesgQ, &siEventMesgBuf, 32);
    osSetEventMesg(OS_EVENT_SI, &siEventMesgQ, (OSMesg)32);
    osCreateMesgQueue(&HuSiMesgQ, &HuSiMesgBuf, 32);
    osCreateThread(&HuSiThread, 0x14, SIProc, NULL, &siClientList, HOS_PRIORITY_SIMGR);
    osStartThread(&HuSiThread);
}

// The head of the client list for an entry's type.
functionListEntry ** GetSIClientListTable(functionListEntry * entry) {
    switch (entry->type) {
    case 0:
        return &siClientList;
    case 1:
        return &siClientListHead;
    default:
        return NULL;
    }
}

/* Function Linked List Insertion */
// SI thread part of AddSIClient: puts the entry at the end of its list.
s32 _AddSIClient(functionListEntry* node) {
    functionListEntry* pYoungest;
    functionListEntry* child;

    // Add node as youngest child of a linked list
    pYoungest = (functionListEntry*) GetSIClientListTable(node);
    child = pYoungest->child;
    if (child != NULL) {
        pYoungest = child;
        if (pYoungest->child != NULL) {
            do {
                pYoungest = pYoungest->child;
            } while (pYoungest->child != NULL);
        }
    }
    pYoungest->child = node;
    node->child = NULL;
    return 0;
}

// Register a function to be called by the SI thread, and wait until it is added.
void AddSIClient(functionListEntry * entry, s16 type, void * func) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    HuSiMessage msgOut;

    msgOut.func = (HuSiFunc)&_AddSIClient;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;
    entry->func = func;
    entry->type = type;

    osCreateMesgQueue(&mq, &msgBuffer, OS_MESG_BLOCK);
    osSendMesg(&HuSiMesgQ, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, 1);
}

/* Function Linked List Deletion */
// SI thread part of RemoveSIClient: takes the entry off its list.
s32 _RemoveSIClient(functionListEntry* entry) {
    functionListEntry* cur;
    functionListEntry* prev;
    functionListEntry** root;

    root = GetSIClientListTable(entry);
    cur = *root;
    prev = NULL;
    // Search until the end of the list
    while (cur != NULL) {
        // Check if the node is the one we're looking for
        if (cur == entry) {
            // If this wasn't at the start of the list (previous node is nonnull), remove it from the list
            if (prev != NULL) {
                prev->child = entry->child;
            } else {
                // Otherwise set the root of the list to the next node
                *root = entry->child;
            }
            return 0;
        }
        prev = cur;        
        cur = cur->child;
    }
    return 0;
}

// Unregister a client and wait until it is removed.
void RemoveSIClient(void *entry) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    HuSiMessage msgOut;

    msgOut.func = (HuSiFunc)&_RemoveSIClient;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;
    
    osCreateMesgQueue(&mq, &msgBuffer, 1);
    osSendMesg(&HuSiMesgQ, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
}

/* Do all functions in functionList of type "type" */
// Call every client of one type.
void CallSIClient(s16 type) {
    functionListEntry* funcList;

    funcList = NULL;
    switch (type) {
    case 0:
        funcList = siClientList;
        break;
    case 1:
        funcList = siClientListHead;
        break;
    }
    if (funcList != NULL) {
        do {
            funcList->func();
            funcList = funcList->child;
        } while (funcList != 0);
    }
}

/* Wait for message to do all functions in a global function list
 * or to run custom functions?
 */
// SI thread. Message 1 is a retrace, 2 the reset button, anything else a request.
void SIProc(void* unused) {
    SchedClient client;
    HuSiMessage* msg;

    AddSchedulerClient(&client, &HuSiMesgQ, 3);

    while (TRUE) {
        osRecvMesg(&HuSiMesgQ, (OSMesg*) &msg, OS_MESG_BLOCK);       
        switch ((s32) msg) {
            case 1:
                CallSIClient((s16) 0);
                break;
            case 2:
                CallSIClient((s16) 1);
                break;
            default:
            {
                HuSiMessage* recvdMsg;
                recvdMsg = msg;
                recvdMsg->ret = recvdMsg->func(recvdMsg->arg);
                if (recvdMsg->recvQueue != NULL) {
                    osSendMesg(recvdMsg->recvQueue, NULL, OS_MESG_BLOCK);
                }
            }
        }
    }
}

// Run a function on the SI thread and return its result. type is SI_WAIT_*; with SI_WAIT_NONE the result is 0.
s32 RequestSIFunction(HuSiMessage * siMessg, HuSiFunc func, void * arg, s32 type) 
{
    OSMesgQueue msgQueue;
    OSMesg tmpMsg;

    siMessg->func = func;
    siMessg->arg = arg;
    siMessg->recvQueue = &msgQueue;
    osCreateMesgQueue(&msgQueue, &tmpMsg, 1);
    osSendMesg(&HuSiMesgQ, siMessg, OS_MESG_BLOCK);
    switch (type) {
    case SI_WAIT_NONE:
        siMessg->ret = 0;
        break;
    case SI_WAIT_BLOCK:
        osRecvMesg(&msgQueue, NULL, OS_MESG_BLOCK);
        break;
    case SI_WAIT_SLEEP:
        while (osRecvMesg(&msgQueue, NULL, OS_MESG_NOBLOCK)) {
            HuPrcVSleep();
        }
        break;
    }
    return siMessg->ret;
}
