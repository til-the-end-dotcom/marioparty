// The trail of small stars behind a moving model, and small films of a character for the results.
// Mario Party 2: the MBTrail functions.

#include "common.h"
#include "42E40.h"

typedef struct StarGlowWork {
    /* 0x00 */ Object *obj;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec velocity;
    /* 0x1C */ Vec scale;
    /* 0x28 */ f32 time;
} StarGlowWork;

void sMBTrailPieceProc(void);
extern s16 mbTrailPieceF;

Process *sMBTrailPieceCreate(Object *obj, Vec *pos, Vec *velocity, Vec *scale, f32 time);
s16 Hu3DModelCameraGet(s16 modelId);

typedef struct MBTrail {
    /* 0x00 */ Process *process;
    /* 0x04 */ Object *object;
    /* 0x08 */ Object *target;
    /* 0x0C */ Vec ofs;
    /* 0x18 */ s16 type;
    /* 0x1A */ u16 flags;
} MBTrail;
void sMBTrailProc(void);

// Mario Party 2: sMBTrailPieceProc

// A small film of a character, one picture file per frame.
typedef struct MBCharFilm {
    /* 0x00 */ u16 stat; // bit flags
    /* 0x02 */ s16 no; // current picture
    /* 0x04 */ s16 num;
    /* 0x06 */ u16 prio;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 file; // of the first picture
    /* 0x14 */ Process *process;
    /* 0x18 */ MBSprSet *sprite;
} MBCharFilm; // sizeof 0x1C

MBCharFilmFile mbCharFilmFileTbl0[] = {
    { 0x100000, 23, { 0, 0 } },
    { 0x100034, 32, { 0, 0 } },
    { 0x100082, 58, { 0, 0 } },
    { 0x1001E5, 38, { 0, 0 } },
    { 0x1000F3, 57, { 0, 0 } },
    { 0x100169, 63, { 0, 0 } }
};

MBCharFilmFile mbCharFilmFileTbl1[] = {
    { 0x100017, 29, { 0, 0 } },
    { 0x100054, 46, { 0, 0 } },
    { 0x1000BC, 55, { 0, 0 } },
    { 0x10020B, 55, { 0, 0 } },
    { 0x10012C, 61, { 0, 0 } },
    { 0x1001A8, 61, { 0, 0 } }
};

// One piece of the trail: it drifts, turns and shrinks, then goes away.
void sMBTrailPieceProc(void) {
    StarGlowWork *work = HuPrcCurrentGet()->user_data;
    Object *obj = work->obj;
    f32 angle;
    f32 scale;

    MBModelDispOn(obj);
    HuVecCopy3F(&obj->coords, &work->pos);
    for (angle = 0.0f; mbTrailPieceF != 0;) {
        scale = cosdf(angle);
        HuVecCopyXYZ(&obj->xScale, scale * work->scale.x, scale * work->scale.y, scale * work->scale.z);
        angle += 90.0f / work->time;
        if (angle >= 90.0f) {
            break;
        }
        HuPrcVSleep();
        obj->coords.x += work->velocity.x * work->scale.x;
        obj->coords.y += work->velocity.y * work->scale.y;
        obj->coords.z += work->velocity.z * work->scale.z;
    }
    MBModelKill(obj);
    EndProcess(NULL);
}

// Starts one piece of the trail at a position.
Process *sMBTrailPieceCreate(Object *obj, Vec *pos, Vec *velocity, Vec *scale, f32 time) {
    Process *process = omAddPrcObj(sMBTrailPieceProc, 0x4700, 0, 0x40);
    StarGlowWork *work = HuMemMemoryAlloc(process->heap, sizeof(StarGlowWork));

    process->user_data = work;
    work->obj = MBModelParamCreate(obj);
    Hu3DModelCameraSet(work->obj->omObj1->model[0], Hu3DModelCameraGet(obj->omObj1->model[0]));
    HuVecCopy3F(&work->pos, pos);
    HuVecCopy3F(&work->velocity, velocity);
    HuVecCopy3F(&work->scale, scale);
    work->time = time;
    return process;
}

// Leaves pieces around a model while it moves, until the trail is stopped.
void sMBTrailProc(void) {
    f32 offset;
    Vec scale;
    Vec pos;
    Vec velocity;
    MBTrail *trail = HuPrcCurrentGet()->user_data;
    Process *process = HuPrcCurrentGet();

    while (1) {
        switch (trail->type) {
            case 0:
            case 1:
                HuPrcSleep(0);
                break;
            case 2:
                HuPrcSleep(1);
                break;
        }
        if (trail->flags & 1) {
            break;
        }
        scale.x = trail->target->xScale;
        scale.y = trail->target->yScale;
        scale.z = trail->target->zScale;
        pos.x = trail->ofs.x * scale.x + trail->target->coords.x;
        pos.y = trail->ofs.y * scale.y + trail->target->coords.y + trail->target->height;
        pos.z = trail->ofs.z * scale.z + trail->target->coords.z;
        offset = ((rand8() % 200) - 100) * 0.5f;
        pos.x += offset * scale.x;
        offset = ((rand8() % 200) - 100) * 0.5f;
        pos.y += offset * scale.y;
        offset = ((rand8() % 200) - 100) * 0.5f;
        pos.z += offset * scale.z;
        switch (trail->type) {
            case 1:
            case 2:
                HuVecCopyXYZ(&velocity, 0.0f, -8.0f, 0.0f);
                HuPrcChildLink(process, sMBTrailPieceCreate(trail->object, &pos, &velocity, &scale, 8.0f));
                break;
            case 0:
                HuVecCopyXYZ(&velocity, 0.0f, -5.0f, 0.0f);
                HuPrcChildLink(process, sMBTrailPieceCreate(trail->object, &pos, &velocity, &scale, 16.0f));
                break;
        }
    }
    HuPrcChildWatch();
    MBModelKill(trail->object);
    FreeTemp(trail);
    EndProcess(NULL);
}

