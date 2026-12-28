// Sprites: groups of 2D pictures, their animation, placing and draw order.
// Mario Party 2: 80230.c. Mario Party 3: sprman.c.

// The prototype in functions.us.h does not fit the definition, but other files only match with it.
#define HuSprColorSet func_800674F4_header
#include "common.h"
#include "game/sprite.h"
#include "65770.h"
#undef HuSprColorSet

#define offsetof(st,m) ((u32) & (((st *)0)->m))

HuSprGrp *SprAlloc(s16 memberNum, u16 type);
extern HuSprGrp *HuSprGrpLast;
extern HuSprGrp *HuSprGrpFirst;
extern u16 HuSprGrpNum;

void SprClose(void);
extern HuSprGrp *HuSprGrpData[HUSPR_GRP_MAX];
extern u16 HuSprDrawNum;

void CalcGroupCenter(f32 a0[][2], f32 a1[][2], f32 a2[][2]);

void HuSprWorkAlloc(void);
extern void *HuSprWorkBuf[3];
extern Vtx *HuSprVtxBufPtr;

HuSprRes *SprAnimGet(s16 resNo);
extern HuSprRes *HuSprResTbl[];

HuSprite *HuSprGet(s16 group, s16 member);

void HuSprResInit(void);
extern u16 HuSprResNum;

void HuMemDelayedFree(void *data);

void SprAnimKillAll(void);

s32 HuSprGrpMemberKill(s16 group, s16 member, u16 count);
void HuMemMemoryReallocPerm(void* ptr, u32 size);

typedef union MtxParts {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} MtxParts;

void SprBegin(void);
HuSprite *GetFirstSprite(void);
void SprDisp(Gfx **gfx, HuSprite *sprite);
void HuSprDrawPrepare(HuSprite *sprite);
void SprExec(Gfx **gfx, s32 mtx, s32 cam);
void SprLayerHook(Gfx **gfx, Mtx *mtx, HuCamera *cam);
extern Mtx HuSprProjMtx;
extern Gfx *HuSprDispListStart;
extern f32 HuSprPos3DDepth;
extern s16 HuSprHookModelId;
extern s16 HuSprReplayHookModelId;
extern s8 HmfPauseF;

void HuSprInit(void);
void guOrtho(Mtx *m, float l, float r, float b, float t, float n, float f, float scale);
s32 Hu3DHookFuncCreate(s32 arg0, void (*arg1)(Gfx **, s32, s32), u8 arg2);

s16 SprCreate(u16 memberNum, u16 type);
void HuSprMemberInit(HuSprGrp *group, u16 count);

s32 HuSprGrpMemberAdd(s16 group, s16 member, u16 count);

void LinkSprite(HuSprite *sprite, HuSprite *next, HuSprite *prev);

typedef struct SprLayer {
    /* 0x00 */ HuSprite *last;
    /* 0x04 */ HuSprite *first;
} SprLayer;

#define SPRITE_LAYER_MAX 256 // the upper byte of the priority

s16 HuSprGrpTreeBuild(HuSprGrp *group);

void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);

u8 HuSprAnmFlagsGet(s16 group, s16 member);

void HuSprColorSet(s16 group, s16 member, u8 r, u8 g, u8 b);

void HuSprColorAlphaSet(s16 group, s16 member, u8 r, u8 g, u8 b, u16 alpha);

void HuSprParentSet(s16 group, s16 member, s16 parent);

void HuSprOffsetSet(s16 group, s16 member, u8 x, u8 y);

void HuSprRectSet(s16 group, s16 member, u16 x0, u16 y0, u16 x1, u16 y1);

void HuSprClose(void);

#define SPRITE_STACK_MAX 256

enum {
    GRP_PLAIN, // nothing: there are no parents
    GRP_ROT, // the angle
    GRP_POS, // the position
    GRP_POS_ROT,
    GRP_TURN, // the position, which goes round with the parent's angle
    GRP_TURN_ROT
};

#define DEG_TO_RAD(deg) ((deg) * (3.141592654 / 180.0))

void SprFinish(HuSprite *sprite);

void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);
void guTranslate(Mtx *m, f32 x, f32 y, f32 z);
void guMtxCatL(Mtx *m, Mtx *n, Mtx *res);

void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z);

typedef struct {
    u8 images[4];
    u8 animations[4];
    u8 pixels[4];
    u8 palette[4];
    u8 imageCount[2];
    u8 animationCount[2];
    u8 width[2];
    u8 height[2];
    u8 pixelBits[2];
    u8 paletteCount;
} HuSprFileHeader;

typedef struct {
    u8 pixels[4];
    u8 width[2];
    u8 height[2];
    u8 centerX[2];
    u8 centerY[2];
} HuSprFileImage;

#define HUSPR_READ32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])

#define HUSPR_READ16(p) (((p)[0] << 8) + (p)[1])

typedef struct {
    u8 image[2];
    u8 duration[2];
    u8 ofsX;
    u8 ofsY;
    u8 flip;
} HuSprFileFrame;

f64 fmod(f64, f64);

Vp HuSprViewport = { { { 640, 480, 511, 0 }, { 640, 480, 511, 0 } } };

// Sets up the sprite system: clears all groups and resource tables, builds the 2D projection and registers the two draw callbacks.
void HuSprInit(void) {
    s16 i;

    HuSprGrpNum = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        HuSprGrpData[i] = NULL;
    }
    HuSprGrpFirst = NULL;
    HuSprGrpLast = NULL;
    HuSprDrawNum = 0;
    HuSprWorkBuf[0] =
        HuSprWorkBuf[1] =
            HuSprWorkBuf[2] =
                HuSprVtxBufPtr = NULL;
    HuSprGfxBufSize = 0;
    guOrtho(&HuSprProjMtx, -160.0f, 160.0f, -120.0f, 120.0f, 0.0f, 2000.0f, 1.0f);
    HuSprHookModelId = Hu3DHookFuncCreate(0, SprExec, 0);
    Hu3DModelCameraSet(HuSprHookModelId, 1);
    HuSprReplayHookModelId = Hu3DHookFuncCreate(0, (void (*)(Gfx **, s32, s32))SprLayerHook, 6);
    HuSprResInit();
}

