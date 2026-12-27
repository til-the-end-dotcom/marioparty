// The boxes with stars, coins and rank of the players, the colors for the minigame, and the status line of Mini-Game Island.
// Mario Party 2: the MBStatus and MBCoinTake functions; the island part became the Mini-Game Coaster.

#include "common.h"
#include "engine/process.h"
#include "game/object.h"
#include "game/mgno.h"
#include "game/sprite.h"
#include "54120.h"

typedef struct MBStatusWork {
    /* 0x00 */ s8 rankOverride; // shown instead of the rank of the player, -1 = off
    /* 0x01 */ u8 popTimer[2];
    /* 0x03 */ u8 spaceType;
    /* 0x04 */ u8 face;
    /* 0x05 */ u8 uiVisible; // bit 0 = hidden
    /* 0x06 */ s16 spriteGroup;
    /* 0x08 */ s16 backAnim;
    /* 0x0A */ s16 moveFrames;
    /* 0x0C */ f32 xPos;
    /* 0x10 */ f32 yPos;
    /* 0x14 */ f32 targetX;
    /* 0x18 */ f32 targetY;
    /* 0x1C */ f32 speedX;
    /* 0x20 */ f32 speedY;
    /* 0x24 */ f32 accelX;
    /* 0x28 */ f32 accelY;
    /* 0x2C */ void* pulseObj;
    /* 0x30 */ s16 faceAnim;
    /* 0x32 */ s16 iconAnim[2];
    /* 0x36 */ s16 numAnim;
    /* 0x38 */ s16 rankAnim;
    /* 0x3A */ s16 comAnim;
    /* 0x3C */ s16 counts[2];
} MBStatusWork; // sizeof 0x40

// islandStatusWorldStr from strGId on, and islandStatusWorldDashStr behind it. The code only matches when both come from one symbol.
typedef struct IslandWorldStrAlias {
    /* 0x00 */ s16 strGId;
    /* 0x02 */ char pad_02[0x52];
    /* 0x54 */ GAMEMES dashStr;
} IslandWorldStrAlias; //sizeof 0xBC

extern MBStatusWork mbStatusData[4];
extern omObjData* mbCoinTakeObj[];
extern Process* mbStatusProc;
extern s16 mbVsSprGrp;
extern s16 mbVsSprResNo;
extern s16 islandMgLevel;
extern s16 islandMgIndex;
extern s16 islandStatusWorldSprGrp;
extern s16 D_800D8654; // islandStatusWorldDashStr[0].strGId[0]
extern s16 islandStatusLifeNumSprGrp;
extern s16 islandStatusCoinNumSprGrp;
extern IslandWorldStrAlias D_800D85EC; // islandStatusWorldStr[0].strGId[0] and what follows
extern GAMEMES islandStatusWorldStr[];
extern GAMEMES islandStatusWorldDashStr[];
extern s16 islandStatusWorldSprRes;
extern Process* islandStatusWorldProc;
extern s16 islandStatusFaceSprGrp;
extern s16 islandStatusFaceSprRes;
extern s16 islandStatusLifeNumSprRes;
extern s16 islandStatusLifeMarkSprGrp;
extern s16 islandStatusLifeMarkSprRes;
extern GAMEMES islandStatusLifeStr[];
extern Process* islandStatusLifeProc;
extern s16 D_800D8504; // islandStatusLifeStr[0].strGId[0]
extern s16 islandStatusCoinNumSprRes;
extern s16 islandStatusCoinSprGrp;
extern s16 islandStatusCoinSprRes;
extern GAMEMES islandStatusCoinStr[];
extern s16 D_800D857C; // islandStatusCoinStr[0].strGId[0]
extern Process* islandStatusCoinProc;
void sMBStatusCreate(s32);
void sMBStatusKill(s32 playerNo);
extern void AdjustPlayerCoins(s32, s32);
void sMBStatusPulseMain(omObjData *obj);
void MBStatusMain(void);
void MBStatusPosSet(s32 arg0, s32 arg1, s16 arg2);
void MBCoinTakeCreateSound(s32 arg0, s32 arg1, s32);
void MBVsSprKill(void);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);

void HidePlayerHUDVisibility(s32 playerNo, s32 layout);

extern f32 mbStatusSprScale;
extern Vec2f mbVsSprPos;
extern Vec2f mbVsSprVel;
extern Vec2f mbVsSprAccel;
extern s16 mbStatusMoveTime;

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

extern s8 HmfPauseF;
void MBStatusNumUpdate(s32);

#define MB_MAX_PLAYERS 4

enum SPACE_TYPES {
    SPACE_NONE = 0,
    SPACE_BLUE = 1,
    SPACE_RED = 2,
    SPACE_UNK = 3,
    SPACE_HAPPENING = 4,
    SPACE_GREEN = SPACE_HAPPENING, //includes HAPPENING, CHANCE_TIME, ITEM, BANK, BATTLE, GAME_GUY
    SPACE_CHANCE_TIME = 5,
    SPACE_ITEM = 6,
    SPACE_BANK = 7,
    SPACE_START = 8,
    SPACE_BATTLE = 9,
    SPACE_UNK2 = 10,
    SPACE_UNK3 = 11,
    SPACE_BOWSER = 12,
    SPACE_ARROW = 13,
    SPACE_STAR = 14,
    SPACE_GAME_GUY = 15,
    SPACE_TYPES_TOTAL
};

extern s32 mbMg1vs3Player;

void MBVsSprCreate(void);

typedef struct MBStatusNums {
    u8 digits[3];
    char unk03[5];
    s16 counts[2];
} MBStatusNums;

enum {
    STATUS_SPR_BACK,
    STATUS_SPR_CHAR,
    STATUS_SPR_COIN,
    STATUS_SPR_ITEM = STATUS_SPR_COIN, // large picture of the item, while the box shows it
    STATUS_SPR_STAR,
    STATUS_SPR_COIN_NUM, // three digits
    STATUS_SPR_STAR_NUM = 7, // two digits
    STATUS_SPR_COM = 9,
    STATUS_SPR_RANK,
    STATUS_SPR_ITEM_ICON,
    STATUS_SPR_MAX
};

extern s16 (*mbStatusDispPosTbl[])[2];

// Mario Party 2: MBStatusNumUpdate

void sMBStatusFaceSprCreate(s32 playerNo);
void sMBStatusIconSprCreate(s32 playerNo);
void sMBStatusNumSprCreate(s32 playerNo);
extern u8 D_800D83AB[]; // The color of mbStatusData[0]
extern s16 D_800D83AE[]; // The sprite group of mbStatusData[0]

