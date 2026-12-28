// 64DD support. Event 0 runs at power-on and checks for a drive. Event 1 looks for a disk of this game and starts it.
// Only shows a picture when something is wrong, with the error number of the drive.

#include "logos.h"
#include "2BAA10.h"

// Error number of the disk drive (LEO_ERROR_...), 0 = no error, -1 = a disk of another game.
s32 logosSequenceCopy_LeoError = 0;
// Picture for each message: other drive error, no memory expansion, disk of another game.
s32 logosSequenceCopy_MesAnimNoTbl[] = {0x00110000, 0x00110001, 0x00110002};

typedef struct RetraceClient {
    char unk_00[0x10];
} RetraceClient; //sizeof 0x10

// Also the stack of the reset thread, which starts at the end of this buffer.
extern u8 logosSequenceCopy_RetraceMesgBuf[];
extern OSThread logosSequenceCopy_ResetThread;
s32 HuSndDmaBufUsedGet(void);
void HuAudFXStopAll(void);
void logosSequenceCopy_ResetThreadStart(void);
void logosSequenceCopy_ResetThreadStop(void);
s32 logosSequenceCopy_DiskBoot(void);
extern OSMesgQueue logosSequenceCopy_RetraceQueue;

s32 LeoResetClear(void);
s32 LeoReadDiskID(LeoCommand *, u32 data, OSMesgQueue *);
void LeoBootGame(void *);

// Puts two digit sprites with the error number on the screen.
void logosSequenceCopy_ErrorNoSet(LogoSprite* sprite, s16 sprNo, s16 errorNo, s16 x, u16 y) {
    void* data;
    s32 digitNo;
    u8 digit;

    data = DataRead(0x110005);
    sprintf(pfStrBuf, "%02d", errorNo);

    for (digitNo = 0; digitNo < 2; digitNo++) {
        digit = pfStrBuf[digitNo];
        sprite->animNo[sprNo] = SprAnimRead(data);
        SprAnimSet(sprite->sprGrp, sprNo, sprite->animNo[sprNo], ASCII_DIGIT_TO_INT(digit));
        SprPrioSet(sprite->sprGrp, sprNo, 0xA);
        SprAttrSet(sprite->sprGrp, sprNo, 0x1000);
        SprPosSet(sprite->sprGrp, sprNo, x, y);
        HuSprColorAlphaSet(sprite->sprGrp, sprNo, 255, 255, 255, 255);
        sprNo += 1;
        x += 0x10;        
    }

    DataClose(data);
}

void MBSprSetInit(void);