// Allocates a group with room for memberNum members (type is the hierarchy type, GRP_*) and puts it at the head of the group list.
// Mario Party 3: HuSprGrpAlloc
HuSprGrp *SprAlloc(s16 memberNum, u16 type) {
    HuSprGrp *group;

    // Allocation assumes 'members' is the last member of HuSprGrp.
    group = HuMemAlloc(offsetof(HuSprGrp, members) + memberNum * sizeof(*group->members));
    if (group == NULL) {
        return NULL;
    }
    group->type = type;
    group->memberNum = memberNum;
    if (HuSprGrpLast == NULL) {
        HuSprGrpLast = group;
    }
    group->next = HuSprGrpFirst;
    if (group->next != NULL) {
        group->next->prev = group;
    }
    group->prev = NULL;
    HuSprGrpFirst = group;
    HuSprGrpNum++;
    return group;
}

// Frees a group and all of its members.
// Mario Party 3: HuSprGrpKill
void SprKill(s16 groupNo) {
    HuSprGrp *group = HuSprGrpData[groupNo];
    HuSprGrp *next = group->next;
    HuSprGrp *prev = group->prev;

    if (group->members[0] != NULL) {
        s16 i;
        HuSprite **mp = group->members;

        for (i = 0; i < group->memberNum; i++) {
            HuMemFree(*mp++);
        }
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (prev != NULL) {
        prev->next = next;
    }
    if (HuSprGrpLast == group) {
        HuSprGrpLast = prev;
        if (prev != NULL) {
            prev->next = NULL;
        }
    }
    if (HuSprGrpFirst == group) {
        HuSprGrpFirst = next;
        if (next != NULL) {
            next->prev = NULL;
        }
    }
    HuMemFree(group);
    HuSprGrpData[groupNo] = NULL;
    HuSprGrpNum--;
}

// Frees every sprite group.
// Mario Party 3: HuSprGrpKillAll
void SprClose(void) {
    s16 i;

    HuSprGrpNum = 0;
    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] != NULL) {
            SprKill(i);
        }
    }
    HuSprGrpFirst = NULL;
    HuSprGrpLast = NULL;
    HuSprDrawNum = 0;
}

// Creates a group of memberNum sprites in the first free slot. type is the hierarchy type (GRP_*). Returns the group id, or -1.
// Mario Party 3: HuSprGrpCreate
s16 SprCreate(u16 memberNum, u16 type) {
    HuSprGrp *group;
    HuSprite **memberPtr;
    HuSprite *sprite;
    s16 groupNo;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    groupNo = i;
    group = SprAlloc(memberNum, type);
    if (group == NULL) {
        return -1;
    }
    HuSprGrpData[groupNo] = group;
    group->memberNum = 0;
    memberPtr = group->members;
    for (i = 0; i < memberNum; i++) {
        *(memberPtr++) = sprite = HuMemAlloc(sizeof(HuSprite));
        if (sprite == NULL) {
            SprKill(groupNo);
            return -1;
        }
        group->memberNum++;
    }
    HuSprMemberInit(group, memberNum);
    return groupNo;
}

// Removes `count` members starting at `member` and shrinks the group. An emptied group is killed.
s32 HuSprGrpMemberKill(s16 group, s16 member, u16 count) {
    HuSprGrp *groupPtr = HuSprGrpData[group];
    HuSprite **mp = &groupPtr->members[member];
    HuSprite *sprite;
    s16 i;

    for (i = 0; i < count; i++) {
        HuMemFree(*mp++);
    }
    groupPtr->memberNum -= count;
    if (groupPtr->memberNum == 0) {
        groupPtr->members[0] = NULL;
        SprKill(group);
        return 0;
    }
    HuMemMemoryReallocPerm(groupPtr, offsetof(HuSprGrp, members) + groupPtr->memberNum * sizeof(*groupPtr->members));
    mp = &groupPtr->members[member];
    for (i = 0; i < groupPtr->memberNum - member; i++) {
        *mp = mp[count];
        mp++;
    }
    for (i = 0; i < groupPtr->memberNum; i++) {
        sprite = groupPtr->members[i];
        sprite->memberNo = i;
        sprite->memberNum = groupPtr->memberNum;
    }
    return 0;
}

// Inserts `count` new sprites after `member` (-1 puts them at the front). The group keeps its id. The first new sprite gets member 0 as its parent.
s32 HuSprGrpMemberAdd(s16 group, s16 member, u16 count) {
    HuSprGrp *oldGroup = HuSprGrpData[group];
    HuSprGrp *newGroup;
    HuSprite **mp;
    HuSprite *sprite;
    s16 newSlot;
    s16 i;

    for (i = 0; i < HUSPR_GRP_MAX; i++) {
        if (HuSprGrpData[i] == NULL) {
            break;
        }
    }
    if (i == HUSPR_GRP_MAX) {
        return -1;
    }
    newSlot = i;
    newGroup = SprAlloc(count + oldGroup->memberNum, oldGroup->type);
    if (newGroup == NULL) {
        return -1;
    }
    HuSprGrpData[newSlot] = newGroup;
    newGroup->memberNum = 0;
    mp = newGroup->members;
    for (i = 0; i < count; i++) {
        *(mp++) = sprite = HuMemAlloc(sizeof(HuSprite));
        if (sprite == NULL) {
            SprKill(newSlot);
            return -1;
        }
        newGroup->memberNum++;
    }
    HuSprMemberInit(newGroup, count);
    newGroup->members[0]->parent = 0;
    if (member >= 0) {
        mp = newGroup->members + count - 1;
        for (i = 0; i < count; i++) {
            mp[member + 1] = *mp;
            mp--;
        }
        mp = newGroup->members;
        for (i = 0; i < member + 1; i++) {
            *(mp++) = oldGroup->members[i];
        }
    }
    mp = &newGroup->members[member] + count + 1;
    for (i = 0; i < oldGroup->memberNum - (member + 1); i++) {
        *(mp++) = (oldGroup->members + member)[i + 1];
    }
    newGroup->memberNum = count + oldGroup->memberNum;
    for (i = 0; i < newGroup->memberNum; i++) {
        HuSprite *member_sprite = newGroup->members[i];

        member_sprite->memberNo = i;
        member_sprite->memberNum = newGroup->memberNum;
    }
    oldGroup->members[0] = NULL;
    SprKill(group);
    HuSprGrpData[group] = newGroup;
    HuSprGrpData[newSlot] = NULL;
    return 0;
}