s32 mbStatusPairNo1 = -1;
s32 mbStatusPairNo2 = -1;

s16 PlayerBoardStatusRootPosition[][2] = {
    { 24, 16 }, { 200, 16 }, { 24, 192 }, { 200, 192 }, { -192, 16 }, { 416, 16 }, { -192, 192 },
    { 416, 192 }, { 60, 76 }, { 164, 76 }, { 60, 132 }, { 164, 132 }, { 112, 118 }, { 416, 16 },
    { -192, 192 }, { 416, 192 }, { -192, 16 }, { 112, 118 }, { -192, 192 }, { 416, 192 },
    { -192, 16 }, { 416, 16 }, { 112, 118 }, { 416, 192 }, { -192, 16 }, { 416, 16 }, { -192, 192 },
    { 112, 118 }, { 512, 24 }, { 512, 74 }, { 512, 124 }, { 512, 174 }, { 200, 24 }, { 200, 74 },
    { 200, 124 }, { 200, 174 }
};

s16 mbStatusDispPos5[][2] = { { 40, 50 }, { 184, 50 }, { 40, 150 }, { 184, 150 } };
s16 mbStatusDispPos0[][2] = { { 40, 92 }, { 184, 92 }, { 40, 184 }, { 184, 184 } };
s16 mbStatusDispPos3[][2] = { { 184, 92 }, { 184, 138 }, { 184, 184 }, { 40, 138 } };
s16 mbStatusDispPos2[][2] = { { 40, 92 }, { 40, 184 }, { 184, 92 }, { 184, 184 } };
s16 mbStatusDispPos1[][2] = { { 40, 138 }, { 184, 92 }, { 184, 138 }, { 184, 184 } };

u8 mbStatusColorTbl[][3] = {
    { 128, 128, 128 }, { 0, 0, 255 }, { 255, 0, 0 }, { 255, 255, 0 }, { 0, 255, 0 }, { 64, 192, 0 },
    { 128, 128, 0 }, { 192, 64, 0 }, { 255, 0, 0 }, { 255, 0, 0 }, { 255, 0, 0 }, { 192, 64, 0 },
    { 128, 128, 0 }, { 64, 192, 0 }, { 0, 255, 0 }, { 0, 255, 0 }, { 0, 255, 0 }, { 0, 192, 64 },
    { 0, 128, 128 }, { 0, 64, 192 }, { 0, 0, 255 }, { 0, 0, 255 }, { 0, 0, 255 }, { 0, 64, 192 },
    { 0, 128, 128 }, { 0, 192, 64 }, { 0, 255, 0 }, { 0, 255, 0 }, { 0, 255, 0 }
};

Unk_800C5610 mbStatusSprPosTbl[] = {
    { 0, 0 },
    { -26, 0 },
    { -4, -16 },
    { -4, 16 },
    { 11, -8 },
    { 21, -8 },
    { 31, -8 },
    { 11, 9 },
    { 21, 9 },
    { -26, 12 },
    { 36, 8 }
};

u8 mbStatusLayoutPosIdxTbl[] = { 0, 4, 0, 0, 8, 0, 12, 16, 20, 24, 0, 0, 0, 0, 32, 32, 32, 32, 28, 28, 28, 28 };
f32 mbStatusMemberScaleTbl[] = { 1.0f, 1.0f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
s32 mbStatusFaceFileTbl[] = { 0xA0037, 0xA0038, 0xA0039, 0xA003A, 0xA003B, 0xA003C };
s16 (*mbStatusDispPosTbl[])[2] = { mbStatusDispPos0, mbStatusDispPos1, mbStatusDispPos2, mbStatusDispPos3, mbStatusDispPos0, mbStatusDispPos5 };
s32 islandStatusFaceFileTbl[] = { 0xA0183, 0xA0184, 0xA0185, 0xA0186, 0xA0187, 0xA0188 };

// Redraw coin and star digits when they changed.
void MBStatusNumUpdate(s32 playerNo) {
    MBStatusNums coinDigits;
    MBStatusWork* status;
    s32 digitNum;
    s32 i;
    
    status = &mbStatusData[playerNo];
    HuSprAnmSet(status->spriteGroup, STATUS_SPR_CHAR, status->face, 0);
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_CHAR, HUSPR_ANM_FRAMES);
    coinDigits.digits[0] = GwPlayer[playerNo].coins / 100;
    coinDigits.digits[1] = GwPlayer[playerNo].coins / 10 % 10;
    coinDigits.digits[2] = GwPlayer[playerNo].coins % 10;

    if (coinDigits.digits[0] == 0) {
        if (coinDigits.digits[1] == 0) {
            digitNum = 1;
        } else {
            digitNum = (coinDigits.digits[0] == 0) ? 2 : 3;
        }
    } else {
        digitNum = (coinDigits.digits[0] == 0) ? 2 : 3;
    }
    if (digitNum == 1) {
        SprAttrSet(status->spriteGroup, STATUS_SPR_COIN_NUM + 2, HUSPR_ATTR_DISPOFF);
        coinDigits.digits[1] = coinDigits.digits[2];
    } else {
        SprAttrReset(status->spriteGroup, STATUS_SPR_COIN_NUM + 2, HUSPR_ATTR_DISPOFF);
    }

    if (coinDigits.digits[0] == 0) {
        coinDigits.digits[0] = 10;
    }
    for (i = 0; i < 3; i++) {
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_COIN_NUM + i, coinDigits.digits[i], 0);
        HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_COIN_NUM + i, HUSPR_ANM_FRAMES);
    }

    if (GwPlayer[playerNo].stars > 99) {
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM, 9, 0);
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, 9, 0);
    } else {
        if (GwPlayer[playerNo].stars > 9) {
            HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM, (GwPlayer[playerNo].stars / 10), 0);
        } else {
            HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM, 10, 0);
        }
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, GwPlayer[playerNo].stars % 10, 0);
    }
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_STAR_NUM, HUSPR_ANM_FRAMES);
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, HUSPR_ANM_FRAMES);

    coinDigits.counts[0] = GwPlayer[playerNo].coins;
    coinDigits.counts[1] = GwPlayer[playerNo].stars;
    for (i = 0; i < 2; i++) {
        if ((i != 0 && status->counts[i] != coinDigits.counts[i]) || (i == 0 && mbCoinTakeObj[playerNo] != NULL)) {
            if (status->popTimer[i] == 0) {
                HuSprAnmSpeedSet(status->spriteGroup, (STATUS_SPR_COIN + i), 1.0f);
                status->popTimer[i] = 15;
            }
        }

        if (status->popTimer[i] != 0) {
            status->popTimer[i]--;
            if (status->popTimer[i] == 0) {
                if (i != 0 || mbCoinTakeObj[playerNo] == NULL) {
                    HuSprAnmSet(status->spriteGroup, STATUS_SPR_COIN + i, 0U, 0);
                    HuSprAnmSpeedSet(status->spriteGroup, (STATUS_SPR_COIN + i), 0);
                    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_COIN + i, HUSPR_ANM_FRAMES);                       
                }
            }
        }
        status->counts[i] = coinDigits.counts[i];
    }
    if (status->rankOverride != -1) {
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_RANK, status->rankOverride, 0);
    } else {
        s32 temp = MBPlayerRankGet(playerNo);
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_RANK, temp, 0);
    }
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_RANK, HUSPR_ANM_FRAMES);
    if (_CheckFlag(FLAG_STADIUM) != 0) {
        SprAttrSet(status->spriteGroup, STATUS_SPR_STAR_NUM, HUSPR_ATTR_DISPOFF);
        SprAttrSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(status->spriteGroup, STATUS_SPR_STAR, HUSPR_ATTR_DISPOFF);
    }
}

