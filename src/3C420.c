// The arrows a player picks a direction with at a fork of the path.
// Mario Party 2: the MBArrowSel functions.

#include "common.h"
#include "spaces.h"
#include "game/board.h"

void MBArrowSelRemove(MBArrowSel *sel, MBArrow* arrow);

void MBArrowPlace(MBArrow* arrow, Vec* from, Vec* to, f32 dist);

s32 MBArrowSelMesgSend(MBArrowSel* sel, s32 mesg);

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4 // an event changes the size of the player's model on the board
};

s32 MBArrowSelStart(MBArrowSel* sel, s16 playerNo, s32 flags);
void sMBArrowSelProc(void);
void sMBArrowSelPadProc(void);

s32 DirectionPrompt(MBArrowSel *work);

extern s8 ContStkY[];
s16 MBPadStickTiltCheck(s16 arg0, f32 arg1);

extern s16 mbPlayerBtnF;

// Make one arrow: its model and its memory.
void* sMBArrowCreate() {
    Object* obj;
    MBArrow* arrow;

    arrow = MallocTemp(0x8);
    arrow->flags = 0;
    obj = MBModelCreate(0x24, NULL);
    arrow->obj = obj;
    Hu3DModelAttrChange(*obj->omObj1->model, 0x180, 0);
    Hu3DModelRemakeStatic(*arrow->obj->omObj1->model);
    Hu3DModelTaskModeSet(*arrow->obj->omObj1->model, 0x1400);
    return arrow;
}

// Delete an arrow's model and free its memory.
void sMBArrowKill(MBArrow* arrow) {
    MBModelKill(arrow->obj);
    FreeTemp(arrow);
}

// Make an empty arrow selector.
MBArrowSel* MBArrowSelCreate() {
    MBArrowSel* sel;

    sel = MallocTemp(0x6C);
    sel->flags = 0;
    sel->num = 0;
    sel->arrows = 0;
    sel->proc = 0;
    sel->selected = 0;
    sel->player = 0;
    return sel;
}

// Remove the selector with all of its arrows.
void MBArrowSelKill(MBArrowSel* sel) {
    Process* proc;
    s16 num;
    s32 i;
    MBArrow** arrows;
    MBArrow* arrow;

    num = sel->num;
    if (num != 0) {
        arrows = sel->arrows;
        for (i = 0; i < sel->num; i++) {
            arrow = *arrows;
            arrows++;
            sMBArrowKill(arrow);
        }
        FreeTemp(sel->arrows);
    }
    proc = sel->proc;
    if (proc != NULL) {
        EndProcess(proc);
    }
    FreeTemp(sel);
}

// Add an arrow to the selector. Flag 1 makes it the one selected at the start.
void MBArrowSelAdd(MBArrowSel* sel, s16* arrow, s16 flags) {
    s16** oldBuf;
    s16** newArrows;
    s16** oldArrows;
    s16** dst;
    s16** src;
    s32 i;
    u16 num;

    num = sel->num + 1;
    sel->num = num;
    newArrows = MallocTemp((num << 0x10) >> 0xE);
    oldArrows = sel->arrows;
    dst = newArrows;
    if (oldArrows != NULL) {
        src = oldArrows;
        for (i = 0; i < (sel->num - 1); i++) {
            *dst = *src;
            src++;
            dst++;
        }
    }
    *dst = arrow;
    oldBuf = sel->arrows;
    if (oldBuf != NULL) {
        FreeTemp(oldBuf);
    }
    sel->arrows = newArrows;
    *arrow = flags;
    if (flags & 1) {
        sel->selected = sel->num - 1;
    }
}