// Gives `count` new members their default values.
void HuSprMemberInit(HuSprGrp *group, u16 count) {
    s16 i;
    HuSprite *sprite;

    for (i = 0; i < count; i++) {
        sprite = group->members[i];
        sprite->x = 0;
        sprite->y = 0;
        sprite->animNo = 0;
        sprite->animMode = 0;
        sprite->animSpeed = 0.0f;
        sprite->scaleX = sprite->scaleY = 1.0f;
        sprite->prio = 0x8000;
        sprite->rot = 0.0f;
        sprite->drawAttr = 0;
        sprite->color[0] = sprite->color[1] = sprite->color[2] = 0;
        sprite->alpha = 0x100;
        if (i != 0) {
            sprite->parent = 0;
        } else {
            sprite->parent = -1;
        }
        sprite->texScaleX.f = sprite->texScaleY.f = 1.0f;
        sprite->maskS = sprite->maskT = 0;
        sprite->rectX0 = sprite->rectY0 = sprite->rectX1 = sprite->rectY1 = 0;
        sprite->firstChild = sprite->nextSibling = -1;
        sprite->posX = 0;
        sprite->posY = 0;
        sprite->baseRot = 0.0f;
        sprite->attr = 0;
        sprite->res = NULL;
        sprite->animTime = 0.0f;
        sprite->animSpeed = 1.0f;
        sprite->imageNo = 0;
        sprite->frameOfsX = sprite->frameOfsY = 0;
        sprite->frameFlip = 0;
        sprite->animFrame = 0;
        sprite->animFlags = fmod(0.0, 0.0);
        sprite->memberNo = i;
        sprite->memberNum = count;
        sprite->drawPrev = NULL;
        sprite->drawNext = NULL;
    }
}

// Puts a sprite between two others in the draw list.
void LinkSprite(HuSprite *sprite, HuSprite *next, HuSprite *prev) {
    if (next != NULL) {
        next->drawPrev = sprite;
    }
    if (prev != NULL) {
        prev->drawNext = sprite;
    }
    sprite->drawNext = next;
    sprite->drawPrev = prev;
}

// Links all visible sprites into one list, highest priority first, so they are drawn back to front. Returns the first one. The highest byte of the priority is used to find the place faster.
HuSprite *GetFirstSprite(void) {
    SprLayer layers[SPRITE_LAYER_MAX];
    HuSprGrp *group;
    HuSprite *sprite;
    HuSprite *other;
    s16 layer;
    s16 min;
    s16 max;
    s16 i;
    s16 j;

    min = -1;
    max = 0;
    other = NULL;
    HuSprDrawNum = 0;
    group = HuSprGrpLast;
    for (layer = 0; layer < SPRITE_LAYER_MAX; layer++) {
        layers[layer].last = layers[layer].first = NULL;
    }
    while (group != NULL) {
        for (i = 0; i < group->memberNum; i++) {
            sprite = group->members[i];
            if (sprite->drawAttr & HUSPR_ATTR_DISPOFF) {
                continue;
            }
            layer = sprite->prio >> 8;
            if (min < 0) {
                min = max = layer;
                layers[(u16)max].last = layers[(u16)max].first = sprite;
            } else {
                if (layer <= max) {
                    for (j = layer; j < max + 1; j++) {
                        other = layers[j].first;
                        if (other != NULL && sprite->prio <= other->prio) {
                            if (layers[j].last != NULL && sprite->prio <= layers[j].last->prio) {
                                other = layers[j].last;
                            }
                            break;
                        }
                    }
                    if (j == max + 1) {
                        other = layers[max].first;
                    }
                } else {
                    other = layers[max].first;
                }
                while (other != NULL && other->prio >= sprite->prio) {
                    other = other->drawNext;
                }
                if (other != NULL) {
                    LinkSprite(sprite, other, other->drawPrev);
                } else {
                    LinkSprite(sprite, NULL, layers[min].last);
                }
                if (layers[layer].last == NULL || sprite->prio <= layers[layer].last->prio) {
                    layers[layer].last = sprite;
                }
                if (layers[layer].first == NULL || sprite->prio > layers[layer].first->prio) {
                    layers[layer].first = sprite;
                }
                if (layer < min) {
                    min = layer;
                }
                if (layer > max) {
                    max = layer;
                }
            }
            HuSprDrawNum++;
        }
        group = group->prev;
    }
    return layers[max].first;
}

// Turns each member's parent index into first-child and next-sibling links. Returns the index of the root.
s16 HuSprGrpTreeBuild(HuSprGrp *group) {
    HuSprite *sprite;
    s16 result = 0;
    s16 i;
    s16 j;

    for (j = 0; j < group->memberNum; j++) {
        sprite = group->members[j];
        sprite->firstChild = -1;
        sprite->nextSibling = -1;
    }
    for (i = 0; i < group->memberNum; i++) {
        sprite = group->members[i];

        if (sprite->parent >= 0) {
            HuSprite *parent = group->members[sprite->parent];

            if (parent->firstChild < 0) {
                parent->firstChild = i;
            } else {
                for (j = 0; j < i; j++) {
                    HuSprite *other = group->members[j];

                    if (j != i && sprite->parent == other->parent && other->nextSibling < 0) {
                        other->nextSibling = i;
                        break;
                    }
                }
            }
        } else {
            result = i;
        }
    }
    return result;
}

// Multiplies two 3x2 2D matrices: out = a * b.
// Mario Party 3: HuSprMtxMul
void CalcGroupCenter(f32 a0[][2], f32 a1[][2], f32 a2[][2]) {
    s16 i;

    for (i = 0; i < 3; i++) {
        a2[i][0] = a0[i][0] * a1[0][0] + a0[i][1] * a1[1][0];
        a2[i][1] = a0[i][0] * a1[0][1] + a0[i][1] * a1[1][1];
    }
    a2[2][0] += a1[2][0];
    a2[2][1] += a1[2][1];
}

