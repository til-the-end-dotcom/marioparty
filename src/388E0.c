// Textures, palettes and texture animations of the models. Mario Party 2: 3D6A0.c.

#include "common.h"
#include "engine/mallocblock.h"
#include "game/hmfman.h"

u8* HmfChunkFind(s32, u8*, u8*);
u8* HmfChunkNext(u8*);
s16 HmfStringGet(HmfData*, u8*, s16);
HmfTexEntry* HuTexSearch(HmfData*, u8*);
void HuTexLoadPal(HmfData *arg0);
void HuTexAnimInit(void);
void HuAnimDataInit(void);
int strcmp(const u8 *a, const u8 *b);
char *strcpy(char *dst, const char *src);

extern HmfPalette* HuPalTbl;
extern HmfAnimPlayer* HmfAnimTbl;
extern HmfTexEntry* HuTexTbl;
extern HmfAnimData* HuAnimDataTbl;

void HuTexRelease(HmfData *hmf);
void HuPalFree(HmfPalette *pal);

#define HUTEX_TAG 15000 // textures and palettes

void HuPalSetup(u8 *p, HmfData *file, HmfPalette *out);

void HuTexReplaceDefault(HmfTexEntry *tex);

void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits);

void HmfAnimBankSet(s32 player, u8 bank);

void HmfAnimKill(s16 player);

#define TEXANIM_OFF 0x80 // HmfTexAttr.animNo: no player, or it is hidden

void HmfAnimHide(HmfData *hmf);

void HmfAnimShow(HmfData *hmf);

#define HUTEX_MAX 128

void HuTexSizeGet(const char *name, u16 *out);

#define TMEM_SIZE 0x1000 // of the RDP; half of it if there is a palette

HmfPalette *HuPalSearch(HmfData *file, s16 nameNum);

#define HUPAL_MAX 128

void HuPalFreeFile(HmfData *file);

#define ANIM_SPEED_1 16 // normal speed of a player

void HmfAnimFrameSet(s32 player, u8 frame);

u8 HmfAnimFrameCountGet(s16 player);

void HmfAnimSpeedSet(s16 player, f32 speed);

#define HUANIM_TAG(id) ((id) + 20000)

void HuMemDelayedFreeAllWithTag(s16 tag);

#define HUANIM_DATA_MAX 32

#define HMFANIM_MAX 128 // players

void HmfAnimKillAll(void);

void HmfAnimKill2(s16 player);

HmfTexEntry *HuTexSearchByName(HmfData *hmf, const char *name);

void HuTexSetup(u8 *chunk, HmfData *load, HmfTexEntry *entry);

u16 sHuTexDefaultImg[] = {
    0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1,
    0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1, 0x3C1
};

// stands in for a texture that is not there
HmfTexEntry HuTexDefault = {
    "0123456789ABCDE", 0, 2, 4, 4, 0xFF00, 0, 0, 0, (u8 *) sHuTexDefaultImg, (struct HmfData *) 0xFFFFFFFF, NULL
};

// Allocate the texture and palette tables and set up the animation tables.
void HuTexInit(void) {
    s16 i;

    HuTexTbl = HuMemAlloc(128 * sizeof(HmfTexEntry));
    HuPalTbl = HuMemAlloc(128 * sizeof(HmfPalette));

    for (i = 0; i < 128; i++) {
        HuTexTbl[i].nameHash = 0;
    }

    for (i = 0; i < 128; i++) {
        HuPalTbl[i].nameHash = 0;
    }

    HmfLoadFlags = 0;
    HuTexAnimInit();
}

