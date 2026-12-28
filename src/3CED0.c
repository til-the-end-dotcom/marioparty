// The view of the whole board, with icons for the places and a line from each player's box to their position.
// Mario Party 2: the MBMapFull functions.

#include "common.h"
#include "spaces.h"
#include "game/sprite.h"
#include "game/object.h"

typedef struct StarGlowData {
    s16 sprGrp;
    s16 sprNo;
} StarGlowData;

static void MBMapFullStarGrow(void);

static Process* MBMapFullStarGlowCreate(s16 sprGrp, s16 sprNo);

static void MBMapFullLinePosFix(MBSprSet* line, s16 playerNo);
extern s16 mbMapFullPlayerPosX[];
extern s16 mbMapFullPlayerPosY[];

void MBMapFullLineKill(void);
extern MBSprSet* mbMapFullLineTbl[];

void MBMapFullLineFlash(void);
extern s16 mbMapFullSelPlayer;

#define MB_MAX_PLAYERS 4

void MBMapFullLineCreate(void);

typedef struct MapIcon {
    /* 0x00 */ s8 type;
    /* 0x04 */ Object *object;
    /* 0x08 */ Process *process;
    /* 0x0C */ s16 ofsX;
    /* 0x0E */ s16 ofsY;
} MapIcon;
extern MapIcon mbMapFullIconTbl[20];
extern s32 mbMapFullBackNo;
extern s8 HmfPauseF;
extern s32 mbBackNo;
extern u16 mbMapFullStat;

void MBItemViewExec(s32 playerNo);
void MBMapFullMain(void);

void MBStatusHideAll(void);
void MBDiceBlockDispOff(s32 playerNo);
void MBBackTPLvlSet(s32 arg0);
void MBStatusShowAll(void);

extern s16 mbMapFullIconNum;

s32 mbMapFullIconFileTbl[] = {
    0xA010C, 0xA010D, 0xA010E, 0xA010F, 0xA0110, 0xA0111, 0xA0109, 0xA0105, 0xA0108, 0xA0107,
    0xA0106
};

s16 mbMapFullSelMoveTbl[][4] = { { 0, 2, 0, 1 }, { 0, 2, -1, 0 }, { -2, 0, 0, 1 }, { -2, 0, -1, 0 } };
s16 mbMapFullBoxPosXTbl[] = { 66, 252, 66, 252 };
s16 mbMapFullBoxPosYTbl[] = { 30, 30, 210, 210 };
s32 mbMapFullCharFileTbl[] = { 0xA010C, 0xA010D, 0xA010E, 0xA010F, 0xA0110, 0xA0111 };
s32 mbMapPlayerFileTbl[] = { 110, 111, 112, 113, 114, 115 };

// Set the background of the full map and empty its list of icons.
void MBMapFullInit(s32 backNo) {
    s32 i;

    mbMapFullBackNo = backNo;
    for (i = 0; i < 0x14; i++) {
        mbMapFullIconTbl[i].type = -1;
    }
    mbMapFullIconNum = 0;
}

// Called when the board closes. Does nothing.
void MBMapFullClose(void) {
}

// Add an icon to the full map, at this offset from the object.
void MBMapFullIconAdd(s8 type, void *object, s32 ofsX, s32 ofsY) {
    u16 no;
    MapIcon *icon;

    no = mbMapFullIconNum;
    mbMapFullIconNum = no + 1;
    icon = &mbMapFullIconTbl[(s16) no];
    icon->type = type;
    icon->object = object;
    icon->ofsX = ofsX;
    icon->ofsY = ofsY;
}

// Delete the glow processes of the full map icons.
void MBMapFullStarGlowKill(void) {
    MapIcon *entry;
    s32 i;

    for (i = 0; i < 20; i++) {
        entry = &mbMapFullIconTbl[i];
        if (entry->type >= 0) {
            if (entry->process != NULL) {
                EndProcess(entry->process);
            }
            entry->process = NULL;
        }
    }
}