// Updates every sprite before drawing. The type of a group (GRP_*) says how its members follow their parent.
void SprBegin(void) {
    f32 mtx[SPRITE_STACK_MAX][3][2];
    f32 a[3][2];
    f32 b[3][2];
    s16 stack[SPRITE_STACK_MAX];
    HuSprGrp *grp;
    HuSprite *sprite;
    HuSprite *parent;
    u16 depth;
    s16 cur;
    s16 i;
    f32 angle;

    depth = 0;
    for (grp = HuSprGrpLast; grp != NULL; grp = grp->prev) {
        switch ((u16)grp->type) {
            case GRP_PLAIN:
                for (cur = 0; cur < grp->memberNum; cur++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    sprite->x = sprite->frameOfsX + sprite->posX;
                    sprite->y = sprite->frameOfsY + sprite->posY;
                    sprite->rot = sprite->baseRot;
                    HuSprDrawPrepare(sprite);
                }
                break;
            case GRP_ROT:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = sprite->baseRot;
                    } else {
                        parent = grp->members[sprite->parent];
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = parent->rot + sprite->baseRot;
                    }
                    HuSprDrawPrepare(sprite);
                    // Next in the tree: the first child, else the next sibling, else back up.
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_POS:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                    } else {
                        parent = grp->members[sprite->parent];
                        sprite->x = parent->x + (sprite->posX + sprite->frameOfsX) * sprite->scaleX;
                        sprite->y = parent->y + (sprite->posY + sprite->frameOfsY) * sprite->scaleY;
                    }
                    sprite->rot = sprite->baseRot;
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_POS_ROT:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        sprite->x = sprite->frameOfsX + sprite->posX;
                        sprite->y = sprite->frameOfsY + sprite->posY;
                        sprite->rot = sprite->baseRot;
                    } else {
                        parent = grp->members[sprite->parent];
                        sprite->x = parent->x + (sprite->posX + sprite->frameOfsX) * sprite->scaleX;
                        sprite->y = parent->y + (sprite->posY + sprite->frameOfsY) * sprite->scaleY;
                        sprite->rot = parent->rot + sprite->baseRot;
                    }
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_TURN:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        a[0][0] = a[1][1] = 1.0f;
                        a[0][1] = a[1][0] = 0.0f;
                        a[2][0] = (f32)sprite->posX + sprite->frameOfsX;
                        a[2][1] = (f32)sprite->posY + sprite->frameOfsY;
                        sprite->x = sprite->posX;
                        sprite->y = sprite->posY;
                    } else {
                        b[0][0] = b[1][1] = 1.0f;
                        b[0][1] = b[1][0] = 0.0f;
                        b[2][0] = (sprite->posX + sprite->frameOfsX) * sprite->scaleX;
                        b[2][1] = (sprite->posY + sprite->frameOfsY) * sprite->scaleY;
                        // The position in the matrix of the parent.
                        CalcGroupCenter(b, mtx[sprite->parent], a);
                        sprite->x = a[2][0];
                        sprite->y = a[2][1];
                    }
                    sprite->rot = sprite->baseRot;
                    // The matrix that the children use.
                    angle = DEG_TO_RAD(-sprite->baseRot);
                    b[0][0] = b[1][1] = cosf(angle);
                    b[0][1] = sinf(angle);
                    b[1][0] = -b[0][1];
                    b[2][0] = b[2][1] = 0.0f;
                    CalcGroupCenter(b, a, mtx[sprite->memberNo]);
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
            case GRP_TURN_ROT:
                cur = HuSprGrpTreeBuild(grp);
                for (i = 0; i < grp->memberNum; i++) {
                    sprite = grp->members[cur];
                    SprFinish(sprite);
                    if (sprite->parent < 0) {
                        a[0][0] = a[1][1] = 1.0f;
                        a[0][1] = a[1][0] = 0.0f;
                        a[2][0] = (f32)sprite->posX + sprite->frameOfsX;
                        a[2][1] = (f32)sprite->posY + sprite->frameOfsY;
                        sprite->x = sprite->posX;
                        sprite->y = sprite->posY;
                        sprite->rot = sprite->baseRot;
                    } else {
                        parent = grp->members[sprite->parent];
                        b[0][0] = b[1][1] = 1.0f;
                        b[0][1] = b[1][0] = 0.0f;
                        b[2][0] = (sprite->posX + sprite->frameOfsX) * sprite->scaleX;
                        b[2][1] = (sprite->posY + sprite->frameOfsY) * sprite->scaleY;
                        CalcGroupCenter(b, mtx[sprite->parent], a);
                        sprite->x = a[2][0];
                        sprite->y = a[2][1];
                        sprite->rot = parent->rot + sprite->baseRot;
                    }
                    angle = DEG_TO_RAD(-sprite->baseRot);
                    b[0][0] = b[1][1] = cosf(angle);
                    b[0][1] = sinf(angle);
                    b[1][0] = -b[0][1];
                    b[2][0] = b[2][1] = 0.0f;
                    CalcGroupCenter(b, a, mtx[sprite->memberNo]);
                    HuSprDrawPrepare(sprite);
                    if (sprite->firstChild >= 0) {
                        stack[depth++] = cur;
                        cur = sprite->firstChild;
                        depth %= SPRITE_STACK_MAX;
                    } else {
                        while (sprite->nextSibling < 0 && depth != 0) {
                            cur = stack[--depth];
                            depth %= SPRITE_STACK_MAX;
                            sprite = grp->members[cur];
                        }
                        cur = sprite->nextSibling;
                    }
                }
                break;
        }
    }
}

// Replaces this frame buffer's sprite work memory with a block of the size counted during the update.
void HuSprWorkAlloc(void) {
    if (HuSprWorkBuf[Hu3DBufNo] != NULL) {
        HuMemFree(HuSprWorkBuf[Hu3DBufNo]);
    }
    if (HuSprGfxBufSize != 0) {
        HuSprWorkBuf[Hu3DBufNo] = HuMemAlloc(HuSprGfxBufSize);
    } else {
        HuSprWorkBuf[Hu3DBufNo] = NULL;
    }
    HuSprVtxBufPtr = HuSprWorkBuf[Hu3DBufNo];
}