// Register every "BMP1" chunk of a model file (after its palettes). A texture with the same name and id is shared.
void HuTexLoadBmp(HmfData* file) {
    HmfTexEntry* tex;
    s16 id;
    u8* chunk;
    u8 name[24];
    s16 i;

    HuTexLoadPal(file);

    for (chunk = file->chunks; chunk < (u8*) file->fileEnd;) {
        chunk = HmfChunkFind(0x424D5031, chunk, file->fileEnd);
        if (chunk == NULL) {
            break;
        }

        id = HmfStringGet(file, name, (chunk[8] << 8) + chunk[9]);
        for (i = 0; i < 128; i++) {
            if (HuTexTbl[i].nameHash == id && strcmp(&HuTexTbl[i], name) == 0) {
                break;
            }
        }

        if (i == 128) {
            for (i = 0; i < 128; i++) {
                if (HuTexTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == 128) {
                break;
            }
            tex = &HuTexTbl[i];
            tex->nameHash = id;
            strcpy(tex, name);
            tex->file = file;
            HuTexSetup(chunk, file, tex);
        } else {
            tex = &HuTexTbl[i];
            if (HmfLoadFlags & 2) {
                HuMemDelayedFree(tex->img);
                tex->file = file;
                HuTexSetup(chunk, file, tex);
            }
        }

        chunk = HmfChunkNext(chunk + 4);
    }
}

// Free the textures (and their palettes) of a model that no other loaded model refers to.
void HuTexRelease(HmfData *hmf) {
    HmfTexEntry *tex;
    HmfData *other;
    s16 i;
    s16 j;
    s16 k;

    if (hmf->texAttrs == NULL) {
        return;
    }
    for (i = 0; i < hmf->texAttrNum; i++) {
        tex = hmf->texAttrs[i].tex;
        if (tex->nameHash == 0) {
            continue;
        }
        for (j = 0; j < HU3D_MODEL_MAX; j++) {
            other = HmfModelData[j].hmf;
            if (other == NULL || (u8)HmfModelData[j].layer != 0 || hmf == other) {
                continue;
            }
            if (other->texAttrs == NULL) {
                continue;
            }
            for (k = 0; k < other->texAttrNum; k++) {
                if (other->texAttrs[k].tex == tex) {
                    break;
                }
            }
            if (k != other->texAttrNum) {
                break;
            }
        }
        if (j == HU3D_MODEL_MAX) {
            tex->nameHash = 0;
            tex->file = NULL;
            if (tex->fmt == G_IM_FMT_CI) {
                HuPalFree(tex->palette);
            }
            HuMemDelayedFree(tex->img);
        }
    }
}

// Find the texture with name number nameNum of a file.
HmfTexEntry* HuTexSearchByNum(HmfData* file, s16 nameNum) {
    u8 name[24];

    HmfStringGet(file, name, nameNum);
    return HuTexSearch(file, name);
}

// Find a texture by name.
HmfTexEntry *HuTexSearchByName(HmfData *hmf, const char *name) {
    return HuTexSearch(hmf, name);
}

// Return the loaded texture with this name, or NULL.
HmfTexEntry* HuTexSearch(HmfData* file, u8* name) {
    u16 id;
    u16 i;

    id = HmfStringHash(name);

    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash != 0 && HuTexTbl[i].nameHash == id
            && strcmp(&HuTexTbl[i], name) == 0) {
            break;
        }
    }

    if (i == 128) {
        return NULL;
    }

    return &HuTexTbl[i];
}

// Fill a texture entry from a "BMP1" chunk: size, format and pixel data. 24 bit images are converted to RGBA16 using only their red byte, so they come out gray. Of an image too big for the texture memory, only 16x16 texels are used.
void HuTexSetup(u8 *chunk, HmfData *load, HmfTexEntry *entry) {
    u8 *dst;
    u8 value;
    u16 color;
    u16 format;
    u16 size;
    u16 i;

    chunk += 0xB;
    entry->width = chunk[3];
    entry->height = chunk[5];
    if (chunk[0] == 0x28) {
        entry->fmt = G_IM_FMT_CI;
        entry->palette = HuPalSearch(load, (chunk[6] << 8) + chunk[7]);
        entry->paletteNo = (chunk[8] << 8) + chunk[9];
        entry->siz = G_IM_SIZ_8b;
        if (entry->palette->numColors <= 16) {
            format = 1;
        } else {
            format = 2;
        }
        chunk += 4;
    } else {
        switch (chunk[1]) {
            case 8:
                entry->siz = G_IM_SIZ_8b;
                format = 2;
                break;
            case 16:
                entry->siz = G_IM_SIZ_16b;
                format = 4;
                break;
            case 4:
                entry->siz = G_IM_SIZ_4b;
                format = 1;
                break;
            case 32:
                entry->siz = G_IM_SIZ_32b;
                format = 8;
                break;
            default:
                entry->siz = G_IM_SIZ_16b;
                format = 6;
                break;
        }
        switch (chunk[0]) {
            case 0x26:
                entry->fmt = G_IM_FMT_RGBA;
                break;
            case 0x27:
                entry->fmt = G_IM_FMT_RGBA;
                break;
            case 0x25:
                entry->fmt = G_IM_FMT_IA;
                break;
            default:
                entry->fmt = G_IM_FMT_I;
                break;
        }
    }
    size = (chunk[8] << 8) + chunk[9];
    if (format != 6) {
        if ((entry->fmt == G_IM_FMT_CI && size > TMEM_SIZE / 2) || size > TMEM_SIZE) {
            entry->width = entry->height = 16;
        }
        entry->img = HuMemAllocTag(size, HUTEX_TAG);
        HuMemCopy(chunk + 0xA, entry->img, size);
    } else {
        size = size / 3 * 2;
        if (size > TMEM_SIZE) {
            entry->width = entry->height = 16;
        }
        entry->img = HuMemAllocTag(size, HUTEX_TAG);
        dst = entry->img;
        chunk += 0xA;
        for (i = 0; i < size; i += 2) {
            value = *chunk & 0xF8;
            color = (value << 8) + (value << 3) + (value >> 2) + 1;
            /* red, green and blue */
            chunk++;
            chunk++;
            chunk++;
            *dst++ = color >> 8;
            *dst++ = color;
        }
    }
}