// Per-frame update of the boxes: visibility, numbers and rank.
void MBStatusMain(void) {
    s32 i, j;
    MBStatusWork* status;

    while (1) {
        if (HmfPauseF == 0) {
            for (i = 0; i < 4; i++) {
                if (mbStatusPairNo1 != -1) {
                    if ((mbStatusPairNo2 != -1) && (i != mbStatusPairNo1) && (i != mbStatusPairNo2)) {
                        continue;
                    }
                }
                status = &mbStatusData[i];
                if (status->uiVisible & 1) {
                    for (j = 0; j < 11; j++) {
                        SprAttrSet(status->spriteGroup, j, 0x8000);
                    }
                    continue;
                } else {
                    for (j = 0; j < 11; j++) {
                        SprAttrReset(status->spriteGroup, j, 0x8000);
                    }
                    if ((GwPlayer[i].flags & PLAYER_IS_CPU) && !(status->uiVisible & 1)) {
                        SprAttrReset(status->spriteGroup, 9, 0x8000);
                    } else {
                        SprAttrSet(status->spriteGroup, 9, 0x8000);
                    }
                    MBStatusNumUpdate(i);
                }
                if (status->moveFrames > 0) {
                    status->moveFrames--;
                    status->xPos += status->speedX;
                    status->yPos += status->speedY;
                    status->speedX += status->accelX;
                    status->speedY += status->accelY;
                } else if (status->moveFrames == -1) {
                    status->moveFrames = -2;
                } else if (status->moveFrames != -2) {
                    status->xPos = status->targetX;
                    status->yPos = status->targetY;
                    status->moveFrames = -1;
                }
                SprPosSet(status->spriteGroup, 0, ((s32)(status->xPos + 0.5f) + 48), ((s32)(status->yPos + 0.5f) + 16));
            }
            if (mbVsSprGrp != -1) {
                mbStatusSprScale += 0.1f;
                if (mbStatusSprScale > 1.0f) {
                    mbStatusSprScale = 1.0f;
                }
                SprScaleSet(mbVsSprGrp, 0, mbStatusSprScale, mbStatusSprScale);
                if (mbStatusMoveTime > 0) {
                    mbStatusMoveTime--;
                    mbVsSprPos.x += mbVsSprVel.x;
                    mbVsSprPos.y += mbVsSprVel.y;
                    mbVsSprVel.x += mbVsSprAccel.x;
                    mbVsSprVel.y += mbVsSprAccel.y;
                    SprPosSet(mbVsSprGrp, 0, mbVsSprPos.x, mbVsSprPos.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

// Add the face of the character to a box.
void sMBStatusFaceSprCreate(s32 playerNo) {
    MBStatusWork *status;
    s32 grpHigh;
    s32 sprGrp;
    void *data;

    status = &mbStatusData[playerNo];
    grpHigh = (u16) status->spriteGroup << 0x10;
    data = DataRead(mbStatusFaceFileTbl[GwPlayer[playerNo].character]);
    status->faceAnim = SprAnimRead(data);
    DataClose(data);
    sprGrp = grpHigh >> 0x10;
    SprAnimSet(sprGrp, 1, status->faceAnim, 0);
    HuSprAnmModeSet(sprGrp, 1, 1);
    SprPrioSet(sprGrp, 1, 0x4790);
    SprAttrSet(sprGrp, 1, 0x1000);
    HuSprAnmSet(sprGrp, 1, 0, 0);
    SprPosSet(sprGrp, 1, mbStatusSprPosTbl[1].x, mbStatusSprPosTbl[1].y);
    status->face = 0;
}

// Add the pictures of a star and a coin to a box.
void sMBStatusIconSprCreate(s32 playerNo) {
    s32 files[2] = { 0xA0013, 0xA0014 };
    MBStatusWork *work;
    s16 group;
    s32 member;
    s32 i;
    void *data;

    work = &mbStatusData[playerNo];
    group = work->spriteGroup;
    for (i = 0; i < 2; i++) {
        data = DataRead(files[i]);
        work->iconAnim[i] = SprAnimRead(data);
        DataClose(data);
        member = i + 2;
        SprAnimSet(group, member, work->iconAnim[i], 0);
        SprPrioSet(group, member, 0x4790);
        SprAttrSet(group, member, 0x1000);
        SprPosSet(group, member, mbStatusSprPosTbl[member].x, mbStatusSprPosTbl[member].y);
        SprScaleSet(group, member, 0.5f, 0.5f);
        HuSprAnmSpeedSet(group, member, 0.0f);
    }
}

// Add the digits of the stars and coins to a box.
void sMBStatusNumSprCreate(s32 playerNo) {
    MBStatusWork *status;
    s32 sprNo;
    s32 sprGrp;
    s32 posOfs;
    s32 i;
    void *data;

    status = &mbStatusData[playerNo];
    data = DataRead(0xA0033);
    status->numAnim = SprAnimRead(data);
    sprGrp = status->spriteGroup;
    for (i = 0; i < 5; i++) {
        sprNo = i + 4;
        SprAnimSet(sprGrp, sprNo, status->numAnim, 0);
        HuSprAnmModeSet(sprGrp, sprNo, 1);
        HuSprAnmSet(sprGrp, sprNo, 0xA, 0);
        SprPrioSet(sprGrp, sprNo, 0x4790);
        SprAttrSet(sprGrp, sprNo, 0x1000);
        posOfs = sprNo * 4;
        SprPosSet(sprGrp, sprNo, *(s16 *) ((u8 *) mbStatusSprPosTbl + posOfs), *(s16 *) ((u8 *) &mbStatusSprPosTbl[0].y + posOfs));
        HuSprColorSet(sprGrp, sprNo, 0xFF, 0xFF, 0xFF);
    }
    DataClose(data);
}

// Make the sprites of a box, with its background.
void sMBStatusBackSprCreate(s32 playerNo) {
    MBStatusWork *status;
    s16 sprGrp;
    void *data;

    status = &mbStatusData[playerNo];
    sprGrp = SprCreate(0xB, 5);
    status->spriteGroup = sprGrp;
    data = DataRead(0xA001F);
    status->backAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprGrp, 0, status->backAnim, 0);
    SprPrioSet(sprGrp, 0, 0x4790);
    SprAttrSet(sprGrp, 0, 0x1000);
    SprPosSet(sprGrp, 0, 0, 0);
}

// Add the rank to a box.
void sMBStatusRankSprCreate(s32 playerNo) {
    MBStatusWork *status;
    u16 sprGrp;
    void *data;

    status = &mbStatusData[playerNo];
    sprGrp = status->spriteGroup;
    data = DataRead(0xA0034);
    status->rankAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprGrp, 0xA, status->rankAnim, 0);
    HuSprAnmModeSet(sprGrp, 0xA, 1);
    HuSprAnmSet(sprGrp, 0xA, 0, 0);
    SprPrioSet(sprGrp, 0xA, 0x4790);
    SprAttrSet(sprGrp, 0xA, 0x1000);
    SprPosSet(sprGrp, 0xA, mbStatusSprPosTbl[10].x, mbStatusSprPosTbl[10].y);
}

// Add the mark of a computer player to a box. It is hidden for a person.
void sMBStatusComSprCreate(s32 playerNo) {
    MBStatusWork *status;
    u16 sprGrp;
    void *data;

    status = &mbStatusData[playerNo];
    sprGrp = status->spriteGroup;
    data = DataRead(0xA0032);
    status->comAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprGrp, 9, status->comAnim, 0);
    HuSprAnmModeSet(sprGrp, 9, 1);
    SprPrioSet(sprGrp, 9, 0x4790);
    SprAttrSet(sprGrp, 9, 0x1000);
    SprPosSet(sprGrp, 9, mbStatusSprPosTbl[9].x, mbStatusSprPosTbl[9].y);
    if (!(GwPlayer[playerNo].flags & 1)) {
        SprAttrSet(sprGrp, 9, 0x8000);
    }
}

// Create one player's status box with all its sprites.
void sMBStatusCreate(s32 playerNo) {
    MBStatusWork* status;
    s32 i;

    status = &mbStatusData[playerNo];
    for (i = 0; i < 2; i++) {
        status->popTimer[i] = 0;
    }
    status->counts[0] = GwPlayer[playerNo].coins;
    status->counts[1] = GwPlayer[playerNo].stars;
    status->uiVisible = 0;
    status->rankOverride = -1;
    sMBStatusBackSprCreate(playerNo);
    MBStatusColorSet(playerNo, 0);
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[playerNo][0], PlayerBoardStatusRootPosition[playerNo][1]);
    sMBStatusFaceSprCreate(playerNo);
    sMBStatusIconSprCreate(playerNo);
    sMBStatusNumSprCreate(playerNo);
    sMBStatusRankSprCreate(playerNo);
    sMBStatusComSprCreate(playerNo);
    MBStatusNumUpdate(playerNo);
    mbCoinTakeObj[playerNo] = NULL;
    status->pulseObj = NULL;
}

// Create the boxes for all four players.
void MBStatusInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        sMBStatusCreate(i);
    }
    mbStatusProc = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, OM_STAT_NO_ALL_PAUSE);
    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
}