// Draw callback for all sprites. Sprites without HUSPR_ATTR_BACK are also chained into a display list that SprLayerHook draws again in a later pass.
// Mario Party 3: HuSprDraw
void SprExec(Gfx **gfx, s32 mtx, s32 cam) {
    HuSprite *sprite;
    HuSprite *next;
    s8 flag;
    Gfx *dlA;
    Gfx *dlB;

    flag = 0;
    dlA = NULL;
    dlB = NULL;
    HuSprGfxBufSize = 0;
    SprBegin();
    sprite = GetFirstSprite();
    HuSprWorkAlloc();
    gSPViewport((*gfx)++, &HuSprViewport);
    gSPPerspNormalize((*gfx)++, 65);
    gSPMatrix((*gfx)++, osVirtualToPhysical(&HuSprProjMtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPPipeSync((*gfx)++);
    gDPSetTexturePersp((*gfx)++, G_TP_NONE);
    gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
    gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
    gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
    HuSprDispListStart = NULL;
    while (sprite != NULL) {
        if (sprite->drawAttr & HUSPR_ATTR_BACK) {
            if (flag) {
                if (dlA != NULL) {
                    gSPBranchList(dlA, *gfx + 1);
                }
                dlB = (*gfx)++;
            }
            flag = 0;
        } else {
            if (!flag) {
                if (dlB != NULL) {
                    gSPBranchList(dlB, *gfx + 1);
                }
                dlA = (*gfx)++;
                if (HuSprDispListStart == NULL) {
                    HuSprDispListStart = *gfx;
                }
            }
            flag = 1;
        }
        SprDisp(gfx, sprite);
        next = sprite->drawNext;
        sprite->drawPrev = NULL;
        sprite->drawNext = NULL;
        sprite = next;
    }
    if (flag) {
        gSPEndDisplayList((*gfx)++);
        if (dlA != NULL) {
            gSPBranchList(dlA, *gfx);
        }
    } else if (HuSprDispListStart != NULL) {
        gSPEndDisplayList(dlB);
    }
    gDPSetTextureLUT((*gfx)++, G_TT_NONE);
    gSPMatrix((*gfx)++, (Mtx *)mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix((*gfx)++, (Mtx *)mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, ((HuCamera *)cam)->scissor.x, ((HuCamera *)cam)->scissor.y,
                  ((HuCamera *)cam)->scissor.z, ((HuCamera *)cam)->scissor.w);
}

// Second draw callback: replays the display list saved by SprExec.
// Mario Party 3: HuSprDrawReplay
void SprLayerHook(Gfx **gfx, Mtx *mtx, HuCamera *cam) {
    if (HuSprDispListStart != NULL) {
        gSPViewport((*gfx)++, &HuSprViewport);
        gSPPerspNormalize((*gfx)++, 65);
        gSPMatrix((*gfx)++, osVirtualToPhysical(&HuSprProjMtx), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPPipeSync((*gfx)++);
        gDPSetTexturePersp((*gfx)++, G_TP_NONE);
        gSPTexture((*gfx)++, 0xFFFF, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
        gDPSetBlendColor((*gfx)++, 0, 0, 0, 1);
        gDPSetAlphaCompare((*gfx)++, G_AC_THRESHOLD);
        gSPDisplayList((*gfx)++, HuSprDispListStart);
        gDPSetTextureLUT((*gfx)++, G_TT_NONE);
        gSPMatrix((*gfx)++, mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix((*gfx)++, mtx + 1, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetScissor((*gfx)++, G_SC_NON_INTERLACE, cam->scissor.x, cam->scissor.y, cam->scissor.z, cam->scissor.w);
    }
}

// Sets a sprite's position.
// Mario Party 3: HuSprPosSet
void SprPosSet(s16 group, s16 member, s16 x, s16 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->posX = x;
    sprite->posY = y;
}

// Places a sprite on the screen over a 3D point that camera cam sees.
void SprPos3DSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprGrp *grp = HuSprGrpData[group];
    HuSprite *sprite = grp->members[member];
    HuCamera *camera = &gCameraList[cam];
    Mtx *lookAt = &camera->mtxs[Hu3DCamBufNo].lookAtMtx;
    MtxParts mtx;
    Mtx *m = &mtx.m;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 s;

    guTranslate(m, x, y, z);
    guMtxCatL(m, lookAt, m);
    x1 = ((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    y1 = ((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    z1 = ((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    s = z1 * sinf(gCameraList[cam].fov * 0.017444444444444446 / 2.0) / cosf(gCameraList[cam].fov * 0.017444444444444446 / 2.0);
    HuSprPos3DDepth = __builtin_fabsf(s);
    if (HuSprPos3DDepth != 0.0) {
        sprite->posX = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * x1 / HuSprPos3DDepth / 1.33333337306976318) + camera->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        sprite->posY = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -y1 / HuSprPos3DDepth) + camera->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
    }
}

// Same as SprPos3DSet, and also scales the sprite with distance.
// Mario Party 3: HuSprPosScale3DSet
void SprPosPerspectiveSet(s16 group, s16 member, s16 cam, f32 x, f32 y, f32 z) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];
    HuCamera *camera = &gCameraList[cam];

    SprPos3DSet(group, member, cam, x, y, z);
    if (HuSprPos3DDepth != 0.0) {
        sprite->scaleX = camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 / HuSprPos3DDepth / 1.33333337306976318;
        sprite->scaleY = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 / HuSprPos3DDepth;
    }
}

// Sets which image of the resource the sprite shows.
// Mario Party 3: HuSprImageSet
void SprBankSet(s16 group, s16 member, s16 imageNo) {
    HuSprGrpData[group]->members[member]->imageNo = imageNo;
}

// Gives a sprite a loaded resource (slot resNo) and restarts it on animation animNo.
// Mario Party 3: HuSprResSet
void SprAnimSet(s16 group, s16 member, s16 resNo, u16 animNo) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->res = HuSprResTbl[resNo];
    if (HuSprResTbl[resNo]->anims != NULL) {
        sprite->animMode = HUSPR_ANM_FRAMES;
    }
    sprite->animNo = animNo;
    sprite->animTime = 0;
    sprite->animSpeed = 1.0f;
    sprite->animFrame = 0;
    sprite->animFlags = 0;
    sprite->imageNo = 0;
}

// Sets the animation speed (time added per update).
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed) {
    HuSprGrpData[group]->members[member]->animSpeed = speed;
}

// Sets the playback mode, HUSPR_ANM_*.
void HuSprAnmModeSet(s16 group, s16 member, u16 mode) {
    HuSprGrpData[group]->members[member]->animMode = mode;
}

// Selects animation animNo and starts it at the given frame.
void HuSprAnmSet(s16 group, s16 member, u16 animNo, s32 frame) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->animNo = animNo;
    sprite->animFrame = frame;
    sprite->animTime = 0;
}

// Returns the loaded sprite resource in slot resNo.
HuSprRes *SprAnimGet(s16 resNo) {
    return HuSprResTbl[resNo];
}

// Returns the animation flags, HUSPR_ANMFLAG_*. Ping-pong playback sets LOOP, not FRAME, on every frame change.
u8 HuSprAnmFlagsGet(s16 group, s16 member) {
    return HuSprGrpData[group]->members[member]->animFlags;
}

// Sets a sprite's scale.
// Mario Party 3: HuSprScaleSet
void SprScaleSet(s16 group, s16 member, f32 x, f32 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->scaleX = x;
    sprite->scaleY = y;
}

// Sets the draw priority. Higher values are drawn first, so lower values end up on top.
// Mario Party 3: HuSprPriSet
void SprPrioSet(s16 group, s16 member, u16 prio) {
    HuSprGrpData[group]->members[member]->prio = prio;
}

// Sets the sprite's rotation in degrees.
// Mario Party 3: HuSprZRotSet
void SprRotSet(s16 group, s16 member, f32 angle) {
    HuSprGrpData[group]->members[member]->baseRot = angle;
}

// Unused in the game: sets all placing and animation values of a sprite at once.
void HuSprMemberSet(s16 grpNo, s16 memberNo, HuSprMemberData *data) {
    HuSprite *sprite = HuSprGrpData[grpNo]->members[memberNo];

    sprite->posX = data->posX;
    sprite->posY = data->posY;
    sprite->animNo = data->animNo;
    sprite->animMode = data->animMode;
    sprite->animSpeed = data->animSpeed;
    sprite->prio = data->prio;
    sprite->scaleX = data->scaleX;
    sprite->scaleY = data->scaleY;
    sprite->baseRot = data->baseRot;
    sprite->attr = sprite->drawAttr = data->attr;
    sprite->color[0] = data->color[0];
    sprite->color[1] = data->color[1];
    sprite->color[2] = data->color[2];
    sprite->alpha = data->alpha;
    sprite->parent = data->parent;
}

// Clears attribute bits. HUSPR_ATTR_DISPOFF hides the sprite.
// Mario Party 3: HuSprAttrReset
void SprAttrReset(s16 group, s16 member, s32 attr) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->attr &= ~attr;
    sprite->drawAttr = sprite->attr;
}

// Sets attribute bits. HUSPR_ATTR_DISPOFF hides the sprite.
// Mario Party 3: HuSprAttrSet
void SprAttrSet(s16 group, s16 member, s32 attr) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->attr |= attr;
    sprite->drawAttr = sprite->attr;
}

// Sets the sprite's primitive color.
void HuSprColorSet(s16 group, s16 member, u8 r, u8 g, u8 b) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->color[0] = r;
    sprite_ptr->color[1] = g;
    sprite_ptr->color[2] = b;
}

// Sets the sprite's opacity. 0x100, the default, selects the opaque drawing path.
void HuSprAlphaSet(s16 group, s16 member, u16 alpha) {
    HuSprGrpData[group]->members[member]->alpha = alpha;
}

// Sets color and transparency together.
void HuSprColorAlphaSet(s16 group, s16 member, u8 r, u8 g, u8 b, u16 alpha) {
    HuSprite *sprite_ptr = HuSprGrpData[group]->members[member];

    sprite_ptr->color[0] = r;
    sprite_ptr->color[1] = g;
    sprite_ptr->color[2] = b;
    sprite_ptr->alpha = alpha;
}

// Sets the parent member used by grouped transforms (-1 for none).
void HuSprParentSet(s16 group, s16 member, s16 parent) {
    HuSprGrpData[group]->members[member]->parent = parent;
}

// Sets the sprite's frame offset. The next animation update overwrites it.
void HuSprOffsetSet(s16 group, s16 member, u8 x, u8 y) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->frameOfsX = x;
    sprite->frameOfsY = y;
}

// Returns the sprite for a group member.
HuSprite *HuSprGet(s16 group, s16 member) {
    return HuSprGrpData[group]->members[member];
}

// Sets the rectangle (x0, y0, x1, y1) the image is stretched or tiled over.
void HuSprRectSet(s16 group, s16 member, u16 x0, u16 y0, u16 x1, u16 y1) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->rectX0 = x0;
    sprite->rectY0 = y0;
    sprite->rectX1 = x1;
    sprite->rectY1 = y1;
}