// Register every "PAL1" chunk of a model file, counting how often each palette is used.
void HuTexLoadPal(HmfData *load) {
    u8 name[24];
    u8 *cur = load->chunks;
    HmfPalette *entry;
    s16 id;
    s16 i;

    while (cur < load->fileEnd) {
        cur = HmfChunkFind(0x50414C31, cur, load->fileEnd);
        if (cur == NULL) {
            break;
        }
        id = HmfStringGet(load, name, (cur[8] << 8) + cur[9]);
        for (i = 0; i < 128; i++) {
            if (HuPalTbl[i].nameHash == id && strcmp((HmfTexEntry *) &HuPalTbl[i], name) == 0) {
                break;
            }
        }
        if (i == 128) {
            for (i = 0; i < 128; i++) {
                if (HuPalTbl[i].nameHash == 0) {
                    break;
                }
            }
            if (i == 128) {
                break;
            }
            entry = &HuPalTbl[i];
            entry->nameHash = id;
            strcpy(entry, name);
            entry->file = load;
            entry->refCount = 1;
            HuPalSetup(cur, load, entry);
        } else {
            entry = &HuPalTbl[i];
            if (HmfLoadFlags & 2) {
                HuMemDelayedFree((void *) entry->img);
                entry->file = load;
                HuPalSetup(cur, load, entry);
            }
            entry->refCount++;
        }
        cur = HmfChunkNext(cur + 4);
    }
}

// Return the palette with name number nameNum of a file, or NULL.
HmfPalette *HuPalSearch(HmfData *file, s16 nameNum) {
    u8 name[0x18];
    u16 hash = HmfStringGet(file, name, nameNum);
    u16 i;

    for (i = 0; i < 128; i++) {
        if ((u16) HuPalTbl[i].nameHash != 0 && (u16) HuPalTbl[i].nameHash == hash && strcmp((HmfTexEntry *) &HuPalTbl[i], name) == 0) {
            break;
        }
    }
    if (i == 128) {
        return NULL;
    }
    return &HuPalTbl[i];
}

// Free all palettes that belong to a file.
void HuPalFreeFile(HmfData *file) {
    s16 i;

    for (i = 0; i < HUPAL_MAX; i++) {
        if (HuPalTbl[i].nameHash != 0 && HuPalTbl[i].file == file) {
            HuPalFree(&HuPalTbl[i]);
        }
    }
}

// Free one palette entry.
void HuPalFree(HmfPalette *pal) {
    pal->nameHash = 0;
    pal->file = NULL;
    HuMemDelayedFree(pal->img);
}

// Convert a "PAL1" chunk of 32 bit colors to an RGBA16 palette. Alpha below 0x80 becomes transparent.
void HuPalSetup(u8 *p, HmfData *file, HmfPalette *out) {
    s16 count;
    u16 *pal;
    s16 i;

    p += 0xA;
    count = (p[0] << 8) + p[1];
    out->img = HuMemAllocTag(count * 2, HUTEX_TAG);
    out->numColors = count;
    p += 2;
    pal = out->img;
    for (i = 0; i < count; i++) {
        pal[i] = ((p[i * 4] & 0xF8) << 8) + ((p[i * 4 + 1] & 0xF8) << 3) + ((p[i * 4 + 2] & 0xF8) >> 2) + (p[i * 4 + 3] >= 0x80 ? 1 : 0);
    }
}