// Remove the box of a player.
void sMBStatusKill(s32 playerNo) {
    MBStatusWork *work = &mbStatusData[playerNo];
    s32 i;

    SprAnimKill(work->faceAnim);
    for (i = 0; i < 2; i++) {
        SprAnimKill(work->iconAnim[i]);
    }
    SprAnimKill(work->numAnim);
    SprAnimKill(work->rankAnim);
    if (work->comAnim != -1) {
        SprAnimKill(work->comAnim);
    }
    SprKill(work->spriteGroup);
    SprAnimKill(work->backAnim);
    if (work->pulseObj != NULL) {
        omDelObj(work->pulseObj);
        work->pulseObj = NULL;
    }
    if (mbCoinTakeObj[playerNo] != NULL) {
        omDelObj(mbCoinTakeObj[playerNo]);
        mbCoinTakeObj[playerNo] = NULL;
    }
}

// Remove all status boxes and the VS picture. Called by MBExit and before some scenes.
s32 MBStatusClose(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        sMBStatusKill(i);
    }
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
    return -1;
}

// Color the box of a player.
void MBStatusColorSet(s32 playerNo, s32 color) {
    s32 ofs;

    ofs = playerNo << 6;
    HuSprColorSet(*(s16 *) ((u8 *) D_800D83AE + ofs), 0, mbStatusColorTbl[color][0], mbStatusColorTbl[color][1], mbStatusColorTbl[color][2]);
    *(u8 *) ((u8 *) D_800D83AB + ofs) = color;
}

// Return the color last set on a player's status box.
s32 MBStatusColorGet(s32 playerNo) {
    return *(D_800D83AB + (playerNo << 6));
}

// Show this rank in a box instead of the real one.
void MBStatusRankSet(s32 playerNo, s8 rank) {
    mbStatusData[playerNo].rankOverride = rank;
}

// Put a player's status box at a screen position and stop any move.
void MBStatusPosSet(s32 playerIndex, s32 x, s16 y) {
    MBStatusWork *boardStatus;
    f32 posX;
    f32 posY;

    boardStatus = &mbStatusData[playerIndex];
    posX = (s16) x;
    boardStatus->targetX = posX;
    boardStatus->xPos = posX;
    posY = y;
    boardStatus->targetY = posY;
    boardStatus->yPos = posY;
    boardStatus->speedX = boardStatus->speedY = 0.0f;
    boardStatus->moveFrames = -2;
    SprPosSet(boardStatus->spriteGroup, 0, (x + 0x30), (y + 0x10));
}

// Put a player's status box in its place in the given layout. Used to show the turn order.
// Mario Party 2: MBStatusDispSideSet
void HidePlayerHUDVisibility(s32 playerNo, s32 layout) {
    s32 index = (layout * 4) + playerNo;
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[index][0], PlayerBoardStatusRootPosition[index][1]);
}

// Put a player's status box at one of the eight standard positions.
void MBStatusSideSet(s32 playerNo, s32 posNo) {
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[posNo][0], PlayerBoardStatusRootPosition[posNo][1]);
}