// Sets the texture scale. Callers pass floats through these integer arguments.
void HuSprTexScaleSet(s16 group, s16 member, s32 scaleX, s32 scaleY) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->texScaleX.i = scaleX;
    sprite->texScaleY.i = scaleY;
}

// Sets the texture wrap masks (power of two of the repeat size).
void HuSprTexMaskSet(s16 group, s16 member, u16 maskS, u16 maskT) {
    HuSprite *sprite = HuSprGrpData[group]->members[member];

    sprite->maskS = maskS;
    sprite->maskT = maskT;
}

// Empties the sprite resource table.
void HuSprResInit(void) {
    s16 i;

    HuSprResNum = 0;
    for (i = 0; i < HUSPR_PALANM_MAX; i++) {
        HuSprResTbl[i] = NULL;
    }
}

// Frees a loaded sprite resource (not a sprite in a group).
// Mario Party 3: HuSprKill
void SprAnimKill(s16 resNo) {
    HuSprRes *desc = HuSprResTbl[resNo];
    s16 i;

    if (desc->anims != NULL) {
        HuSprCelAnm *cel = *desc->anims;
        if (cel != NULL) {
            for (i = 0; i < desc->animNum; i++) {
                HuMemFree(cel->frames);
                cel++;
            }
        }
        HuMemFree(*desc->anims);
        HuMemFree(desc->anims);
    }
    HuMemDelayedFree(desc->palette);
    {
        HuSprBitmap *cel = desc->images;
        for (i = 0; i < desc->imageNum; i++) {
            HuMemDelayedFree(cel->pixels);
            cel++;
        }
    }
    HuMemFree(desc->images);
    HuMemFree(desc);
    HuSprResTbl[resNo] = NULL;
    HuSprResNum--;
}