// Makes every model that uses the given texture use the default entry instead.
void HuTexReplaceDefault(HmfTexEntry *tex) {
    HmfData *hmf;
    s16 i;
    s16 j;

    for (i = 0; i < HU3D_MODEL_MAX; i++) {
        if (HmfModelData[i].hmf != NULL) {
            hmf = HmfModelData[i].hmf;
            for (j = 0; j < hmf->texAttrNum; j++) {
                if (hmf->texAttrs[j].tex == tex) {
                    hmf->texAttrs[j].tex = &HuTexDefault;
                }
            }
        }
    }
}

// Allocate and clear the animation players and the animation data table.
void HuTexAnimInit(void) {
    s16 i;

    HmfAnimTbl = HuMemAlloc(128 * sizeof(HmfAnimPlayer));

    for (i = 0; i < 128; i++) {
        HmfAnimTbl[i].dataNo = -1;
    }

    HuAnimDataInit();
}

// Create an animation player from the animation data and attach it to the named texture of one model, or of every model if hmf is -1. Returns the player number, or -1.
s16 HmfAnimCreate(HmfData *hmf, void *data, s32 bankNo, char *name) {
    s16 id;
    s16 i;
    s16 j;
    s16 k;
    HmfTexEntry *tex;

    id = HmfStringHash(name);
    for (i = 0; i < HUTEX_MAX; i++) {
        if (HuTexTbl[i].nameHash == id) {
            break;
        }
    }
    if (i == HUTEX_MAX) {
        return -1;
    }
    for (j = 0; j < HMFANIM_MAX; j++) {
        if (HmfAnimTbl[j].dataNo == -1) {
            break;
        }
    }
    if (j == HMFANIM_MAX) {
        return -1;
    }
    HmfAnimTbl[j].dataNo = HuAnimDataRead(data);
    HmfAnimTbl[j].bankNo = bankNo;
    HmfAnimTbl[j].frameNo = 0;
    HmfAnimTbl[j].time = 0;
    HmfAnimTbl[j].speed = ANIM_SPEED_1;
    HmfAnimTbl[j].attr = 0;
    HuAnimDataTbl[HmfAnimTbl[j].dataNo].refCount = 1;
    tex = &HuTexTbl[i];
    if (hmf != (HmfData *)-1) {
        for (i = 0; i < hmf->texAttrNum; i++) {
            if (hmf->texAttrs[i].tex == tex) {
                hmf->texAttrs[i].animNo = j;
            }
        }
    } else {
        for (k = 0; k < HU3D_MODEL_MAX; k++) {
            if (HmfModelData[k].hmf != NULL && (u8)HmfModelData[k].layer == 0) {
                hmf = HmfModelData[k].hmf;
                for (i = 0; i < hmf->texAttrNum; i++) {
                    if (hmf->texAttrs[i].tex == tex) {
                        hmf->texAttrs[i].animNo = j;
                    }
                }
            }
        }
    }
    return j;
}

// Like HmfAnimCreate, but the new player shares the animation data of the existing player srcPlayer.
s16 HmfAnimLink(HmfData *model, u16 player, s16 bankNo, u8 *name) {
    s16 i;
    s16 j;
    s16 slot;
    s16 textureId;
    HmfAnimPlayer *p;
    HmfTexEntry *image;

    textureId = HmfStringHash(name);
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].nameHash == textureId) {
            break;
        }
    }
    if (i == 128) {
        osSyncPrintf("Can't Find TextureName! LinkAnimMAn\n");
        return -1;
    }
    for (slot = 0; slot < 128; slot++) {
        if (HmfAnimTbl[slot].dataNo == -1) {
            break;
        }
    }
    if (slot == 128) {
        osSyncPrintf("Anime Link Over!\n");
        return -1;
    }
    p = &HmfAnimTbl[slot];
    p->dataNo = HmfAnimTbl[player].dataNo;
    p->bankNo = bankNo;
    p->attr = 0;
    p->time = 0;
    p->frameNo = 0;
    p->speed = 16;
    HuAnimDataTbl[p->dataNo].refCount++;
    image = &HuTexTbl[i];
    if (model != (HmfData *) -1) {
        for (i = 0; i < model->texAttrNum; i++) {
            if (model->texAttrs[i].tex == image) {
                model->texAttrs[i].animNo = slot;
            }
        }
    } else {
        for (j = 0; j < 128; j++) {
            if (HmfModelData[j].hmf != NULL && (u8) HmfModelData[j].layer == 0) {
                model = HmfModelData[j].hmf;
                for (i = 0; i < model->texAttrNum; i++) {
                    if (model->texAttrs[i].tex == image) {
                        model->texAttrs[i].animNo = slot;
                    }
                }
            }
        }
    }
    return slot;
}