// Let the boxes move to the places of the given layout.
s32 MBStatusDispMoveSet(s32 mode) {
    u8 slot[8];
    u8 group1[8];
    u8 group2[8];
    MBStatusWork *status;
    s32 i;
    u8 group1Count;
    u8 group2Count;
    u8 otherCount;

    group1Count = 0;
    group2Count = 0;

    // Mode 2 puts the boxes together by team: blue on one side, red on the other.
    if (mode == 2) {
        otherCount = 0;
        group1Count = 0;
        for (i = 0; i < 4; i++) {
            switch (mbStatusData[i].spaceType) {
            case SPACE_BLUE:
                group1[group1Count++] = i;
                break;
            case SPACE_RED:
                group2[group2Count++] = i;
                break;
            default:
                otherCount++;
                break;
            }
        }

        // Somebody has neither color yet: all in one row.
        if (otherCount != 0) {
            for (i = 0; i < 5; i++) {
                group1[i] = i;
            }
            group1Count = 5;
            group2Count = 0;
        }
        otherCount = 0;
        for (i = 0; i < group1Count; i++) {
            slot[group1[i]] = otherCount++;
        }
        for (i = 0; i < group2Count; i++) {
            slot[group2[i]] = otherCount++;
        }
    }

    for (i = 0; i < 4; i++) {
        status = &mbStatusData[i];

        /* Modes 10-13, 14-17 and 18-21 target one specific player only. */
        if ((mode >= 10) && (mode <= 13)) {
            if (i != mode - 10) {
                continue;
            }
        }
        if ((mode >= 14) && (mode <= 17)) {
            if (i != mode - 14) {
                continue;
            }
        }
        if ((mode >= 18) && (mode <= 21)) {
            if (i != mode - 18) {
                continue;
            }
        }
        // Modes 22 to 24 move the two players of a pair.
        if ((mode == 22) && (i != mbStatusPairNo1)) continue;
        if ((mode == 23) && (i != mbStatusPairNo2)) continue;
        if ((mode == 24) && (i != mbStatusPairNo2)) continue;

        switch (mode) {
        case 0:
        case 10:
        case 11:
        case 12:
        case 13:
            MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0],
                              PlayerBoardStatusRootPosition[i + 4][1]);
            break;
        case 22:
            MBStatusPosSet(mbStatusPairNo1,
                           PlayerBoardStatusRootPosition[4][0],
                           PlayerBoardStatusRootPosition[4][1]);
            break;
        case 23:
            MBStatusPosSet(mbStatusPairNo2,
                           PlayerBoardStatusRootPosition[7][0],
                           PlayerBoardStatusRootPosition[7][1]);
            break;
        case 24:
            MBStatusPosSet(mbStatusPairNo2,
                           PlayerBoardStatusRootPosition[5][0],
                           PlayerBoardStatusRootPosition[5][1]);
            break;
        }

        status->moveFrames = 19;
        switch (mode) {
        case 6:
        case 7:
        case 8:
        case 9:
            status->moveFrames = 15;
            /* fallthrough */
        case 0:
        case 1:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
        case 13:
            status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][0];
            status->targetY = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][1];
            break;
        case 2:
            status->targetX = mbStatusDispPosTbl[group1Count][slot[i]][0];
            status->targetY = mbStatusDispPosTbl[group1Count][slot[i]][1];
            status->moveFrames = 9;
            break;
        case 5:
            status->targetX = status->xPos;
            status->targetY = status->yPos + 480.0f;
            status->moveFrames = 19;
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][0];
            status->targetY = status->yPos;
            break;
        case 22:
            status->targetX = PlayerBoardStatusRootPosition[0][0];
            status->targetY = PlayerBoardStatusRootPosition[0][1];
            break;
        case 23:
            status->targetX = PlayerBoardStatusRootPosition[3][0];
            status->targetY = PlayerBoardStatusRootPosition[3][1];
            break;
        case 24:
            status->targetX = PlayerBoardStatusRootPosition[1][0];
            status->targetY = PlayerBoardStatusRootPosition[1][1];
            break;
        }

        // The speed grows evenly, so that the box is at its target after moveFrames frames.
        status->speedX = status->accelX = (2.0f * (status->targetX - status->xPos)) / ((status->moveFrames + 1) * (status->moveFrames + 1));
        status->speedY = status->accelY = (2.0f * (status->targetY - status->yPos)) / ((status->moveFrames + 1) * (status->moveFrames + 1));

        if (mode == 5) {
            mbVsSprVel.x = mbVsSprAccel.x = status->accelX;
            mbVsSprVel.y = mbVsSprAccel.y = status->accelY;
            mbStatusMoveTime = status->moveFrames;
        }
    }

    // Write down the teams for the minigame. The single player of one against three is always team 0.
    if ((mode == 2) && (group1Count != 5)) {
        if ((group1Count == 4) || (group1Count == 0)) {
            /* Free-for-all: everyone in their own group. */
            for (i = 0; i < 4; i++) {
                GwPlayer[i].group = i;
            }
        } else if (group1Count == 3) {
            for (i = 0; i < group1Count; i++) {
                GwPlayer[group1[i]].group = 1;
            }
            for (i = 0; i < group2Count; i++) {
                GwPlayer[group2[i]].group = 0;
            }
        } else {
            for (i = 0; i < group1Count; i++) {
                GwPlayer[group1[i]].group = 0;
            }
            for (i = 0; i < group2Count; i++) {
                GwPlayer[group2[i]].group = 1;
            }
        }
    }

    if ((mode == 6) || (mode == 7) || (mode == 8) || (mode == 9)) {
        for (i = 0; i < 4; i++) {
            if (i == mode - 6) {
                GwPlayer[i].group = 0;
            } else {
                GwPlayer[i].group = 1;
            }
        }
    }

    return 0;
}

// TRUE while any box is still moving.
s32 MBStatusMoveCheck(void) {
    s32 i;
    s32 ret = 0;

    for (i = 0; i < 4; i++) {
        if (mbStatusData[i].moveFrames != -2) {
            ret = 1;
        }
    }

    return ret;
}

// Work out the minigame type from the box colors, or -1 if a box is neither blue nor red.
s32 MBStatusMgTypeGet(void) {
    u8 bluePlayers[4];
    u8 redPlayers[4];
    u8 otherCount = 0;
    u8 redCount = 0;
    u8 blueCount = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (mbStatusData[i].spaceType) {
            case SPACE_BLUE:
                bluePlayers[blueCount++] = i;
                break;
            case SPACE_RED:
                redPlayers[redCount++] = i;
                break;
            default:
                otherCount++;
        }
    }

    if (otherCount > 0) {
        return -1;
    }

    if (blueCount == 0 || blueCount == 4) {
        return MG_TYPE_4P;
    }

    if (blueCount == 1) {
        mbMg1vs3Player = bluePlayers[0];
        return MG_TYPE_1VS3;
    }

    if (blueCount == 3) {
        mbMg1vs3Player = redPlayers[0];
        return MG_TYPE_1VS3;
    }

    return MG_TYPE_2VS2;
}