// Unused in the game: take one arrow out of the list.
void MBArrowSelRemove(MBArrowSel *sel, MBArrow* arrow) {
    MBArrow **newList;
    MBArrow **dst;
    MBArrow **src;
    s16 count;
    s32 i;

    count = sel->num;
    newList = NULL;
    if (count >= 2) {
        count--;
        sel->num = count;
        newList = MallocTemp(count * sizeof(MBArrow *));
        dst = newList;
        src = sel->arrows;
        for (i = 0; i <= sel->num; i++) {
            if (*src == arrow) {
                src++;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
    } else {
        sel->num = 0;
    }

    if (sel->arrows != NULL) {
        FreeTemp(sel->arrows);
    }
    sel->arrows = newList;
}

// Return the arrow at this index of an arrow selection.
MBArrow* MBArrowSelArrowGet(MBArrowSel* sel, s16 index) {
    return sel->arrows[index];
}

// Apply selector messages and make the selected arrow pulse. After a confirm, the other arrows shrink away over 30 frames and the process ends.
void sMBArrowSelProc(void) {
    s32 mesg;
    s32 ret;
    MBArrowSel *work;
    Vec *scale;
    f32 scaleZ;
    f32 speed;
    f32 angle;
    s16 timer;
    s16 sel;
    s16 delay;
    s32 i;

    timer = -1;
    work = HuPrcCurrentGet()->user_data;
    sel = work->selected;
    angle = 0.0f;
    delay = 0;

    while (timer != 0) {
        HuPrcVSleep();

        if (timer < 0) {
            if (delay == 0) {
                ret = osRecvMesg(&work->mesgQueue, (OSMesg *)&mesg, 0);
                if (ret == -1) {
                    mesg = ret;
                }
                if (work->flags & 1) {
                    delay = 8;
                }
            } else {
                mesg = -1;
                delay--;
            }

            switch (mesg) {
                case -1:
                    break;
                case MB_ARROW_NEXT:
                    work->selected++;
                    if (work->selected >= work->num) {
                        work->selected = 0;
                    }
                    break;
                case MB_ARROW_PREV:
                    work->selected--;
                    if (work->selected < 0) {
                        work->selected = work->num - 1;
                    }
                    break;
                case MB_ARROW_CONFIRM:
                    if (work->selected >= 0) {
                        PlaySound(247);
                        mbPlayerBtnF = 0;
                        mbPlayerBtnF = 0;
                        timer = 30;
                    }
                    break;
                case MB_ARROW_CANCEL:
                    PlaySound(248);
                    work->selected = -1;
                    timer = 0;
                    break;
                case MB_ARROW_NONE:
                    work->selected = -1;
                    break;
                default:
                    if (mesg < work->num) {
                        work->selected = mesg;
                    }
                    break;
            }

            if (sel != work->selected) {
                PlaySound(245);
                if (sel >= 0) {
                    HuVecCopyXYZ(&MBArrowSelArrowGet(work, sel)->obj->xScale, 1.0f, 1.0f, 1.0f);
                    angle = 0.0f;
                }
                sel = work->selected;
            }
        }

        if (sel >= 0) {
            f32 temp;
            if (timer >= 0) {
                speed = 50.0f;
            } else {
                speed = 15.0f;
            }
            angle += speed;
            temp = 360.0f;
            if (angle > temp) {
                angle -= temp;
            }
            scaleZ = (cosdf(angle) * 0.3f) + 1.2f;
            HuVecCopyXYZ(&MBArrowSelArrowGet(work, sel)->obj->xScale, scaleZ, 1.0f, scaleZ);
        }

        if (timer > 0) {
            timer--;
            scaleZ = timer * (1.0f / 30.0f);
            for (i = 0; i < work->num; i++) {
                if (i != sel) {
                    scale = &MBArrowSelArrowGet(work, i)->obj->xScale;
                    HuVecMulScalar(scale, scaleZ, scale);
                }
            }
        }
    }
    EndProcess(NULL);
}

// Send a message to the selector. Returns -1 if it is not running.
s32 MBArrowSelMesgSend(MBArrowSel* sel, s32 mesg) {
    if (sel->proc != NULL) {
        return osSendMesg(&sel->mesgQueue, (void* ) mesg, 0);
    }
    return - 1;
}

// Read the player's stick and pick the arrow within 38 degrees of it. A confirms.
void sMBArrowSelPadProc(void) {
    Vec stick;
    Vec diff;
    MBArrowSel *work;
    GW_PLAYER *player;
    s32 sel;
    s32 i;
    s16 run;

    run = 1;
    work = HuPrcCurrentGet()->user_data;
    player = work->player;
    sel = work->selected;

    while (run) {
        HuPrcVSleep();

        stick.x = ContStkX[work->padNo];
        stick.z = ContStkY[work->padNo];
        stick.z = -stick.z;
        stick.y = 0.0f;

        if (MBPadStickTiltCheck(work->padNo, 40.0f) != 0) {
            for (i = 0; i < work->num; i++) {
                HuVecSubtract(&diff,
                              &MBArrowSelArrowGet(work, i)->obj->coords,
                              &player->player_obj->coords);
                diff.y = 0.0f;
                if (MBVecAngleBetweenGet(&stick, &diff) <= 38.0f) {
                    if (sel != i) {
                        sel = i;
                        MBArrowSelMesgSend(work, sel);
                    }
                    break;
                }
            }
        }

        if ((ContDStkTrg[work->padNo] & A_BUTTON) && (sel >= 0)) {
            sel = MB_ARROW_CONFIRM;
            MBArrowSelMesgSend(work, sel);
            run = 0;
        }
    }
    EndProcess(NULL);
}

// Start the selector for a player. Returns 1 if that player is computer controlled, in which case the caller has to send the choice itself.
s32 MBArrowSelStart(MBArrowSel* sel, s16 playerNo, s32 flags) {
    GW_PLAYER* player;
    Process* proc;

    if (sel->proc == NULL) {
        proc = omAddPrcObj(sMBArrowSelProc, 0xEFFF, 0, 0);
        sel->proc = proc;
        proc->user_data = sel;
        osCreateMesgQueue(&sel->mesgQueue, sel->mesgBuf, 0x10);
        sel->flags = flags | sel->flags;
        player = GetPlayerStruct(playerNo);
        if (player->flags & PLAYER_IS_CPU) {
            sel->flags |= 1;
            MBArrowSelMesgSend(sel, -1);
        } else {
            sel->padNo = player->port;
            omAddPrcObj(sMBArrowSelPadProc, 0xEFFF, 0, 0)->user_data = sel;
        }
        return player->flags & PLAYER_IS_CPU;
    }
    return -1;
}

// Wait until the choice is made and return the arrow's index (-1 if canceled).
// Mario Party 2: MBArrowSelWait
s32 DirectionPrompt(MBArrowSel *work) {
    if (work->proc != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), work->proc);
        HuPrcChildWatch();
    }
    return work->selected;
}

// Put the arrow a set distance from one point toward another, facing that way.
void MBArrowPlace(MBArrow* arrow, Vec* from, Vec* to, f32 dist) {
    Vec dir;

    MBVecDirGet(from, to, &dir);
    HuVecCopy3F(&arrow->obj->rot, &dir);
    HuVecMulScalar(&dir, dist, &dir);
    HuVecAdd(&arrow->obj->coords, &dir, from);
}

// Make a selector with one arrow around the player for each space in the list (a negative entry ends the list).
MBArrowSel* sMBArrowSelSpacesCreate(s16 playerNo, s16* spaces) {
    GW_PLAYER* player;
    MBArrow* arrow;
    MBArrowSel* sel;

    player = GetPlayerStruct(playerNo);
    sel = MBArrowSelCreate();
    sel->player = player;
    for (; *spaces >= 0; spaces++) {
        arrow = sMBArrowCreate();
        MBArrowPlace(arrow, &player->player_obj->coords, &BoardSpaceGet(*spaces)->coords, 200.0f);
        MBArrowSelAdd(sel, (s16*)arrow, 0);
    }
    return sel;
}