// Allocate the animation data table and mark all 32 sets free.
void HuAnimDataInit(void) {
    s16 i;

    HuAnimDataTbl = HuMemAlloc(32 * sizeof(HmfAnimData));

    for (i = 0; i < 32; i++) {
        HuAnimDataTbl[i].images = 0;
    }
}

// Unpack an animation file (palette, images and frame banks) into a free data set. A file without banks gets one bank that shows each image for one frame. Returns the set number, or -1 if all are used.
s16 HuAnimDataRead(void *fileData) {
    u8 *data = fileData;
    HmfAnimData *anim;
    HmfAnimBmp *tex;
    HmfAnimFrame *frame;
    u8 *p;
    u8 *src;
    u8 *img;
    s16 id;
    s16 i;
    s16 j;
    s16 count;
    s16 w;
    s16 h;
    s16 n;
    s16 total;
    s16 dur;
    s16 v;
    s16 bpp;
    s16 npal;
    s32 size;

    for (id = 0; id < HUANIM_DATA_MAX; id++) {
        if (HuAnimDataTbl[id].images == NULL) {
            break;
        }
    }
    if (id == HUANIM_DATA_MAX) {
        return -1;
    }
    anim = &HuAnimDataTbl[id];
    anim->bmpNum = count = (data[0x10] << 8) + data[0x11];
    anim->images = HuMemAllocTag(count * 12, HUANIM_TAG(id));
    p = data + (data[1] << 16) + (data[2] << 8) + data[3];
    anim->flags = (data[0x18] << 8) + data[0x19];
    bpp = anim->flags & 0xFF;
    for (i = 0; i < count; i++, p += 12) {
        tex = &anim->images[i];
        img = data + (p[1] << 16) + (p[2] << 8) + p[3];
        w = tex->width = (p[4] << 8) + p[5];
        h = tex->height = (p[6] << 8) + p[7];
        tex->centerX = (p[8] << 8) + p[9];
        tex->centerY = (p[10] << 8) + p[11];
        tex->data = HuMemAllocTag(w * h * bpp / 8, HUANIM_TAG(id));
        HuMemCopy(img, tex->data, w * h * bpp / 8);
    }
    anim->bankNum = n = (data[0x12] << 8) + data[0x13];
    if (n != 0) {
        anim->banks = HuMemAllocTag(n * sizeof(HmfAnimBank), HUANIM_TAG(id));
        p = data + (data[5] << 16) + (data[6] << 8) + data[7];
        for (i = 0; i < n; i++) {
            src = data + (p[i * 4 + 1] << 16) + (p[i * 4 + 2] << 8) + p[i * 4 + 3];
            anim->banks[i].frameNum = v = (src[0] << 8) + src[1];
            anim->banks[i].frames = HuMemAllocTag(v * sizeof(HmfAnimFrame), HUANIM_TAG(id));
            src += 2;
            total = 0;
            for (j = 0; j < v; j++, src += 7) {
                frame = &anim->banks[i].frames[j];
                frame->imageNo = (src[0] << 8) + src[1];
                frame->time = dur = (src[2] << 8) + src[3];
                if (dur > 0) {
                    total += dur;
                }
                frame->ofsX = src[4];
                frame->ofsY = src[5];
                frame->flip = src[6];
            }
            anim->banks[i].totalTime = total;
        }
    } else {
        anim->bankNum = 1;
        anim->banks = HuMemAllocTag(sizeof(HmfAnimBank), HUANIM_TAG(id));
        anim->banks->frameNum = v = count;
        anim->banks->frames = HuMemAllocTag(v * sizeof(HmfAnimFrame), HUANIM_TAG(id));
        for (j = 0; j < v; j++) {
            frame = &anim->banks->frames[j];
            frame->imageNo = j;
            frame->time = 1;
            frame->ofsY = 0;
            frame->ofsX = 0;
            frame->flip = 0;
        }
        anim->banks->totalTime = v;
    }
    npal = data[0x1A];
    anim->colorNum = npal;
    p = data + (data[0xD] << 16) + (data[0xE] << 8) + data[0xF];
    if (bpp < 9) {
        size = npal * 2;
        anim->palette = HuMemAllocTag(size, HUANIM_TAG(id));
        HuMemCopy(p, anim->palette, size);
    } else {
        anim->palette = NULL;
    }
    return id;
}