// Create the VS picture, at size 0, unless it already exists.
void MBVsSprCreate(void) {
    void *data;

    if (mbVsSprGrp == -1) {
        mbVsSprGrp = SprCreate(1, 5);
        if (MBStatusMgTypeGet() == -1) {
            data = DataRead(0xA0022);
            mbVsSprPos.y = 120.0f;
        } else {
            data = DataRead(0xA0021);
            mbVsSprPos.y = 158.0f;
        }
        mbVsSprResNo = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbVsSprGrp, 0, mbVsSprResNo, 0);
        SprPrioSet(mbVsSprGrp, 0, 0x4780);
        SprAttrSet(mbVsSprGrp, 0, HUSPR_ATTR_XLU);
        SprPosSet(mbVsSprGrp, 0, 0xA0, mbVsSprPos.y);
        SprScaleSet(mbVsSprGrp, 0, 0.0f, 0.0f);
        mbStatusSprScale = 0.0f;
        mbVsSprPos.x = 160.0f;
        mbVsSprVel.x = mbVsSprVel.y = 0.0f;
        mbStatusMoveTime = 0;
    }
}

// Remove the VS picture if it exists.
void MBVsSprKill(void) {
    if (mbVsSprGrp != -1) {
        SprKill(mbVsSprGrp);
        mbVsSprGrp = -1;
    }
    if (mbVsSprResNo != -1) {
        SprAnimKill(mbVsSprResNo);
        mbVsSprResNo = -1;
    }
}

// Lets a box grow and shrink.
void sMBStatusPulseMain(omObjData *obj) {
    MBStatusWork *status = &mbStatusData[obj->work[0]];
    s32 i;

    for (i = 0; i < 11; i++) {
        SprScaleSet(status->spriteGroup, i,
                      ((STATUS_SWING(obj) > 0.0f) ? STATUS_SWING(obj) : 0.0f - STATUS_SWING(obj)) + mbStatusMemberScaleTbl[i],
                      ((STATUS_SWING(obj) > 0.0f) ? STATUS_SWING(obj) : 0.0f - STATUS_SWING(obj)) + mbStatusMemberScaleTbl[i]);
    }
    obj->rot.x += 10.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Start a box pulsing (and reset the size of all boxes).
void MBStatusPulseStart(s32 playerNo) {
    omObjData* obj;
    MBStatusWork* status;
    s32 i;
    s32 j;

    status = &mbStatusData[playerNo];
    if (status->pulseObj == NULL) {
        obj = omAddObj(-0x8000, 0, 0, -1, &sMBStatusPulseMain);
        status->pulseObj = obj;
        obj->rot.x = 0.0f;
        obj->work[0] = playerNo;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 0x0B; j++){
                SprScaleSet(mbStatusData[i].spriteGroup, j, mbStatusMemberScaleTbl[j], mbStatusMemberScaleTbl[j]);
            }
            
        }
    }
}

// Stop a box pulsing.
void MBStatusPulseStop(s32 playerNo) {
    MBStatusWork* status;
    s32 i;

    status = &mbStatusData[playerNo];
    
    if (status->pulseObj != NULL) {
        omDelObj(status->pulseObj);
        status->pulseObj = NULL;
        for (i = 0; i < 0xB; i++) {
            SprScaleSet(status->spriteGroup, i, mbStatusMemberScaleTbl[i], mbStatusMemberScaleTbl[i]);
        }
    }
}

// Move coins to or from the player one at a time, with sounds.
void sMBCoinTakeMain(omObjData* obj) {
    u32 playedF = 0;

    while (obj->scale.y <= 0.0f) {
        if (obj->trans.x > 0.0f) {
            AdjustPlayerCoins(obj->work[0], 1);
            if (((obj->work[3] != 0) & (playedF == 0)) && (obj->scale.z >= 3.0f)) {
                PlaySound(0x43);
                playedF = 1;
                obj->scale.z -= 3.0f;
            }
            
            obj->trans.x -= 1.0f;

        } else {
            AdjustPlayerCoins(obj->work[0], -1);
            obj->trans.x += 1.0f;
            
            if (obj->work[3] != 0) {
                if ((playedF == 0) && (obj->scale.z >= 3.0f)) {
                    PlaySound(0x57);
                    playedF = 1;
                    obj->scale.z -= 3.0f;
                }
                if (obj->trans.x == 0.0f || GwPlayer[obj->work[0]].coins == 0) {
                    PlaySound(0x58);
                }
            }                
        }
        
        if (obj->trans.x == 0.0f || GwPlayer[obj->work[0]].coins == 0) {
            mbCoinTakeObj[obj->work[0]] = 0;
            omDelObj(obj);
            return;
        }
        
        obj->scale.y += obj->scale.x;
    }         
    obj->scale.y = obj->scale.y - 1.0f;
    obj->scale.z = obj->scale.z + 2.0f;
}

// Count a player's coins up or down on the status box; soundF picks whether it makes sound. If a count is already running, the coins are added at once.
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF) {
    if (coinAmount != 0) {
        if (mbCoinTakeObj[playerIndex] != NULL) {
            AdjustPlayerCoins(playerIndex, coinAmount);
            return;
        }

        if ((GwPlayer[playerIndex].coins == 0) && (coinAmount < 0)) {
            return;
        }

        mbCoinTakeObj[playerIndex] = omAddObj(-0x8000, 0, 0, -1, sMBCoinTakeMain);
        mbCoinTakeObj[playerIndex]->work[0] = playerIndex;
        mbCoinTakeObj[playerIndex]->trans.x = coinAmount;

        mbCoinTakeObj[playerIndex]->scale.x = coinAmount > 0.0f ? (30.0f / coinAmount) : (30.0f / (0.0f - coinAmount));

        mbCoinTakeObj[playerIndex]->scale.y = 0.0f;
        mbCoinTakeObj[playerIndex]->scale.z = 3.0f;
        mbCoinTakeObj[playerIndex]->work[3] = soundF;
    }
}

// Give or take coins with the counting effect and sound.
void MBCoinTakeCreate(s32 playerNo, s32 coinAmount) {
    MBCoinTakeCreateSound(playerNo, coinAmount, 1);
}