// Frees every sprite resource.
// Mario Party 3: HuSprResKillAll
void SprAnimKillAll(void) {
    s16 i;

    for (i = 0; i < HUSPR_RES_MAX; i++) {
        if (HuSprResTbl[i] != NULL) {
            SprAnimKill(i);
        }
    }
}

// Loads a sprite resource from file data (images, palette, animations). Returns its slot, or -1.
// Mario Party 3: HuSprResRead
s16 SprAnimRead(void *data) {
    HuSprCelFrame *frames[0x100];
    HuSprRes *desc;
    HuSprBitmap *image;
    HuSprCelAnm **animations;
    HuSprCelAnm *animation;
    HuSprCelFrame *frame;
    HuSprFileHeader *header = data;
    HuSprFileImage *fileImage;
    u8(*animationOffsets)[4];
    u8 *pixels;
    u8 *palette;
    u8 *dest;
    u8 *src;
    s32 size;
    u32 j;
    s16 i;
    s16 slot;
    s16 k;

    for (i = 0; i < HUSPR_RES_MAX && HuSprResTbl[i] != NULL; i++) {
    }
    if (i == HUSPR_RES_MAX) {
        return -1;
    }
    slot = i;
    desc = HuMemAlloc(sizeof(*desc));
    if (desc == NULL) {
        return -1;
    }
    fileImage = (HuSprFileImage *)((u8 *)header + HUSPR_READ32(header->images));
    animationOffsets = (u8(*)[4])((u8 *)header + HUSPR_READ32(header->animations));
    pixels = (u8 *)header + HUSPR_READ32(header->pixels);
    palette = (u8 *)header + HUSPR_READ32(header->palette);
    desc->imageNum = HUSPR_READ16(header->imageCount);
    desc->animNum = HUSPR_READ16(header->animationCount);
    desc->width = HUSPR_READ16(header->width);
    desc->height = HUSPR_READ16(header->height);
    desc->pixelBits = HUSPR_READ16(header->pixelBits);
    desc->palColorNum = header->paletteCount;
    desc->images = NULL;
    desc->anims = NULL;
    desc->firstPixels = NULL;
    desc->palette = NULL;
    HuSprResTbl[slot] = desc;
    HuSprResNum++;
    image = HuMemAlloc(desc->imageNum * sizeof(*image));
    if (image != NULL) {
        desc->images = image;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->imageNum; i++) {
        image->width = HUSPR_READ16(fileImage->width);
        image->height = HUSPR_READ16(fileImage->height);
        image->centerX = HUSPR_READ16(fileImage->centerX);
        image->centerY = HUSPR_READ16(fileImage->centerY);
        size = image->width * image->height * HUSPR_PIX_BITS(desc->pixelBits) / 8;
        image->pixels = HuMemAlloc(size);
        if (image->pixels == NULL) {
            desc->imageNum = i;
            SprAnimKill(slot);
            return -1;
        }
        for (j = 0; j < size; j++) {
            ((u8 *)image->pixels)[j] = *pixels++;
        }
        fileImage++;
        if (i == 0) {
            desc->firstPixels = image->pixels;
        }
        image++;
    }
    if (desc->palColorNum != 0) {
        dest = HuMemAlloc(desc->palColorNum * sizeof(u16));
        if (dest != NULL) {
            desc->palette = dest;
        } else {
            SprAnimKill(slot);
            return -1;
        }
        for (i = 0; i < desc->palColorNum; i++) {
            *dest++ = palette[i * 2];
            *dest++ = palette[i * 2 + 1];
        }
    }
    if (desc->animNum == 0) {
        return slot;
    }
    animations = HuMemAlloc(desc->animNum * sizeof(*animations));
    if (animations != NULL) {
        desc->anims = animations;
    } else {
        SprAnimKill(slot);
        return -1;
    }
    animation = HuMemAlloc(desc->animNum * sizeof(*animation));
    if (animation == NULL) {
        SprAnimKill(slot);
        return -1;
    }
    for (i = 0; i < desc->animNum; i++) {
        // A mistake in the original: the index is scaled by the size of the record twice. Only the first pointer is used.
        animations[i] = &animation[i * sizeof(*animation)];
    }
    for (k = 0; k < desc->animNum; k++) {
        src = (u8 *)header + HUSPR_READ32(animationOffsets[k]);
        animation->frameNum = HUSPR_READ16(src);
        src += 2;
        frames[k] = HuMemAlloc(animation->frameNum * sizeof(*frame));
        if (frames[k] == NULL) {
            desc->animNum = k;
            SprAnimKill(slot);
            return -1;
        }
        animation->frames = frames[k];
        frame = frames[k];
        for (i = 0; i < animation->frameNum; i++) {
            frame->imageNo = HUSPR_READ16(((HuSprFileFrame *)src)->image);
            frame->time = HUSPR_READ16(((HuSprFileFrame *)src)->duration);
            frame->ofsX = ((HuSprFileFrame *)src)->ofsX;
            frame->ofsY = ((HuSprFileFrame *)src)->ofsY;
            frame->flip = ((HuSprFileFrame *)src)->flip;
            src += sizeof(HuSprFileFrame);
            frame++;
        }
        animation++;
    }
    return slot;
}