// Clear the player flags in clearBits, then set those in setBits.
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];

    p->attr = setBits | (p->attr & ~clearBits);
}

// Switch the player to another frame bank, from its first frame.
void HmfAnimBankSet(s32 player, u8 bank) {
    HmfAnimPlayer *p = &HmfAnimTbl[(s16)player];

    p->bankNo = bank;
    p->frameNo = 0;
    p->time = 0;
}

// Jump to a frame of the current bank and reset the speed to normal.
void HmfAnimFrameSet(s32 player, u8 frame) {
    HmfAnimPlayer *p = &HmfAnimTbl[(s16)player];
    HmfAnimBank *e;

    p->frameNo = frame;
    e = &HuAnimDataTbl[p->dataNo].banks[p->bankNo];
    if (e->frameNum <= frame) {
        p->frameNo = frame % e->frameNum;
    }
    p->time = 0;
    p->speed = ANIM_SPEED_1;
}

// Return the number of frames in the player's current bank.
u8 HmfAnimFrameCountGet(s16 player) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];
    HmfAnimBank *e = &HuAnimDataTbl[p->dataNo].banks[p->bankNo];

    return e->frameNum;
}

// Advance every running player by a number of ticks, stopping or looping at the end of its bank.
void HmfAnimExec(u16 ticks) {
    s16 i;
    s16 j;
    HmfAnimPlayer *player;
    HmfAnimBank *bank;

    for (i = 0; i < 128; i++) {
        if (HmfAnimTbl[i].dataNo == -1) {
            continue;
        }
        player = &HmfAnimTbl[i];
        if (!(player->attr & 1)) {
            bank = &HuAnimDataTbl[player->dataNo].banks[player->bankNo];
            for (j = 0; j < ticks; j++) {
                player->time += player->speed;
                while (player->time >= bank->frames[player->frameNo].time * 16) {
                    player->time -= bank->frames[player->frameNo].time * 16;
                    player->frameNo++;
                    if (bank->frameNum <= player->frameNo) {
                        if ((HmfAnimTbl[i].attr & 2) || bank->frames[player->frameNo - 1].time != -1) {
                            player->frameNo--;
                        } else {
                            player->frameNo = 0;
                        }
                    }
                }
            }
        }
    }
}

// Set a player's speed (1.0 is normal).
void HmfAnimSpeedSet(s16 player, f32 speed) {
    HmfAnimTbl[player].speed = speed * ANIM_SPEED_1;
}

// Free a player and release its animation data.
void HmfAnimKill(s16 player) {
    HmfAnimPlayer *p = &HmfAnimTbl[player];

    if (p->dataNo != -1) {
        HuAnimDataRelease(p->dataNo);
        p->dataNo = -1;
    }
}

// Drop one reference to a data set and free it when none are left.
void HuAnimDataRelease(s16 set) {
    if (HuAnimDataTbl[set].images != NULL) {
        HuAnimDataTbl[set].refCount--;
        if (HuAnimDataTbl[set].refCount == 0) {
            HuMemDelayedFreeAllWithTag(HUANIM_TAG(set));
            HuAnimDataTbl[set].images = NULL;
        }
    }
}

// Same as HmfAnimKill.
void HmfAnimKill2(s16 win) {
    HmfAnimKill(win);
}

// Free all animation data and mark all players free.
void HmfAnimKillAll(void) {
    s16 i;

    for (i = 0; i < HUANIM_DATA_MAX; i++) {
        if (HuAnimDataTbl[i].images != NULL) {
            HuAnimDataTbl[i].images = NULL;
            HuMemDelayedFreeAllWithTag(HUANIM_TAG(i));
        }
    }
    for (i = 0; i < HMFANIM_MAX; i++) {
        HmfAnimTbl[i].dataNo = -1;
    }
}

