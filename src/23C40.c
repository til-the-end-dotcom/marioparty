// The global lights. Mario Party 2: 274D0.c.

#include "common.h"
#include "23C40.h"

void guMtxL2F(f32 mf[4][4], Mtx *m);

extern u8 D_800EE9A5[];
extern s8 D_800EE9A6[];
extern s8 D_800EE9A8[];



// Sets eight gray default lights.
void HmfLightInit(void) {
    s16 next;
    s16 i;
    s32 no;
    s32 ofs;

    i = 0;
    do {
        no = i;
        ofs = no * 7;
        *(u8 *) ((u8 *) D_800EE9A5 + ofs) = 0;
        *(u8 *) ((u8 *) D_800EE9A2 + ofs) = Hu3DLightWork.params[no].g = Hu3DLightWork.params[no].b = 0x40;
        *(s8 *) ((u8 *) D_800EE9A6 + ofs) = Hu3DLightWork.params[no].dirY = 0;
        *(s8 *) ((u8 *) D_800EE9A8 + ofs) = 0x64;
        next = i + 1;
        i = next;
    } while (next < 8);
    Hu3DLightWork.maxNo = 1;
}

// Does nothing.
void HmfLightClose(s32 bufNo) {
}

// Fills a camera's light list. Lights with stat & 1 have their direction turned into view space.
void HmfLightExec(s16 camNo) {
    s16 i;

    Hu3DLightP = Hu3DLightWork.lights[Hu3DBufNo][camNo];
    for (i = 0; i < Hu3DLightWork.maxNo + 1; i++) {
        Light *light = &Hu3DLightP[i];

        light->l.col[0] = light->l.colc[0] = Hu3DLightWork.params[i].r;
        light->l.col[1] = light->l.colc[1] = Hu3DLightWork.params[i].g;
        light->l.col[2] = light->l.colc[2] = Hu3DLightWork.params[i].b;
        if (Hu3DLightWork.params[i].stat & 1) {
            f32 viewMtx[4][4];
            f32 x = Hu3DLightWork.params[i].dirX;
            f32 y = Hu3DLightWork.params[i].dirY;
            f32 z = Hu3DLightWork.params[i].dirZ;
            f32 viewX;
            f32 viewY;
            f32 viewZ;
            f32 len;

            guMtxL2F(viewMtx, &Hu3DCamMtxP[1]);
            viewX = x * viewMtx[0][0] + y * viewMtx[1][0] + z * viewMtx[2][0];
            viewY = x * viewMtx[0][1] + y * viewMtx[1][1] + z * viewMtx[2][1];
            viewZ = x * viewMtx[0][2] + y * viewMtx[1][2] + z * viewMtx[2][2];
            len = viewX * viewX + viewY * viewY + viewZ * viewZ;
            len = kmc_sqrtf(len);
            light->l.dir[0] = (viewX / len) * 120.0f;
            light->l.dir[1] = (viewY / len) * 120.0f;
            light->l.dir[2] = (viewZ / len) * 120.0f;
        } else {
            light->l.dir[0] = Hu3DLightWork.params[i].dirX;
            light->l.dir[1] = Hu3DLightWork.params[i].dirY;
            light->l.dir[2] = Hu3DLightWork.params[i].dirZ;
        }
    }
}

// Writes the light colors into camera 0's list.
void HmfLightReset(void) {
    s16 i;

    Hu3DLightP = &Hu3DLightWork.lights[Hu3DBufNo][0];
    for (i = 0; i < Hu3DLightWork.maxNo + 1; i++) {
        Hu3DLightP[i].l.col[0] = Hu3DLightP[i].l.colc[0] = Hu3DLightWork.params[i].r;
        Hu3DLightP[i].l.col[1] = Hu3DLightP[i].l.colc[1] = Hu3DLightWork.params[i].g;
        Hu3DLightP[i].l.col[2] = Hu3DLightP[i].l.colc[2] = Hu3DLightWork.params[i].b;
    }
}

// Sets the number of directional lights (7 at most).
void HmfLightMaxSet(s32 num) {
    s16 maxNo;

    maxNo = num;
    if ((s16) num >= 8) {
        maxNo = 7;
    }
    Hu3DLightWork.maxNo = maxNo;
}

// Clears then sets status bits of a light.
void HmfLightStatSet(s16 lightNo, s32 clearBits, s32 setBits) {
    s32 ofs;

    if (Hu3DLightWork.maxNo >= lightNo) {
        ofs = lightNo * 7;
        D_800EE9A5[ofs] = setBits | (D_800EE9A5[ofs] & ~clearBits);
    }
}

// Sets a light's color.
void HmfLightColorSet(s16 lightNo, u8 r, u8 g, u8 b) {
    if (Hu3DLightWork.maxNo >= lightNo) {
        Hu3DLightWork.params[lightNo].r = r;
        Hu3DLightWork.params[lightNo].g = g;
        Hu3DLightWork.params[lightNo].b = b;
    }
}

// Sets a light's direction, scaled to length 120.
void HmfLightDirSet(s32 lightNo, f32 x, f32 y, f32 z) {
    s16 index = lightNo;
    f32 length;

    if (Hu3DLightWork.maxNo >= index) {
        length = x * x + y * y;
        length = kmc_sqrtf(length + z * z);
        Hu3DLightWork.params[index].dirX = x / length * 120.0f;
        Hu3DLightWork.params[index].dirY = y / length * 120.0f;
        Hu3DLightWork.params[index].dirZ = z / length * 120.0f;
    }
}
