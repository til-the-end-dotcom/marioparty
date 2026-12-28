// A simple layer over the sprites (esp): one sprite with position, size, color and fade for each number.
// Mario Party 2: esprite.c.

// The prototype in functions.us.h does not fit the definition, but other files only match with it.
#define espAttrSet func_80018D44_header
#include "common.h"
#include "engine/esprite.h"
#include "game/sprite.h"
#undef espAttrSet

void espClose(void);
void HuSprClose(void);

void espMain(void);
extern u16 espMax;

void espImageSet(u16 spriteId, s16 image);

u8 espAttrGet(u16 spriteId);
u8 HuSprAnmFlagsGet(s16 group, s16 member);

void espTPLvlFadeSet(u16 spriteId, s16 target, s16 start, s16 step);

void espTPLvlFadeStop(u16 spriteId, s16 alpha);

void espAttrSet(u16 spriteId, u16 attr);

void espPriSet(u16 spriteId, u16 prio);

void espSpeedSet(u16 spriteId, f32 rot);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 speed);

void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b);
extern HuSprRes *HuSprResTbl[];

void espInit(void);
void HuSprInit(void);
extern u16 espNum;
extern s16 espFreeSlot;

void espKill(u16 spriteId);

void espColorSet(u16 spriteId, s32 r, s32 g, s32 b);

// Set up the sprite system and 256 free slots.
void espInit(void) {
    u16 i;

    HuSprInit();
    espData = HuMemAlloc(0x100 * sizeof(EspData));
    espMax = 0x100;
    espNum = 0;
    for (i = 0; i < 0x100; i++) {
        EspData *slot = &espData[i];

        slot->flags = 0;
        slot->next = i + 1;
        slot->targetAlpha = 0xFF;
        slot->alpha = 0xFF;
        slot->alphaSpeed = 0;
    }
    espFreeSlot = 0;
    espFileNum = 0;
}

// Load a sprite file from the data archive and register it. Returns its file id.
// Mario Party 2: espFileLoad
s32 InitSprite(s32 dataId) {
    s16 fileId;
    void* data;

    data = DataRead(dataId);
    fileId = SprAnimRead(data);
    espFileTbl[espFileNum++] = fileId;
    HuMemDirectFree(data);
    return fileId;
}

// Multiply every color in a sprite file's palette by r, g, b.
void espFilePaletteScale(s16 id, f32 r, f32 g, f32 b) {
    HuSprRes *spr = HuSprResTbl[id];
    u16 *pal = spr->palette;
    s32 i;
    u16 cr;
    u16 cg;
    u16 cb;
    u16 ca;

    for (i = 0; i < spr->palColorNum; i++, pal++) {
        cr = *pal >> 11;
        cg = (*pal >> 6) & 0x1F;
        cb = (*pal >> 1) & 0x1F;
        ca = *pal & 1;
        cr = cr * r;
        cg = cg * g;
        cb = cb * b;
        ca |= (cr << 11) | (cg << 6) | (cb << 1);
        *pal = ca;
    }
}

// Shut down the sprite system and free the slots.
void espClose(void) {
    HuSprClose();
    HuMemFree(espData);
    espData = NULL;
}

// Send each used slot's position to its sprite and advance any fade.
// Mario Party 3: espUpdate
void espMain(void) {
    EspData *sprite;
    s16 gid;
    s32 i;

    if (espData == NULL) {
        return;
    }
    for (i = 0; i < espMax; i++) {
        if (espData[i].flags & 1) {
            sprite = &espData[i];
            gid = sprite->sprGrp;
            SprPosSet(gid, 0, sprite->x, sprite->y);
            if (sprite->flags & 2) {
                HuSprAlphaSet(gid, 0, sprite->alpha);
                sprite->alpha += sprite->alphaSpeed;
                if (sprite->alphaSpeed > 0) {
                    if (sprite->alpha > sprite->targetAlpha) {
                        sprite->alpha = sprite->targetAlpha;
                    }
                } else {
                    if (sprite->alpha < sprite->targetAlpha) {
                        sprite->alpha = sprite->targetAlpha;
                    }
                }
                if (sprite->alpha == sprite->targetAlpha) {
                    sprite->flags &= ~2;
                }
            }
        }
    }
}

// Show a sprite (clears the hidden attribute).
// Mario Party 2: espDispOn
void ShowBasicSprite(s32 spriteId) {
    SprAttrReset(espData[spriteId & 0xFFFF].sprGrp, 0, 0x8000);
        //[spriteId & 0xFFFF] required to match for other calls to this function
        //perhaps an implicit declaration
}

// Hide a sprite.
void espDispOff(u16 spriteId) {
    SprAttrSet(espData[spriteId].sprGrp, 0, HUSPR_ATTR_DISPOFF);
}