// Unused in the game: 1 while coins still move to or from the player.
s32 MBCoinTakeCheck(s32 playerNo) {
    if (mbCoinTakeObj[playerNo] != 0) {
        return 1;
    } else {
        return 0;
    }
}

// Clears a field of the box that nothing reads.
void MBStatusFaceReset(s32 playerNo, s32 arg1) {
    mbStatusData[playerNo].face = 0;
}

// Return TRUE unless the status boxes are hidden. The pause menu uses it to restore them.
s32 MBStatusHideCheck(void) {
    if (mbStatusData[0].uiVisible & 1) {
        return 0;
    } else {
        return 1;
    }
}

// toggle hide player UI bit on
void MBStatusHideAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mbStatusData[i].uiVisible |= 1;
    }
}

// toggle hide player UI bit off
void MBStatusShowAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mbStatusData[i].uiVisible &= ~1;
    }
}

// Set the second of the two players with large boxes.
void MBStatusPairNo2Set(s32 playerNo) {
    mbStatusPairNo2 = playerNo;
}

// Create the boxes in the second layout, keeping each player's color.
void MBStatusDuelMapInit(s32 unused) {
    s32 i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        sMBStatusCreate(i);
        MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0], PlayerBoardStatusRootPosition[i + 4][1]);
        MBStatusColorSet(i, GwPlayer[i].turn_status);
    }

    mbStatusProc = omAddPrcObj(MBStatusMain, 0U, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, 0x80);
    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
}

// Remove the two boxes set below.
void MBStatusDuelClose(void) {
    sMBStatusKill(mbStatusPairNo1);
    sMBStatusKill(mbStatusPairNo2);
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
}

// Set the two players of the Chance Time trade, used by moves 22 and 23.
void MBStatusDuelPlayerSet(s32 playerNo1, s32 playerNo2) {
    mbStatusPairNo1 = playerNo1;
    mbStatusPairNo2 = playerNo2;
}

// Start status box move 22, which moves the first player of the Chance Time trade.
void MBStatusTradeFirstMove(void) {
    MBStatusDispMoveSet(0x16);
}

// Start status box move 23, which moves the second player of the Chance Time trade.
void MBStatusTradeSecondMove(void) {
    MBStatusDispMoveSet(0x17);
}

// Shows the world and the minigame at the top of the picture.
void islandStatus_WorldProc(void) {
    s32 i;

    while (1) {
        if ((islandMgIndex == -1) || (islandMgLevel == -1)) {
            SprAttrSet(islandStatusWorldSprGrp, 0, 0x8000);
            SprAttrSet(islandStatusWorldSprGrp, 1, 0x8000);
            
            for (i = 0; i < 5; i++) {
                SprAttrSet(D_800D85EC.strGId, i + 1, 0x8000);
            }
            
            SprAttrSet(D_800D8654, 1, 0x8000);
        } else {
            SprAttrReset(islandStatusWorldSprGrp, 0, 0x8000);
            SprAttrReset(islandStatusWorldSprGrp, 1, 0x8000);
            for (i = 0; i < 5; i++) {
                SprAttrReset(D_800D85EC.strGId, i + 1, 0x8000);
            }
            SprAttrReset(D_800D8654, 1, 0x8000);
            HuSprAnmModeSet(islandStatusWorldSprGrp, 0, 1);
            HuSprAnmSet(islandStatusWorldSprGrp, 0, islandMgIndex, 0);
            HuSprAnmModeSet(islandStatusWorldSprGrp, 1, 1);
            HuSprAnmSet(islandStatusWorldSprGrp, 1, islandMgLevel, 0);
        }
        HuPrcVSleep();        
    }
}

// Shows the number of lives on Mini-Game Island.
void islandStatus_LifeProc(void) {
    s32 lives;

    while (1) {
        lives = GwQuest.lifeNum;
        if (lives < 0) {
            lives = 0;
        }
        
        if (lives >= 100) {
            lives = 99;
        }
        
        HuSprAnmModeSet(islandStatusLifeNumSprGrp, 0, 1);
        HuSprAnmSet(islandStatusLifeNumSprGrp, 0, (lives / 10), 0);
        HuSprAnmModeSet(islandStatusLifeNumSprGrp, 1, 1);
        HuSprAnmSet(islandStatusLifeNumSprGrp, 1, (lives % 10), 0);
        HuPrcVSleep();      
    }
}

// Shows the number of coins on Mini-Game Island.
void islandStatus_CoinProc(void) {
    s32 coins;

    while (1) {
        coins = GwQuest.coinNum;
        if (coins < 0) {
            coins = 0;
        }
        
        if (coins >= 100) {
            coins = 99;
        }
        
        HuSprAnmModeSet(islandStatusCoinNumSprGrp, 0, 1);
        HuSprAnmSet(islandStatusCoinNumSprGrp, 0, (coins / 10), 0);
        HuSprAnmModeSet(islandStatusCoinNumSprGrp, 1, 1);
        HuSprAnmSet(islandStatusCoinNumSprGrp, 1, (coins % 10), 0);
        HuPrcVSleep();      
    }
}

// Makes the text with the world and the minigame.
void islandStatus_WorldCreate(void) {
    void* file;
    s32 i;

    GMesFontMesCreate(islandStatusWorldStr, "WORLD", 0, -1, -1);
    SprPosSet(D_800D85EC.strGId, 0, 0xA0, 0x18);
    GMesFontMesCreate(&D_800D85EC.dashStr, "=", 0, -1, -1);
    SprPosSet(D_800D85EC.dashStr.strGId[0], 0, 0xA0, 0x28);
    file = DataRead(0x7C);
    islandStatusWorldSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusWorldSprGrp = SprCreate(2, 5);
    
    for (i = 0; i < 2; i++) {
        SprAnimSet(islandStatusWorldSprGrp, i, islandStatusWorldSprRes, 0);
        HuSprAnmModeSet(islandStatusWorldSprGrp, i, 1);
        SprPrioSet(islandStatusWorldSprGrp, i, 0xA);
        SprAttrSet(islandStatusWorldSprGrp, i, 0x1000);
        if (i == 0) {
            SprPosSet(islandStatusWorldSprGrp, 0, 0x90, 0x28);
        } else {
            SprPosSet(islandStatusWorldSprGrp, i, 0x20, 0);
        }
    }
    
    islandStatusWorldProc = omAddPrcObj(&islandStatus_WorldProc, 0U, 0, 0);
    omPrcSetStatBit(islandStatusWorldProc, 0x80);
}