// Flash and pulse the star icon's glow.
static void MBMapFullStarGrow(void) {
    f32 wave;
    f32 scaleAngle;
    f32 flashAngle;
    StarGlowData* work;
    s32 temp;

    work = HuPrcCurrentGet()->user_data;
    scaleAngle = 0.0f;
    flashAngle = 0.0f;
    while (1) {
        wave = sindf(flashAngle);
        wave = ((wave < 0.0f)) ? -wave : wave;

        temp = wave * 255.0f;
        flashAngle += 6.0f;
        
        if (flashAngle > 360.0f) {
            flashAngle -= 360.0f;
        }
        
        HuSprColorAlphaSet(work->sprGrp, work->sprNo, 0xFF, temp, 0, 0xC0);

        wave = sindf(scaleAngle);
        wave = (wave < 0.0f) ? 0.0f : 0.2f;
        
        scaleAngle += 15.0f;
        if (scaleAngle > 360.0f) {
            scaleAngle -= 360.0f;
        }

        SprScaleSet(work->sprGrp, work->sprNo, wave + 1.0f, wave + 1.0f);
        HuPrcVSleep();        
    }
}

// Starts the glow of the star icon.
static Process* MBMapFullStarGlowCreate(s16 sprGrp, s16 sprNo) {
    StarGlowData* starGlowData;
    Process* starGlowProc;

    starGlowProc = omAddPrcObj(MBMapFullStarGrow, 0x1005, 0, 0x40);
    starGlowData = HuMemMemoryAlloc(starGlowProc->heap, sizeof(StarGlowData));
    starGlowProc->user_data = starGlowData;
    starGlowData->sprGrp = sprGrp;
    starGlowData->sprNo = sprNo;
    return starGlowProc;
}

// Stretch and turn a line so it runs from the player's box to their position.
static void MBMapFullLinePosFix(MBSprSet* line, s16 playerNo) {
    Vec diff;
    f32 vecAngle;

    SprPosSet(line->spriteGroup, 0, mbMapFullBoxPosXTbl[playerNo], mbMapFullBoxPosYTbl[playerNo]);
    SprPosSet(line->spriteGroup, 1, mbMapFullBoxPosXTbl[playerNo], mbMapFullBoxPosYTbl[playerNo]);
    diff.x = mbMapFullPlayerPosX[playerNo] - mbMapFullBoxPosXTbl[playerNo];
    diff.y = 0;
    diff.z = mbMapFullPlayerPosY[playerNo] - mbMapFullBoxPosYTbl[playerNo];
    vecAngle = MBVecAngleGet(&diff);
    SprScaleSet(line->spriteGroup, 0, 0.25f, kmc_sqrtf((diff.x * diff.x) + (diff.z * diff.z)) / 32.0f);
    SprRotSet(line->spriteGroup, 0, vecAngle);
}

// Creates the four lines that lead from the players' boxes to their places.
void MBMapFullLineCreate(void) {
    MBSprSet* line;
    s32 i;
    void* data;
    void* data2;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        line = MBSprSetCreate(2, 0);
        data = DataRead(0xA010B);
        line->model[0] = SprAnimRead(data);
        SprAnimSet(line->spriteGroup, 0, line->model[0], 0);
        SprAttrSet(line->spriteGroup, 0, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPrioSet(line->spriteGroup, 0, 2);
        HuSprColorAlphaSet(line->spriteGroup, 0, 0, 0, 0xFF, 0x80);
        DataClose(data);
        data2 = DataRead(0xA0020);
        line->model[1] = SprAnimRead(data2);
        SprAnimSet(line->spriteGroup, 1, line->model[1], 0);
        SprAttrSet(line->spriteGroup, 1, HUSPR_ATTR_BILERP | HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_NOPAUSE);
        SprPrioSet(line->spriteGroup, 1, 2);
        HuSprColorAlphaSet(line->spriteGroup, 1, 0, 0, 0xFF, 0x80);
        DataClose(data2);
        MBMapFullLinePosFix(line, i);
        mbMapFullLineTbl[i] = line;
    }
}

// Removes the four lines.
void MBMapFullLineKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBSprSetKill(mbMapFullLineTbl[i]);
    }
}

