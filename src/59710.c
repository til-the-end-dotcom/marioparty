// The view over the board that a player can scroll with the stick.
// Mario Party 2: the MBMapScroll functions.

#include "common.h"
#include "game/sprite.h"
#include "59710.h"

#define MB_MAX_PLAYERS 4

void sMBMapScrollArrowDispSet(MBSprSet* arrows, u16 hideMask);

void sMBMapScrollEnd(void);
void MBBackTPLvlSet(s32 arg0);
void MBStatusShowAll(void);

extern Object *mbMapScrollPlayerObj[4];

typedef struct SprPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} SprPos;

MBSprSet *sMBMapScrollArrowCreate(void);

// Mario Party 2: sMBMapScrollArrowCreate

void sMBMapScrollPlayerCreate(void);
void MBMasuCornerPosGet(s16, s16, Vec3f *);
f32 MBCameraSpeedGet(void);
f32 MBCameraScrollDivGet(void);
s16 MBOvlReturnCheck(void);

SprPos mbMapScrollArrowPosTbl[] = { { 34, 128 }, { 286, 128 }, { 160, 24 }, { 160, 216 } };
f32 mbMapScrollArrowRotTbl[] = { 90.0f, -90.0f, 0.0f, 180.0f };

// Create the four direction arrows of the map view, hidden, and the object that animates them.
MBSprSet *sMBMapScrollArrowCreate(void) {
    MBSprSet *sprites = MBSprSetCreate(4, 0);
    void *data = DataRead(0xA010A);
    s32 i;

    for (i = 0; i < 4; i++) {
        sprites->model[i] = SprAnimRead(data);
        SprAnimSet(sprites->spriteGroup, i, sprites->model[i], 0);
        SprPrioSet(sprites->spriteGroup, i, 0);
        SprAttrSet(sprites->spriteGroup, i, HUSPR_ATTR_AA | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        SprPosSet(sprites->spriteGroup, i, mbMapScrollArrowPosTbl[i].x, mbMapScrollArrowPosTbl[i].y);
        SprRotSet(sprites->spriteGroup, i, mbMapScrollArrowRotTbl[i]);
    }
    DataClose(data);
    return sprites;
}

// Removes the arrows of the map view.
void sMBMapScrollArrowKill(MBSprSet *arrow) {
    MBSprSetKill(arrow);
}

// Hide the arrows whose bit is set (directions the camera cannot move).
void sMBMapScrollArrowDispSet(MBSprSet* arrows, u16 hideMask) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((hideMask >> i) & 1) {
            SprAttrSet(arrows->spriteGroup, i, HUSPR_ATTR_DISPOFF);
        } else {
            SprAttrReset(arrows->spriteGroup, i, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Hide the players and put simple models in their places.
void sMBMapScrollPlayerCreate(void) {
    s32 i;
    GW_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = GetPlayerStruct(i);
        MBModelDispOff(player->player_obj);
        mbMapScrollPlayerObj[i] = MBModelCreate(MBPlayerModelLowNoGet(i), NULL);
        MBMasuCornerPosGet(i, GetAbsSpaceIndexFromChainSpaceIndex(player->cur_chain, player->cur_space), &mbMapScrollPlayerObj[i]->coords);
        HuVecCopyXYZ(&mbMapScrollPlayerObj[i]->xScale, 1.2f, 1.2f, 1.2f);
    }
}

// Remove the simple models and show the players again.
void sMBMapScrollPlayerKill(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBModelDispOn(GetPlayerStruct(i)->player_obj);
        MBModelKill(mbMapScrollPlayerObj[i]);
    }
}

// Swap in the player models used for viewing the map.
void sMBMapScrollStart(void) {
    sMBMapScrollPlayerCreate();
    MBBackTPLvlSet(0xA0);
}

void MBDiceBlockDispOff(s32 playerNo);

void MBStatusHideAll(void);

void MBBackDecodeStop(void);

void MBBackDecodeStart(void);

void MBDiceBlockDispOn(s32 playerNo);

// Swap the normal player models back and show the status boxes again.
void sMBMapScrollEnd(void) {
    sMBMapScrollPlayerKill();
    MBBackTPLvlSet(0xFF);
    MBStatusShowAll();
}

// Move the view with the D-pad/stick until the player leaves, then restore the camera.
void sMBMapScrollProc(omObjData *obj)
{
  Vec2f start;
  Vec2f cursor;
  MBSprSet *arrows;
  s32 port;
  s32 extraHud = 0;
  s32 hud;
  s16 moveTimer;
  u8 speed;
  f32 oldSpeed;
  f32 zoom;
  port = (s32) HuPrcCurrentGet()->user_data;
  moveTimer = 0;
  oldSpeed = MBCameraSpeedGet();
  if (MBOvlReturnCheck() == 0)
  {
    InitFadeOut(6, 8);
    HuPrcSleep(8);
    MBDiceNumberKill(GwSystem.curPlayerIndex);
    MBDiceBlockDispOff(GwSystem.curPlayerIndex);
    HuAudSeqVolSet(0x60);
  }
  sMBMapScrollStart();
  SetFadeInTypeAndTime(6, 8);
  HuPrcSleep(7);
  arrows = sMBMapScrollArrowCreate();
  hud = MBHelpWinCreate(4, 160, 0);
  if (mbDiceMoveNum != 0)
  {
    extraHud = MBHelpWinCreate(6, 60, 0);
  }
  MBCameraPos2DGet(&start);
  MBCameraSpeedSet(4.0f);
  do   {
    HuPrcVSleep();
    MBCameraPos2DGet(&cursor);
    sMBMapScrollArrowDispSet(arrows, MBCameraPos2DSet(&cursor));
    speed = 16;
    if (ContDStk[port] & 0x200)
    {
      cursor.x -= speed;
      moveTimer = 15;
    }
    if (ContDStk[port] & 0x100)
    {
      cursor.x += speed;
      moveTimer = 15;
    }
    if (ContDStk[port] & 0x800)
    {
      cursor.y -= speed;
      moveTimer = 15;
    }
    if (ContDStk[port] & 0x400)
    {
      cursor.y += speed;
      moveTimer = 15;
    }
    MBCameraPos2DSet(&cursor);
    if (moveTimer != 0)
    {
      moveTimer--;
      MBStatusHideAll();
    }
    else
    {
      MBStatusShowAll();
    }
  }
  while ((mbPlayerBtnF != 0) && (!(ContDStkTrg[port] & 0xE010)));
  MBHelpWinKill(hud);
  if (extraHud != 0)
  {
    MBHelpWinKill(extraHud);
  }
  sMBMapScrollArrowKill(arrows);
  InitFadeOut(6, 8);
  HuPrcSleep(8);
  if (MBOvlReturnCheck() == 0)
  {
    MBBackDecodeStop();
    MBBackDecodeStart();
    MBCameraSpeedSet(-1.0f);
    zoom = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos2DSet(&start);
    HuPrcVSleep();
    MBBackThreadPriSet();
    MBCameraScrollDivSet(zoom);
    MBDiceNumberDisp(GwSystem.curPlayerIndex);
    MBDiceBlockDispOn(GwSystem.curPlayerIndex);
    sMBMapScrollEnd();
    HuAudSeqVolSet(0x7F);
    SetFadeInTypeAndTime(6, 8);
    HuPrcSleep(7);
  }
  else
  {
    sMBMapScrollEnd();
  }
  MBCameraSpeedSet(oldSpeed);
  EndProcess(0);
}

//TODO: typing of arg is strange
void MBItemSelExec(void* work) { 
    Process* process;
    Process* process_child;

    HuWinPauseF = 1;
    omAllPause();
    process = HuPrcCurrentGet();
    process_child = omAddPrcObj(sMBMapScrollProc, 0x1005U, 0, 0);
    process_child->user_data = work;
    omPrcSetStatBit(process_child, 0x80);
    HuPrcChildLink(process, process_child);
    HuPrcChildWatch();
    omAllResume();
    HuWinPauseF = 0;
}