// Set the position of a sprite's center. Takes effect at the next update.
// Mario Party 2: espPosSet
void SetBasicSpritePos(s32 spriteId, s16 x, s16 y) {
    EspData* spriteInstance = &espData[spriteId & 0xFFFF];
        //[spriteId & 0xFFFF] required to match for other calls to this function
        //perhaps an implicit declaration

    spriteInstance->x = x;
    spriteInstance->y = y;
}

// Set opacity at once (0x100 is solid). A running fade ends at the next update.
void espTPLvlSet(u16 spriteId, s16 alpha) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->alpha = alpha;
    sprite->targetAlpha = alpha;
    HuSprAlphaSet(sprite->sprGrp, 0, alpha);
}

// Set flags of a sprite.
void espAttrSet(u16 spriteId, u16 animType) {
    EspData *temp = &espData[spriteId];

    SprAttrSet(temp->sprGrp, 0, animType);
}

// Set the priority of a sprite, which decides the drawing order.
void espPriSet(u16 spriteId, u16 animType) {
    EspData *temp = &espData[spriteId];

    SprPrioSet(temp->sprGrp, 0, animType);
}

// Set animation playback speed (1.0 is normal).
void espSpeedSet(u16 spriteId, f32 rot) {
    EspData *sprite;

    sprite = espData + spriteId;
    HuSprAnmSpeedSet(sprite->sprGrp, 0, rot);
}

// Choose which image of the sprite file to draw.
void espImageSet(u16 spriteId, s16 image) {
    EspData *sprite;

    sprite = espData + spriteId;
    SprBankSet(sprite->sprGrp, 0, image);
}

// Jump to a frame of one of the animations.
void espAnimFrameSet(u16 spriteId, u16 anim, s32 frame) {
    EspData *sprite;

    sprite = espData + spriteId;
    HuSprAnmSet(sprite->sprGrp, 0, anim, (u16)frame);
}

// Set the playback mode of the animation (see HuSprAnmModeSet).
void espAnimTypeSet(u16 spriteId, u16 animType) {
    EspData *esp = &espData[spriteId];

    HuSprAnmModeSet(esp->sprGrp, 0, animType);
}

// Read the sprite's animation state flags.
u8 espAttrGet(u16 spriteId) {
    EspData *sprite;

    sprite = espData + spriteId;
    return HuSprAnmFlagsGet(sprite->sprGrp, 0);
}

// Scale sprite.
// Mario Party 2: espScaleSet
void SetBasicSpriteSize(u16 spriteId, f32 x, f32 y) {
    EspData* spriteInstance = &espData[spriteId];
    
    SprScaleSet(spriteInstance->sprGrp, 0, x, y);
}

// Set the sprite color.
void espColorSet(u16 spriteId, s32 r, s32 g, s32 b) {
    EspData *sprite = espData + spriteId;

    HuSprColorSet(sprite->sprGrp, 0, (u8)r, (u8)g, (u8)b);
}

// Start a fade toward target. A start of 0 or less keeps the current opacity.
void espTPLvlFadeSet(u16 spriteId, s16 target, s16 start, s16 step) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->flags |= 2;
    sprite->targetAlpha = target;
    if (start > 0) {
        sprite->alpha = start;
    }
    sprite->alphaSpeed = step;
}

// Stop a fade. An alpha above 0 is applied at once.
void espTPLvlFadeStop(u16 spriteId, s16 alpha) {
    EspData *sprite;

    sprite = espData + spriteId;
    sprite->flags &= ~2;
    if (alpha > 0) {
        sprite->alpha = alpha;
        sprite->targetAlpha = alpha;
        HuSprAlphaSet(sprite->sprGrp, 0, alpha);
    }
}

// Take a free slot and make its sprite from a loaded file. Returns -1 if full.
s32 InitEspriteSlot(s32 fileId, s16 anim, s16 animType) {
    EspData *sprite;
    s16 slot;
    s16 group;
    u16 type;

    if (espNum == espMax) {
        return -1;
    }
    espNum++;
    slot = espFreeSlot;
    sprite = &espData[slot];
    espFreeSlot = sprite->next;
    sprite->sprGrp = group = SprCreate(1, 0);
    sprite->flags |= 1;
    sprite->fileNo = fileId;
    sprite->scaleX = sprite->scaleY = 1.0f;
    HuSprAlphaSet(group, 0, 0xFF);
    SprAttrReset(group, 0, 0xFFFF);
    SprAttrSet(group, 0, HUSPR_ATTR_XLU);
    SprScaleSet(group, 0, 1.0f, 1.0f);
    type = animType;
    HuSprAnmModeSet(group, 0, type);
    SprAnimSet(group, 0, fileId, anim);
    SprPrioSet(group, 0, 10);
    if (type == 0) {
        SprBankSet(group, 0, 0);
    }
    return slot;
}

// Remove a sprite.
void espKill(u16 spriteId) {
    EspData *sprite;

    sprite = espData + spriteId;
    if ((sprite->flags & 1) != 0) {
        SprKill(sprite->sprGrp);
        sprite->flags = 0;
        sprite->next = espFreeSlot;
        espFreeSlot = spriteId;
    }
}