// Makes the face of the character and the number of lives.
void islandStatus_LifeCreate(void) {
    void* file;
    s32 i;

    islandStatusFaceSprGrp = SprCreate(1, 5);
    SprPosSet(islandStatusFaceSprGrp, 0, 0x2A, 0x22);
    file = DataRead(islandStatusFaceFileTbl[GwQuest.charNo]);
    islandStatusFaceSprRes = SprAnimRead(file);
    DataClose(file);
    SprAnimSet(islandStatusFaceSprGrp, 0, islandStatusFaceSprRes, 0);
    HuSprAnmModeSet(islandStatusFaceSprGrp, 0, 1);
    SprPrioSet(islandStatusFaceSprGrp, 0, 0x10);
    SprAttrSet(islandStatusFaceSprGrp, 0, 0x1000);
    file = DataRead(0xA0163);
    islandStatusLifeMarkSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusLifeMarkSprGrp = SprCreate(1, 5);
    SprAnimSet(islandStatusLifeMarkSprGrp, 0, islandStatusLifeMarkSprRes, 0);
    HuSprAnmModeSet(islandStatusLifeMarkSprGrp, 0, 1);
    SprPrioSet(islandStatusLifeMarkSprGrp, 0, 0x11);
    SprAttrSet(islandStatusLifeMarkSprGrp, 0, 0x1000);
    SprScaleSet(islandStatusLifeMarkSprGrp, 0, 0.5f, 0.5f);
    SprPosSet(islandStatusLifeMarkSprGrp, 0, 0x2A, 0x22);
    GMesFontMesCreate(islandStatusLifeStr, "X", 0, -1, -1);
    SprPosSet(D_800D8504, 0, 0x44, 0x22);
    file = DataRead(0x7C);
    islandStatusLifeNumSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusLifeNumSprGrp = SprCreate(2, 5);
    
    for (i = 0; i < 2; i++) {
        SprAnimSet(islandStatusLifeNumSprGrp, i, islandStatusLifeNumSprRes, 0);
        HuSprAnmModeSet(islandStatusLifeNumSprGrp, i, 1);
        SprPrioSet(islandStatusLifeNumSprGrp, i, 0xA);
        SprAttrSet(islandStatusLifeNumSprGrp, i, 0x1000);
        if (i == 0) {
            SprPosSet(islandStatusLifeNumSprGrp, 0, 0x54, 0x22);
        } else {
            SprPosSet(islandStatusLifeNumSprGrp, i, i * 16, 0);
        }
    }

    islandStatusLifeProc = omAddPrcObj(&islandStatus_LifeProc, 0, 0, 0);
    omPrcSetStatBit(islandStatusLifeProc, 0x80);
}

// Creates the coin and the number of coins.
// Mario Party 2: coasterStatus_CoinCreate
void islandStatus_CoinCreate(void) {
    void* file;
    s32 i;

    file = DataRead(0xA0013);
    islandStatusCoinSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusCoinSprGrp = SprCreate(1, 5);
    SprAnimSet(islandStatusCoinSprGrp, 0, islandStatusCoinSprRes, 0);
    HuSprAnmModeSet(islandStatusCoinSprGrp, 0, 1);
    SprPrioSet(islandStatusCoinSprGrp, 0, 0x11);
    SprAttrSet(islandStatusCoinSprGrp, 0, 0x1000);
    SprPosSet(islandStatusCoinSprGrp, 0, 0xE2, 0x22);
    HuSprAnmSpeedSet(islandStatusCoinSprGrp, 0, 0.0f);
    GMesFontMesCreate(islandStatusCoinStr, "X", 0, -1, -1);
    SprPosSet(D_800D857C, 0, 0xFC, 0x22);
    file = DataRead(0x7C);
    islandStatusCoinNumSprRes = SprAnimRead(file);
    DataClose(file);
    islandStatusCoinNumSprGrp = SprCreate(2, 5);
    
    for (i = 0; i < 2; i++) {
        SprAnimSet(islandStatusCoinNumSprGrp, i, islandStatusCoinNumSprRes, 0);
        HuSprAnmModeSet(islandStatusCoinNumSprGrp, i, 1);
        SprPrioSet(islandStatusCoinNumSprGrp, i, 0xA);
        SprAttrSet(islandStatusCoinNumSprGrp, i, 0x1000);
        if (i == 0) {
            SprPosSet(islandStatusCoinNumSprGrp, 0, 0x10C, 0x22);
        } else {
            SprPosSet(islandStatusCoinNumSprGrp, i, i * 16, 0);
        }
    }

    islandStatusCoinProc = omAddPrcObj(islandStatus_CoinProc, 0, 0, 0);
    omPrcSetStatBit(islandStatusCoinProc, 0x80);
}

// Makes the whole status line of Mini-Game Island.
void islandStatus_Create(void) {
    islandStatus_LifeCreate();
    islandStatus_CoinCreate();
    islandStatus_WorldCreate();
}

// Removes the text for the world and the minigame.
// Mario Party 2: coasterStatus_WorldKill
void islandStatus_WorldKill(void) {
    GMesKillAllSpr(islandStatusWorldStr);
    GMesKillAllSpr(islandStatusWorldDashStr);
    SprAnimKill(islandStatusWorldSprRes);
    SprKill(islandStatusWorldSprGrp);
    EndProcess(islandStatusWorldProc);
}

// Removes the number of lives.
// Mario Party 2: coasterStatus_LifeKill
void islandStatus_LifeKill(void) {
    SprAnimKill(islandStatusFaceSprRes);
    SprKill(islandStatusFaceSprGrp);
    GMesKillAllSpr(islandStatusLifeStr);
    SprAnimKill(islandStatusLifeNumSprRes);
    SprKill(islandStatusLifeNumSprGrp);
    SprAnimKill(islandStatusLifeMarkSprRes);
    SprKill(islandStatusLifeMarkSprGrp);
    EndProcess(islandStatusLifeProc);
}

// Removes the number of coins.
// Mario Party 2: coasterStatus_CoinKill
void islandStatus_CoinKill(void) {
    GMesKillAllSpr(islandStatusCoinStr);
    SprAnimKill(islandStatusCoinNumSprRes);
    SprKill(islandStatusCoinNumSprGrp);
    SprAnimKill(islandStatusCoinSprRes);
    SprKill(islandStatusCoinSprGrp);
    EndProcess(islandStatusCoinProc);
}

// Removes the status display of the Minigame Island.
// Mario Party 2: coasterStatus_Kill
void islandStatus_Kill(void) {
    islandStatus_LifeKill();
    islandStatus_CoinKill();
    islandStatus_WorldKill();
}

// const char D_800CB2A4[] = "X";
const char pad_54120[] = "\0\0\0\0\0";