// Process that shows the message for the drive error and then waits forever.
void logosSequenceCopy_ErrorMain(void) {
    s32 mesNo;
    void *data;
    LogoSprite *sprite;

    SetFadeInTypeAndTime(0, 0);
    MBSprSetInit();
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    sprite = MBSprSetCreate(6, 0);
    switch (logosSequenceCopy_LeoError) {
        case -1:
            mesNo = 2;
            break;
        case 0x2C:
            mesNo = 1;
            break;
        default:
            mesNo = 0;
            break;
        // LEO_ERROR_WAITING_NMI: the console is about to reset, so show nothing.
        case 0x25:
            while (1) {
            }
            break;
    }
    data = DataRead(logosSequenceCopy_MesAnimNoTbl[mesNo]);
    sprite->animNo[0] = SprAnimRead(data);
    SprAnimSet(sprite->sprGrp, 0, sprite->animNo[0], 0);
    SprPrioSet(sprite->sprGrp, 0, 10);
    SprAttrSet(sprite->sprGrp, 0, 0x1000);
    SprPosSet(sprite->sprGrp, 0, 160, 100);
    HuSprColorAlphaSet(sprite->sprGrp, 0, 255, 255, 255, 255);
    DataClose(data);
    data = DataRead(0x110003);
    sprite->animNo[1] = SprAnimRead(data);
    SprAnimSet(sprite->sprGrp, 1, sprite->animNo[1], 0);
    SprPrioSet(sprite->sprGrp, 1, 10);
    SprAttrSet(sprite->sprGrp, 1, 0x1000);
    SprPosSet(sprite->sprGrp, 1, 160, 160);
    HuSprColorAlphaSet(sprite->sprGrp, 1, 255, 255, 255, 255);
    DataClose(data);
    switch (mesNo) {
    case 0:
    case 2:
        data = DataRead(0x110006);
        sprite->animNo[2] = SprAnimRead(data);
        SprAnimSet(sprite->sprGrp, 2, sprite->animNo[2], 0);
        SprPrioSet(sprite->sprGrp, 2, 10);
        SprAttrSet(sprite->sprGrp, 2, 0x1000);
        SprPosSet(sprite->sprGrp, 2, 160, 190);
        HuSprColorAlphaSet(sprite->sprGrp, 2, 255, 255, 255, 255);
        DataClose(data);
    }
    // Own errors (-1) have no number.
    if (logosSequenceCopy_LeoError >= 0) {
        data = DataRead(0x110004);
        sprite->animNo[3] = SprAnimRead(data);
        SprAnimSet(sprite->sprGrp, 3, sprite->animNo[3], 0);
        SprPrioSet(sprite->sprGrp, 3, 10);
        SprAttrSet(sprite->sprGrp, 3, 0x1000);
        SprPosSet(sprite->sprGrp, 3, 160, 60);
        HuSprColorAlphaSet(sprite->sprGrp, 3, 255, 255, 255, 255);
        DataClose(data);
        logosSequenceCopy_ErrorNoSet(sprite, 4, logosSequenceCopy_LeoError, 176, 60);
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Event 0: checks for a disk drive and starts its manager, then goes to the logos.
void logosSequenceCopy_DriveCheck(void) {
    s32 exitF;

    exitF = 1;
    omInitObjMan(0xA, 0xA);
    LeoDriveExistBool = LeoDriveExist() == 1;
    if (LeoDriveExistBool != 0) {
        logosSequenceCopy_LeoError = LeoCACreateLeoManager(0x95, 0x96, &D_800ECDE8, 8);
        if (logosSequenceCopy_LeoError != 0) {
            LeoDriveExistBool = 0;
        } else if (osGetMemSize() < 0x800000) { //if memsize is less than 8MB
            omAddPrcObj(logosSequenceCopy_ErrorMain, 0x5000, 0, 0);
            // LEO_ERROR_RAMPACK_NOT_CONNECTED: a disk game needs the memory expansion.
            logosSequenceCopy_LeoError = 0x2C;
            exitF = 0;
        }
    }
    if (exitF != 0) {
        omOvlGotoEx(0x66, 0, 0x91);
    }
}

// Resets the drive when the RESET button is pressed while the disk is read.
void logosSequenceCopy_ResetThreadMain(void) {
    RetraceClient client;
    s32 mesg;

    osCreateMesgQueue(&logosSequenceCopy_ResetQueue, &logosSequenceCopy_ResetMesgBuf, 1);
    AddSchedulerClient((void *) &client, &logosSequenceCopy_ResetQueue, 2);
    osRecvMesg(&logosSequenceCopy_ResetQueue, (OSMesg) &mesg, 1);
    if (mesg == 2) {
        LeoReset();
    }
    RemoveSchedulerClient(&client);
    osDestroyThread(NULL);
}

void logosSequenceCopy_ResetThreadStart(void) {
    osCreateThread(&logosSequenceCopy_ResetThread, 1, (void *)logosSequenceCopy_ResetThreadMain, NULL, &logosSequenceCopy_RetraceMesgBuf[0x808], 10);
    osStartThread(&logosSequenceCopy_ResetThread);
} //https://decomp.me/scratch/rZb4x

void logosSequenceCopy_ResetThreadStop(void) {
    osSendMesg(&logosSequenceCopy_ResetQueue, 0, 1);
}

// Reads blocks from the disk and waits for the end. Returns the error number of the drive.
s32 logosSequenceCopy_DiskRead(s32 buf, s32 lba, s32 blockNum) {
    LeoCommand cmd;
    s32 error;

    LeoReadWrite(&cmd, 0, lba, buf, blockNum, &logosSequenceCopy_LeoQueue);
    osRecvMesg(&logosSequenceCopy_LeoQueue, (OSMesg) &error, 1);
    return error;
}

// Looks for a disk with the game code "ELBE" and starts the program on it. Only returns when that failed.
s32 logosSequenceCopy_DiskBoot(void) {
    s32 *buffer = (s32 *) 0x80400000;
    LeoCommand cmd;
    UnkDiskID diskID;
    s32 error;
    s16 retry;

    osCreateMesgQueue(&logosSequenceCopy_LeoQueue, logosSequenceCopy_LeoMesgBuf, 1);
    for (retry = 30; retry != 0; retry--) {
        LeoResetClear();
        LeoReadDiskID(&cmd, &diskID, &logosSequenceCopy_LeoQueue);
        osRecvMesg(&logosSequenceCopy_LeoQueue, (OSMesg *) &error, OS_MESG_BLOCK);
        if (error == 0) {
            break;
        }
        // LEO_ERROR_POWERONRESET_DEVICERESET_OCCURED goes away after a retry.
        if (error != 0x2B) {
            return error;
        }
        osRecvMesg(&logosSequenceCopy_RetraceQueue, NULL, OS_MESG_BLOCK);
    }
    if (retry != 0) {
        if (bcmp(&diskID, "ELBE", 4) != 0) {
            return -1;
        }
        // The first block says where the program is and how long it is.
        error = logosSequenceCopy_DiskRead((s32) buffer, 0x31, 1);
        if (error != 0) {
            return error;
        }
        error = logosSequenceCopy_DiskRead((s32) buffer, buffer[0], buffer[1]);
        if (error == 0) {
            LeoBootGame((void *) 0x80400000);
            return -1;
        }
    }
    return error;
}

// Event 1: stops all sound and tries to start a disk. Goes back to the previous overlay when there is none.
void logosSequenceCopy_DiskCheck(void) {
    RetraceClient client;
    s32 i;
    s32 returnF;

    returnF = 1;
    omInitObjMan(0xA, 0xA);

    if (LeoDriveExistBool != 0) {
        osCreateMesgQueue(&logosSequenceCopy_RetraceQueue, &logosSequenceCopy_RetraceMesgBuf, 1);
        AddSchedulerClient((void *) &client, &logosSequenceCopy_RetraceQueue, 1);
        HuAudSeqStop();
        HuAudFXStopAll();
        
        for (i = 5; i != 0; i--) {
            osRecvMesg(&logosSequenceCopy_RetraceQueue, NULL, 1);
        }

        while (HuSndDmaBufUsedGet() != 0) {
            osRecvMesg(&logosSequenceCopy_RetraceQueue, NULL, 1);
        }

        logosSequenceCopy_ResetThreadStart();
        logosSequenceCopy_LeoError = logosSequenceCopy_DiskBoot();
        logosSequenceCopy_ResetThreadStop();
        RemoveSchedulerClient(&client);

        // LEO_ERROR_MEDIUM_NOT_PRESENT is not an error here: there is just no disk.
        if ((logosSequenceCopy_LeoError != 0) && (logosSequenceCopy_LeoError != 0x2A)) {
            omAddPrcObj(logosSequenceCopy_ErrorMain, 0x5000U, 0, 0);
            returnF = 0;
        }
    }

    if (returnF != 0) {
        omOvlReturnEx(1);
    }
}