// Flash the selected player's line and draw the others behind it.
void MBMapFullLineFlash(void) {
    MBSprSet *entry;
    s16 sel;
    s32 i;
    s16 alpha;
    f32 angle;

    sel = -1;
    angle = 90.0f;

    while (1) {
        // NO-EFFECT-REVIEW: both branches do the same, and entry has no value yet the first time. With one plain call the
        // ROM's registers don't match.
        if (entry->spriteGroup) {
            HuPrcVSleep();
        } else {
            HuPrcVSleep();
        }
        
        if (sel != mbMapFullSelPlayer) {
            sel = mbMapFullSelPlayer;
            for (i = 0; i < 4; i++) {
                entry = mbMapFullLineTbl[i];
                if (i == sel) {
                    SprPrioSet(entry->spriteGroup, 0, 2);
                    SprPrioSet(entry->spriteGroup, 1, 2);
                } else {
                    HuSprColorAlphaSet(entry->spriteGroup, 0, 0, 0, 0xFF, 0xA0);
                    HuSprColorAlphaSet(entry->spriteGroup, 1, 0, 0, 0xFF, 0xFF);
                    SprPrioSet(entry->spriteGroup, 0, 3);
                    SprPrioSet(entry->spriteGroup, 1, 3);
                }
                
                SprAttrReset(entry->spriteGroup, 0, HUSPR_ATTR_DISPOFF);
                SprAttrReset(entry->spriteGroup, 1, HUSPR_ATTR_DISPOFF);
            }
        }

        entry = mbMapFullLineTbl[sel];
        alpha = sindf(angle) * 255.0f;
        alpha = (alpha < 0) ? -alpha : alpha;
        
        angle += 6.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
 
        HuSprColorAlphaSet(entry->spriteGroup, 0, 0xFF, alpha, 0, 0xA0);
        HuSprColorAlphaSet(entry->spriteGroup, 1, 0xFF, alpha, 0, 0xFF);
    }
}

void MBDiceBlockDispOn(s32 playerNo);