// Starts a trail behind a model. type sets the pace and the direction of the pieces.
void *MBTrailCreate(Object *target, s16 type) {
    MBTrail *work;

    mbTrailPieceF = 1;
    work = MallocTemp(sizeof(MBTrail));
    if (work != NULL) {
        work->process = omAddPrcObj(sMBTrailProc, 0x4700, 0, 0);
        work->process->user_data = work;
        work->object = MBModelCreate(0x6B, NULL);
        MBModelDispOff(work->object);
        work->target = target;
        work->type = type;
        HuVecCopyXYZ(&work->ofs, 0.0f, -30.0f, 0.0f);
        work->flags = 0;
        }
    return work;
}

// Lets a trail end.
void MBTrailStop(void *work) {
    ((MBTrail *) work)->flags |= 1;
}

// Let all pieces of the trails disappear.
void MBTrailPieceStop(void) {
    mbTrailPieceF = 0;
}

// Pass priority, position and size of the film to its sprite.
void sMBCharFilmPosSet(MBCharFilm *film) {
    MBSprSet *sprite;

    sprite = film->sprite;
    SprPrioSet(sprite->spriteGroup, 0, film->prio);
    SprPosSet(sprite->spriteGroup, 0, film->x, film->y);
    SprScaleSet(sprite->spriteGroup, 0, film->scale, film->scale);
}

// Read the current picture of the film and make its sprite.
void sMBCharFilmSprCreate(MBCharFilm *film) {
    MBSprSet *oldSprite;
    MBSprSet *sprite;
    void *data;

    oldSprite = film->sprite;
    if (oldSprite != NULL) {
        MBSprSetKill(oldSprite);
    }
    sprite = MBSprSetCreate(1, 0);
    film->sprite = sprite;
    data = DataRead(film->no + film->file);
    *sprite->model = SprAnimRead(data);
    SprAnimSet(sprite->spriteGroup, 0, *sprite->model, 0);
    SprAttrSet(sprite->spriteGroup, 0, 0x1800);
    DataClose(data);
}

// Shows the next picture of the film every frame, forward or backward.
void sMBCharFilmProc(void) {
    MBCharFilm *work = HuPrcCurrentGet()->user_data;

    work->stat |= 1;
    while (TRUE) {
        sMBCharFilmPosSet(work);
        HuPrcVSleep();
        if (work->stat & 2) {
            continue;
        }
        if (work->stat & 4) {
            work->no--;
            if (work->no < 0) {
                work->no = 0;
                work->stat &= ~1;
                continue;
            }
        } else {
            work->no++;
            if (work->no >= work->num) {
                work->no = work->num - 1;
                work->stat &= ~1;
                continue;
            }
        }
        work->stat |= 1;
        sMBCharFilmSprCreate(work);
    }
}

// Start a film of a character. type 0 or 1 selects the film, 0x80 plays it backward.
MBCharFilm *MBCharFilmCreate(s16 charNo, s16 type) {
    MBCharFilm *film = MallocTemp(sizeof(MBCharFilm));

    if (film != NULL) {
        if (type & 0x80) {
            film->stat = 4;
        } else {
            film->stat = 0;
        }
        type &= ~0x80;
        film->no = 0;
        film->prio = 0x8000;
        film->x = 160;
        film->y = 120;
        film->scale = 1.0f;
        film->sprite = NULL;
        if (type == 0) {
            film->file = mbCharFilmFileTbl0[charNo].file;
            film->num = mbCharFilmFileTbl0[charNo].num;
        } else {
            film->file = mbCharFilmFileTbl1[charNo].file;
            film->num = mbCharFilmFileTbl1[charNo].num;
        }
        if (film->stat & 4) {
            film->no = film->num - 1;
        }
        sMBCharFilmSprCreate(film);
        film->process = omAddPrcObj(sMBCharFilmProc, 0x1001, 0, 0);
        film->process->user_data = film;
    }
    return film;
}

// Remove a film.
void MBCharFilmKill(MBCharFilm *film) {
    if (film->sprite != NULL) {
        MBSprSetKill(film->sprite);
    }
    EndProcess(film->process);
    FreeTemp(film);
}