// Runs a sprite's animation for one update, held while the game is paused unless HUSPR_ATTR_NOPAUSE is set.
// Mario Party 2: AnimateSprite
void SprFinish(HuSprite *sprite) {
    HuSprRes *desc;
    HuSprCelAnm *cel;
    HuSprCelFrame *frame;
    s16 old;
    s8 paused = 0;

    if (HmfPauseF != 0 && !(sprite->drawAttr & HUSPR_ATTR_NOPAUSE)) {
        paused = 1;
    }
    if (!paused) {
        sprite->animFlags = 0;
    }
    desc = sprite->res;
    if (desc != NULL) {
        switch (sprite->animMode) {
            case HUSPR_ANM_STOP:
                break;
            case HUSPR_ANM_FRAMES:
                if (desc->anims != NULL) {
                    cel = &(*desc->anims)[sprite->animNo];
                    frame = &cel->frames[sprite->animFrame];
                    sprite->imageNo = frame->imageNo;
                    sprite->frameOfsX = frame->ofsX;
                    sprite->frameOfsY = frame->ofsY;
                    sprite->frameFlip = frame->flip;
                    if (!paused) {
                        sprite->animTime += sprite->animSpeed;
                        if ((s16)sprite->animTime > (s16)frame->time) {
                            sprite->animTime = 0.0f;
                            sprite->animFrame++;
                            sprite->animFlags |= HUSPR_ANMFLAG_FRAME;
                            if (sprite->animFrame >= cel->frameNum) {
                                sprite->animMode = HUSPR_ANM_STOP;
                                sprite->animFlags |= HUSPR_ANMFLAG_END;
                            } else if ((s16)cel->frames[sprite->animFrame].time < 0) {
                                sprite->animFrame = 0;
                                sprite->animFlags |= HUSPR_ANMFLAG_LOOP;
                            }
                        }
                        sprite->animFlags |= HUSPR_ANMFLAG_UPDATE;
                    }
                }
                break;
            case HUSPR_ANM_LOOP:
                sprite->imageNo = sprite->animFrame;
                if (!paused) {
                    old = sprite->animFrame;
                    sprite->animTime += sprite->animSpeed;
                    sprite->animFrame = (s32)sprite->animTime + sprite->animFrame;
                    if (sprite->animFrame != old) {
                        sprite->animTime -= sprite->animFrame - old;
                        sprite->animFlags |= HUSPR_ANMFLAG_FRAME;
                    }
                    if (sprite->animFrame >= sprite->res->imageNum) {
                        sprite->animFrame = 0;
                        sprite->animTime = 0.0f;
                        sprite->animFlags |= HUSPR_ANMFLAG_LOOP;
                    }
                    sprite->animFlags |= HUSPR_ANMFLAG_UPDATE;
                }
                break;
            case HUSPR_ANM_PINGPONG:
                sprite->imageNo = sprite->animFrame;
                if (!paused) {
                    old = sprite->animFrame;
                    sprite->animTime += sprite->animSpeed;
                    sprite->animFrame = (s32)sprite->animTime + sprite->animFrame;
                    if (sprite->animFrame != old) {
                        sprite->animTime -= sprite->animFrame - old;
                        sprite->animFlags |= HUSPR_ANMFLAG_LOOP;
                    }
                    if (sprite->animFrame < 0 || sprite->animFrame >= sprite->res->imageNum) {
                        sprite->animFrame = (sprite->animSpeed < 0.0f) ? 1 : sprite->res->imageNum - 2;
                        sprite->animTime = 0.0f;
                        sprite->animSpeed = -sprite->animSpeed;
                        sprite->animFlags |= HUSPR_ANMFLAG_LOOP;
                    }
                    sprite->animFlags |= HUSPR_ANMFLAG_UPDATE;
                }
                break;
        }
    }
}

// Works out the draw attributes. A rotated sprite, or one with certain attributes, is drawn in strips that fit in texture memory, and the work memory those need is counted.
void HuSprDrawPrepare(HuSprite *sprite) {
    HuSprBitmap *bitmap;
    s32 format = 0;
    s32 size = 0;
    s32 width;
    s32 blocks;
    u32 lines;
    s32 bytes;

    sprite->drawAttr = sprite->frameFlip ^ sprite->attr;
    if (sprite->res != NULL && !(sprite->drawAttr & 0x8000) &&
        (sprite->rot != 0.0 || (sprite->drawAttr & 0x3C0000) || (sprite->drawAttr & 0x30000) == 0x30000)) {
        bitmap = &sprite->res->images[sprite->imageNo];
        switch (sprite->res->pixelBits & 0x7FFF) {
            case 4:
                format = 2;
                size = 0;
                break;
            case 8:
                format = 2;
                size = 1;
                break;
            case 16:
                format = 0;
                size = 2;
                break;
            case 24:
                format = 0;
                size = 3;
                break;
        }
        width = (((bitmap->width << size) >> 4) << 4) >> size;
        if (width < bitmap->width) {
            width += 16 >> size;
        }
        // How many lines fit into texture memory. A palette takes half of it.
        switch (format) {
            case G_IM_FMT_CI:
                if ((0x1000 >> size) >= bitmap->height * width) {
                    lines = bitmap->height;
                } else {
                    lines = (0x1000 >> size) / width;
                }
                break;
            case G_IM_FMT_I:
                if (bitmap->height * width <= 0x1000) {
                    lines = bitmap->height;
                } else {
                    lines = 0x1000 / width;
                }
                break;
            default:
                if ((0x1000 * 2 >> size) >= bitmap->height * width) {
                    lines = bitmap->height;
                } else {
                    lines = (0x1000 * 2 >> size) / width;
                }
                break;
        }
        blocks = bitmap->height / lines;
        if (!(sprite->drawAttr & 0x2000)) {
            bytes = HuSprGfxBufSize;
            bytes += 0x40;
            bytes += (blocks + 2) * 0x20;
            HuSprGfxBufSize = bytes;
        } else {
            bytes = HuSprGfxBufSize;
            bytes += 0x40;
            bytes += (blocks + 2) * 0x40;
            HuSprGfxBufSize = bytes;
        }
    }
}

// Frees all groups, resources and frame work memory.
void HuSprClose(void) {
    s16 i;

    SprClose();
    SprAnimKillAll();
    for (i = 0; i < 3; i++) {
        if (HuSprWorkBuf[i] != NULL) {
            HuMemFree(HuSprWorkBuf[i]);
        }
    }
}