// Forget all textures and palettes and free their memory.
void HuTexKillAll(void) {
    s16 nextTex;
    s16 nextPal;
    s16 texNo;
    s16 palNo;
    HmfPalette *pal;
    HmfTexEntry *tex;

    texNo = 0;
    do {
        tex = &HuTexTbl[texNo];
        nextTex = texNo + 1;
        texNo = nextTex;
        tex->nameHash = 0;
    } while (nextTex < 0x80);
    palNo = 0;
    do {
        pal = &HuPalTbl[palNo];
        nextPal = palNo + 1;
        palNo = nextPal;
        pal->nameHash = 0;
    } while (nextPal < 0x80);
    HuMemDelayedFreeAllWithTag(0x3A98);
}

// Write the width and height of the named texture to out[0] and out[1]; unchanged if not found.
void HuTexSizeGet(const char *name, u16 *out) {
    u16 id = HmfStringHash(name);
    u16 i;
    HmfTexEntry *entry;

    for (i = 0; i < HUTEX_MAX; i++) {
        if (HuTexTbl[i].nameHash == id && strcmp(HuTexTbl[i].name, name) == 0) {
            break;
        }
    }
    if (i != HUTEX_MAX) {
        entry = HuTexTbl;
        out[0] = entry[i].width;
        out[1] = entry[i].height;
    }
}

// Before drawing a model: point each texture segment (and its palette segment) at the current animation frame, or at the model's own texture if it has no active player.
void HmfAnimSetSegments(HmfData *hmf) {
    HmfTexEntry *image;
    HmfAnimPlayer *player;
    s16 imageNo;
    HmfAnimBank *bank;
    s32 playerNo;
    s16 i;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].imgSeg == -1) {
            continue;
        }
        playerNo = hmf->texAttrs[i].animNo;
        if (!(playerNo & 0x80)) {
            if (HmfAnimTbl[playerNo].dataNo != -1) {
                player = &HmfAnimTbl[playerNo];
                bank = &HuAnimDataTbl[player->dataNo].banks[player->bankNo];
                imageNo = bank->frames[player->frameNo].imageNo;
                if (imageNo != -1) {
                    gSPSegment(gMainGfxPos++, hmf->texAttrs[i].imgSeg, osVirtualToPhysical(HuAnimDataTbl[player->dataNo].images[imageNo].data));
                    if (HuAnimDataTbl[player->dataNo].palette != NULL) {
                        gSPSegment(gMainGfxPos++, hmf->texAttrs[i].palSeg, osVirtualToPhysical(HuAnimDataTbl[player->dataNo].palette));
                    }
                    continue;
                }
            }
        }
        // NO-EFFECT-REVIEW: both arms are the same; the compiler merges them after it has chosen the registers, and it chooses others without the if.
        if (hmf) {
            image = hmf->texAttrs[i].tex;
            gSPSegment(gMainGfxPos++, hmf->texAttrs[i].imgSeg, osVirtualToPhysical(image->img));
            if (image->palette != NULL) {
                gSPSegment(gMainGfxPos++, hmf->texAttrs[i].palSeg, osVirtualToPhysical(((HmfTexEntry *) image->palette)->img));
            }
        } else {
            image = hmf->texAttrs[i].tex;
            gSPSegment(gMainGfxPos++, hmf->texAttrs[i].imgSeg, osVirtualToPhysical(image->img));
            if (image->palette != NULL) {
                gSPSegment(gMainGfxPos++, hmf->texAttrs[i].palSeg, osVirtualToPhysical(((HmfTexEntry *) image->palette)->img));
            }
        }
    }
}

// Show the model's own textures instead of its animations.
void HmfAnimHide(HmfData *hmf) {
    s16 i;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].imgSeg != -1) {
            hmf->texAttrs[i].animNo |= TEXANIM_OFF;
        }
    }
}

// Turn the model's texture animations back on.
void HmfAnimShow(HmfData *hmf) {
    s16 i;

    for (i = 0; i < hmf->texAttrNum; i++) {
        if (hmf->texAttrs[i].imgSeg != -1) {
            hmf->texAttrs[i].animNo &= TEXANIM_OFF - 1;
        }
    }
}