// Show the map until a button is pressed, letting the stick pick a player, then restore the board view.
void MBMapFullMain(void) {
    Vec2f camPos;
    Vec2f pos;
    s32 padNo;
    s32 savedBack;
    s16 sel;
    Process *lineFlash;
    GW_PLAYER *player;
    MapIcon *entry;
    MBSprSet *iconGrp;
    MBSprSet *charGrp;
    s32 help0;
    s32 help1;
    s16 x;
    s16 y;
    s16 dir;
    s32 i;
    s32 j;
    void *data;

    padNo = (s32)HuPrcCurrentGet()->user_data;
    savedBack = mbBackNo;
    // Start with the player who opened the map.
    sel = 0;
    for (i = 0; i < 4; i++) {
        if (PlayerIsCPU(i) != 0) {
            continue;
        }
        if (GwPlayer[i].port == padNo) {
            sel = i;
            break;
        }
    }

    mbMapFullSelPlayer = sel;
    MBCameraPos2DGet(&camPos);
    InitFadeOut(6, 8);
    HuPrcSleep(8);
    MBStatusHideAll();
    MBDiceBlockDispOff(padNo);
    HuPrcVSleep();
    HmfPauseF = 1;
    mbMapFullStat &= ~1;
    MBDiceNumberKill(GwSystem.curPlayerIndex);
    MBDiceBlockDispOff(GwSystem.curPlayerIndex);
    ChangeSpaceTextures(1);
    MBBackKill();
    LoadBackgroundIndex(mbMapFullBackNo);
    MBBackTPLvlSet(0x96);
    iconGrp = MBSprSetCreate(0x14, 0);

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        MBCamera3Dto2D(&BoardSpaceGet(GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space))->coords, &pos);
        mbMapFullPlayerPosX[i] = pos.x;
        mbMapFullPlayerPosY[i] = pos.y;
    }

    for (i = 0, j = 0; j < 20; i++, j++) {
        entry = &mbMapFullIconTbl[j];
        if (entry->type >= 0) {
            data = DataRead(mbMapFullIconFileTbl[entry->type]);
            iconGrp->model[i] = SprAnimRead(data);
            SprAnimSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
            SprAttrSet(iconGrp->spriteGroup, i, 0x1001000);
            MBCamera3Dto2D(&entry->object->coords, &pos);
            x = (s32)pos.x + entry->ofsX;
            y = (s32)pos.y + entry->ofsY;
            SprPosSet(iconGrp->spriteGroup, i, x, y);
            SprPrioSet(iconGrp->spriteGroup, i, ~y);
            DataClose(data);
            // The place of the star gets a glow behind it.
            if (entry->type == 6 || entry->type == 10) {
                i++;
                data = DataRead(0xA0124);
                iconGrp->model[i] = SprAnimRead(data);
                SprAnimSet(iconGrp->spriteGroup, i, iconGrp->model[i], 0);
                SprAttrSet(iconGrp->spriteGroup, i, 0x1001808);
                SprPosSet(iconGrp->spriteGroup, i, x, y - 1);
                SprPrioSet(iconGrp->spriteGroup, i, 0xFFFF);
                DataClose(data);
                entry->process = MBMapFullStarGlowCreate(iconGrp->spriteGroup, i);
            }
        }
    }

    MBMapFullLineCreate();
    lineFlash = omAddPrcObj(MBMapFullLineFlash, 0x1005, 0, 0);
    charGrp = MBSprSetCreate(8, 0);

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        data = DataRead(mbMapFullCharFileTbl[player->character]);
        charGrp->model[i] = SprAnimRead(data);
        SprAnimSet(charGrp->spriteGroup, i, charGrp->model[i], 0);
        SprPrioSet(charGrp->spriteGroup, i, 1);
        SprAttrSet(charGrp->spriteGroup, i, 0x1001000);
        SprPosSet(charGrp->spriteGroup, i, mbMapFullBoxPosXTbl[i] - 30, mbMapFullBoxPosYTbl[i]);
        DataClose(data);

        data = DataRead(mbMapPlayerFileTbl[player->character]);
        charGrp->model[i + 4] = SprAnimRead(data);
        SprAnimSet(charGrp->spriteGroup, i + 4, charGrp->model[i + 4], 0);
        SprPrioSet(charGrp->spriteGroup, i + 4, 1);
        SprAttrSet(charGrp->spriteGroup, i + 4, 0x1001000);
        SprPosSet(charGrp->spriteGroup, i + 4, mbMapFullBoxPosXTbl[i] + 8, mbMapFullBoxPosYTbl[i]);
        DataClose(data);
    }

    HuAudSeqVolSet(0x60);
    SetFadeInTypeAndTime(6, 8);
    HuPrcSleep(7);
    help0 = MBHelpWinCreate(0, 0x14, 0);
    help1 = MBHelpWinCreate(4, 0x22, 0);

    do {
        u16 pad;

        HuPrcVSleep();
        pad = ContDStkTrg[padNo];
        dir = -((pad & U_JPAD) == 0);
        if (pad & D_JPAD) {
            dir = 1;
        }
        if (ContDStkTrg[padNo] & L_JPAD) {
            dir = 2;
        }
        if (ContDStkTrg[padNo] & R_JPAD) {
            dir = 3;
        }
        if (dir != -1) {
            sel += mbMapFullSelMoveTbl[sel][dir];
        }
        mbMapFullSelPlayer = sel;
    } while (!(ContBtnTrg[padNo] & (A_BUTTON | B_BUTTON | Z_TRIG | R_TRIG)));

    InitFadeOut(6, 8);
    HuPrcSleep(8);
    HmfPauseF = 0;
    MBBackKill();
    LoadBackgroundIndex(savedBack);
    MBCameraPos2DSet(&camPos);
    HuPrcVSleep();
    MBBackThreadPriSet();
    mbMapFullStat |= 1;
    MBDiceNumberDisp(GwSystem.curPlayerIndex);
    MBDiceBlockDispOn(GwSystem.curPlayerIndex);
    MBHelpWinKill(help0);
    MBHelpWinKill(help1);
    EndProcess(lineFlash);
    MBSprSetKill(charGrp);
    MBSprSetKill(iconGrp);
    MBMapFullLineKill();
    MBMapFullStarGlowKill();
    MBDiceBlockDispOn(padNo);
    MBStatusShowAll();
    ChangeSpaceTextures(0);
    HuAudSeqVolSet(0x7F);
    SetFadeInTypeAndTime(6, 8);
    HuPrcSleep(8);
    EndProcess(NULL);
}

// Show a player their items, without using any.
void MBItemViewExec(s32 playerNo) {
    Process* parent;
    Process* proc;

    HuWinPauseF = 1;
    omAllPause();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBMapFullMain, 0x1005, 0, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(parent, proc);
    HuPrcChildWatch();
    omAllResume();
    HuWinPauseF = 0;
}
