// Mario Bandstand, helpers: camera, random numbers and sprites as models.
#include "common.h"
#include "MarioBandstand.h"

s32 marioBandstand_RandSeed = 0;

// Sets the camera.
void marioBandstand_CameraSet(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    marioBandstand_CameraZoom = zoom;
}

// One step of the random numbers.
s32 marioBandstand_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Returns the next random number.
s32 marioBandstand_RandNext(void) {
    return marioBandstand_RandSeed = marioBandstand_RandStep(marioBandstand_RandSeed);
}

// Makes a model from a sprite; a file is loaded only once.
s32 marioBandstand_SprModelAdd(omObjData *obj, s32 file, u16 attr, u8 layer, s16 modelNo, s16 fileNo) {
    u16 model;
    u16 sprModel;
    void *data;

    if (marioBandstand_SprModels[fileNo] < 0) {
        data = DataRead(file);
        sprModel = HmfSprModelCreate(data, attr, layer);
        HuMemDirectFree(data);
        marioBandstand_SprModels[fileNo] = sprModel;
    } else {
        sprModel = HmfSprModelLink(marioBandstand_SprModels[fileNo], layer);
    }
    model = HmfSprData[(s16) sprModel].model;
    obj->model[modelNo] = model;
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    return (s16) sprModel;
}
