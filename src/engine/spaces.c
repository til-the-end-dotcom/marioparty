// The spaces of a board: their file, chains, pictures and events.
// Mario Party 2: the MBMasu functions.

#include "engine/process.h"
#include "spaces.h"

void RenderSpaces(Gfx **gfx, void *arg1, u8 arg2);
void Hu3DLayerHookSet(s16, void*); // Unk

u8 *mbMasuFileData = NULL;
u32 mbMasuBmpFileTbl[10] = { 0, 0xA003D, 0xA003E, 0xA003F, 0xA0040, 0xA0042, 0xA0041, 0, 0xA0043, 0xA0044 };
u32 mbMasuBmpMapFileTbl[10] = { 0, 0xA0054, 0xA0055, 0xA0056, 0xA0057, 0xA0059, 0xA0058, 0, 0xA005A, 0xA005B };
u32 mbMasuBmpIslandFileTbl[10] = { 0, 0xA005D, 0xA005C, 0xA005E, 0xA005F, 0xA0060, 0, 0, 0, 0 };
f32 mbMasuScaleTbl[] = { 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
f32 mbMasuIslandScaleTbl[] = { 0.5f, 1.0f, 1.0f, 1.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

Vtx mbMasuVtx[] = {
    { { { 50, 0, -50 }, 0, { 1024, 1024 }, { 0, 0, 127, 255 } } },
    { { { -50, 0, -50 }, 0, { 0, 1024 }, { 0, 0, 127, 255 } } },
    { { { -50, 0, 50 }, 0, { 0, 0 }, { 0, 0, 127, 255 } } },
    { { { 50, 0, 50 }, 0, { 1024, 0 }, { 0, 0, 127, 255 } } }
};

Vtx mbMasuMapVtx[] = {
    { { { 50, 0, -50 }, 0, { 224, 224 }, { 0, 0, 127, 255 } } },
    { { { -50, 0, -50 }, 0, { 0, 224 }, { 0, 0, 127, 255 } } },
    { { { -50, 0, 50 }, 0, { 0, 0 }, { 0, 0, 127, 255 } } },
    { { { 50, 0, 50 }, 0, { 224, 0 }, { 0, 0, 127, 255 } } }
};

Gfx mbMasuInitDL[] = {
    gsSPSegment(0x00, 0x00000000),
    gsSPClipRatio(FRUSTRATIO_2),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA),
    gsSPSetGeometryMode(G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_AVERAGE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsSPEndDisplayList()
};

u8 mbMasuTypeBitTbl[10] = { 1, 2, 4, 8, 16, 1, 1, 1, 1, 1 };

// Load the picture of each space type from set 0 or set 1.
// Mario Party 3: MBMasuBmpCreate
void LoadSpaceTextures(s16 type) {
   int i;
   u32 *ptr;

   mbMasuBmpMode = type;
   switch (type) {
      case 0:
         ptr = mbMasuBmpFileTbl;
         break;
      case 1:
         ptr = mbMasuBmpMapFileTbl;
         break;
      default:
         ptr = mbMasuBmpIslandFileTbl;
         break;
   }

   for (i = 0; i < SPACE_TYPE_TOTAL; i++) {
      if (ptr[i] != 0) {
         mbMasuBmpTbl[i] = DataRead(ptr[i]);
      }
      else {
         mbMasuBmpTbl[i] = NULL;
      }
   }
}

/* HuMemMemoryFree mbMasuBmpTbl. */
// Free the space type pictures.
// Mario Party 2: MBMasuBmpKill
void FreeSpaceTextures(void) {
   s32 i;
   for (i = 0; i < SPACE_TYPE_TOTAL; i++) {
      if (mbMasuBmpTbl[i] != NULL) {
         DataClose(mbMasuBmpTbl[i]);
      }
      mbMasuBmpTbl[i] = NULL;
   }
}

/* Set board as 0? */
// Load the pictures of the spaces for a board.
void LoadInitialSpaceTextures(void) {
   LoadSpaceTextures(0);
   mbMasuFileData = NULL;
}

// Frees the space type pictures when the board closes.
// Mario Party 2: MBMasuClose
void FreeSpaceTexturesWrapper(void) {
   FreeSpaceTextures();
}

/* HuMemMemoryFree and then set mbMasuBmpTbl */
// Switch to another set of space pictures.
// Mario Party 2: MBMasuBmpChange
void ChangeSpaceTextures(s16 type) {
   FreeSpaceTextures();
   LoadSpaceTextures(type);
}

void HuMtxL2F(Matrix4f mf, void *m);
void Hu3DCamDisplayListSet(s16 index, Gfx** gfx);

/* Rendering */
// TODO: https://decomp.me/scratch/Ccp3B ~90%
void RenderSpaces(Gfx **gfx, void *camMtxs, u8 cameraNo) {
    Matrix4f mtx;
    BoardSpace *space;
    Vtx *vtx;
    f32 *scales;
    f32 scale;
    Matrix4f *out;
    s16 size;
    s32 i;
    s32 j;

    if (cameraNo == 0 && mbMasuDispF != 0) {
        gSPDisplayList((*gfx)++, mbMasuInitDL);
        Hu3DCamDisplayListSet(0, gfx);
        Hu3DCamScissorApply(0, gfx);
        switch (mbMasuBmpMode) {
            case 0:
                vtx = (Vtx *) OS_K0_TO_PHYSICAL(mbMasuVtx);
                scales = mbMasuScaleTbl;
                size = 32;
                break;
            case 1:
                vtx = (Vtx *) OS_K0_TO_PHYSICAL(mbMasuMapVtx);
                scales = mbMasuScaleTbl;
                size = 8;
                break;
            default:
                size = 32;
                vtx = (Vtx *) OS_K0_TO_PHYSICAL(mbMasuVtx);
                scales = mbMasuIslandScaleTbl;
                break;
        }
        for (i = 0; i < 10; i++) {
            if (mbMasuBmpTbl[i] != NULL) {
                scale = scales[i];
                gDPLoadTextureBlock((*gfx)++, (u8 *) mbMasuBmpTbl[i] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b, size, size, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                for (j = 0; j < spaceCnt; j++) {
                    space = BoardSpaceGet(j);
                    if (space->spaceType == i && (space->dispF & 1)) {
                        HuMtxL2F(mtx, (u8 *) camMtxs + 0x40);
                        MtxTranslate(mtx, space->coords.x, space->coords.y, space->coords.z);
                        MtxScale(mtx, scale * space->sx, 1.0f, scale * space->sz);
                        out = &((Matrix4f *) MTXBuf)[MTXBufNum++];
                        HuMtxF2L(mtx, out);
                        gSPMatrix((*gfx)++, OS_K0_TO_PHYSICAL(out), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                        gSPVertex((*gfx)++, vtx, 4, 0);
                        gSP2Triangles((*gfx)++, 0, 1, 2, 0, 0, 2, 3, 0);
                    }
                }
            }
        }
    }
}

/* Get pointer to space data section */
// Address of a part of the space file.
u8 *GetSpaceDataStream(u8 *data, s32 ofs) {
   u16* pDataOffset = (u16*) &data[ofs];
   return &data[*pDataOffset];
}

/* Load Board Related Data From File */
// Load the spaces and the chains of a board from a file.
s32 LoadBoardSpaces(s16 dir, s16 file) {
   //struct board_def *boarddef;
   u16* pDataStream;
   BoardSpace *pSpaceData;
   ChainData *pChainData;
   u8* chainOffsets;
   s16* chainValues;
   s32 i, j;

   mbMasuFileData = DataRead((dir << 16) | file);
   if (mbMasuFileData != NULL) {
      /* Reset special space event lists */
      mbMasuEventList2 = NULL;
      mbMasuEventList3 = NULL;
      mbMasuEventList4 = NULL;
      mbMasuEventList5 = NULL;
      pDataStream = (u16*) mbMasuFileData;
      spaceCnt = *pDataStream++;
      mbMasuLinkNum = *pDataStream++;
      mbMasuRandomLinkNum = *pDataStream++;

      /* Load space data */
      mbMasuData = (BoardSpace*) MallocTemp(spaceCnt * sizeof(BoardSpace));
      pDataStream = (u16*) GetSpaceDataStream(mbMasuFileData, 6);
      for (i = 0, pSpaceData = mbMasuData; i < spaceCnt; i++, pSpaceData++) {
         Vec3f *pos;
         pSpaceData->dispF = 1;
         pSpaceData->flags = *pDataStream++;
         pSpaceData->spaceType = *pDataStream++;
         pos = (Vec3f*) pDataStream;
         pSpaceData->coords.x = pos->x * 5.0f;
         pSpaceData->coords.y = pos->y * 5.0f;
         pSpaceData->coords.z = pos->z * 5.0f;
         pDataStream = (u16*) (++pos);
         pSpaceData->sx = 1.0f;
         pSpaceData->sy = 1.0f;
         pSpaceData->sz = 1.0f;
         pSpaceData->eventList = NULL;
      }

      /* Load chain data 1 */
      mbMasuLinkData = (ChainData*) MallocTemp(mbMasuLinkNum * sizeof(ChainData));
      chainOffsets = GetSpaceDataStream(mbMasuFileData, 8);
      for (i = 0, pChainData = mbMasuLinkData; i < mbMasuLinkNum; i++, pChainData++) {
         pDataStream = (u16*) GetSpaceDataStream(chainOffsets, i * 2);
         pChainData->len = *pDataStream;
         pDataStream++;

         pChainData->spaceIndices = (s16*)MallocTemp( (s16) pChainData->len * sizeof(s16));
         chainValues = pChainData->spaceIndices;
         for(j = 0; j < (s16) pChainData->len; j++) {
               *chainValues++ = *pDataStream++;
         }
      }

      /* Load chain data 2 */
      mbMasuRandomLinkData = (ChainData*) MallocTemp(mbMasuRandomLinkNum  * sizeof(ChainData));
      chainOffsets = GetSpaceDataStream(mbMasuFileData, 10);
      for (i = 0, pChainData = mbMasuRandomLinkData; i < mbMasuRandomLinkNum; i++, pChainData++) {
         pDataStream = (u16*) GetSpaceDataStream(chainOffsets, i * 2);
         pChainData->len = *pDataStream;
         pDataStream++;

         pChainData->spaceIndices = (s16*)MallocTemp( (s16)pChainData->len * sizeof(s16));
         chainValues = pChainData->spaceIndices;
         for(j = 0; j < (s16) pChainData->len; j++) {
               *chainValues++ = *pDataStream++;
         }
      }

      DataClose(mbMasuFileData);
      Hu3DLayerHookSet(1, RenderSpaces);
      mbMasuDispF = 1;
   }
   return 0;
}

/* HuMemMemoryFree board temps */
// Free the board's space and path data and remove the space draw hook.
// Mario Party 2: MBMasuKill
void FreeBoardSpaces(void) {
   s32 i;
   ChainData *chainData;

   if (mbMasuFileData != NULL) {
      mbMasuFileData = NULL;
      mbMasuDispF = 0;

      // HuMemMemoryFree space data
      FreeTemp(mbMasuData);

      // HuMemMemoryFree both chain data
      for (i = 0, chainData = mbMasuLinkData; i < mbMasuLinkNum; i++, chainData++) {
         FreeTemp(chainData->spaceIndices);
      }
      FreeTemp(mbMasuLinkData);

      for (i = 0, chainData = mbMasuRandomLinkData; i < mbMasuRandomLinkNum; i++, chainData++) {
         FreeTemp(chainData->spaceIndices);
      }
      FreeTemp(mbMasuRandomLinkData);

      Hu3DLayerHookSet(1, NULL);
   }
}

// The space with this number.
BoardSpace* BoardSpaceGet(s16 index) {
   return &mbMasuData[index];
}

// Space number at position spaceIdx of path linkIdx.
// Mario Party 2: MBMasuLinkMasuIdGet
s16 GetAbsSpaceIndexFromChainSpaceIndex(u16 chainIndex, u16 spaceIndex) {
   return mbMasuRandomLinkData[chainIndex].spaceIndices[spaceIndex];
}

// Number of spaces in path linkIdx.
// Mario Party 2: MBMasuLinkNumGet
s16 BoardGetChainLength(u16 chainIndex) {
   return mbMasuRandomLinkData[chainIndex].len;
}

// Position of a space within a path, or -1 if it is not on it.
// Mario Party 2: sMBMasuLinkIdxFind
s16 GetChainSpaceIndexFromAbsSpaceIndex(s16 absIndex, s32 chainIndex) {
   s32 i;
   for (i = 0; i < BoardGetChainLength(chainIndex); i++) {
      if (GetAbsSpaceIndexFromChainSpaceIndex(chainIndex, i) == absIndex) {
         return i;
      }
   }
   return SPACE_INDEX_INVALID;
}

// Pick a space of the wanted types in a chain, at random.
// Mario Party 2: MBMasuLinkRandomGet
s16 BoardGetRandomSpaceTypeInChain(u16 type, u16 chainIndex) {
   u8 randByte;
   s32 i;
   BoardSpace *space;
   s32 chainLen;

   chainLen = BoardGetChainLength(chainIndex);
   randByte = (rand8() % 30) + 1;

   i = 0;
   while (TRUE) {
      s16 absIndex = GetAbsSpaceIndexFromChainSpaceIndex(chainIndex, i);
      space = BoardSpaceGet(absIndex);

      // Get Nth space in chain of type
      if ((mbMasuTypeBitTbl[space->spaceType & 0xf] & type) != 0)
         if (--randByte == 0) {
            break;
      }
      // Wrap around
      if (++i >= chainLen) {
         i = 0;
      }
   }

   return i;
}

// Pick a random space of the wanted types.
s16 BoardGetRandomSpaceOfType(u16 type) {
   u8 randByte;
   s32 i;
   BoardSpace *space;

   randByte = rand8() % spaceCnt;

   i = 0;
   while (TRUE) {
      space = BoardSpaceGet(i);
      // Get Nth space that matches type
      if ((mbMasuTypeBitTbl[space->spaceType & 0xf] & type) != 0)
         if (--randByte == 0) {
            break;
      }
      // Wrap around
      if (++i >= spaceCnt) {
         i = 0;
      }
   }

   return i;
}

// Change a space's type.
// Mario Party 2: MBMasuTypeSet
void BoardSpaceTypeSet(s16 spaceIndex, u8 spaceType) {
   BoardSpace *space;

   space = BoardSpaceGet(spaceIndex);
   space->spaceType = spaceType;
}

/* Change spaces of old type to new type on a given chain */
// Unused in the game: change every space of one type in a path to another type.
// Mario Party 2: MBMasuLinkTypeReplace
void BoardSetSpaceTypeInChain(u16 chainIndex, u16 oldType, u8 newType) {
   s32 chainLen;
   s16 absIndex;
   BoardSpace *space;
   s32 i;

   chainLen = BoardGetChainLength(chainIndex);
   for (i = 0; i < chainLen; i++) {
      absIndex = GetAbsSpaceIndexFromChainSpaceIndex(chainIndex, i);
      space = BoardSpaceGet(absIndex);
      if (space->spaceType == oldType) {
         space->spaceType = newType;
      }
   }
}

/* Space process */
// Process that makes a space swell and shrink back when a player steps on it.
void BoardSpaceStepAnim(void) {
   Process *process;
   BoardSpace *space;
   f32 fval;

   process = HuPrcCurrentGet();
   space = BoardSpaceGet((s32)process->user_data);

   fval = 1.4f;
   if (mbMasuFileData != NULL) {
      do {
         HuPrcVSleep();
         fval -= 0.05f;
         if (fval <= 1.0f) {
            fval = 1.0f;
         }

         space->sx = fval;
         space->sz = fval;
      }
      while (!(fval <= 1.0f) && mbMasuFileData != NULL);
   }

   EndProcess(NULL);
}

/* Init Space Process. */
// Make a space swell briefly.
// Mario Party 2: MBMasuPopStart
void SetSpaceStepAnim(s16 spaceIndex) {
   Process *process;
   process = omAddPrcObj(BoardSpaceStepAnim, 0xEF00, 0, 0);
   process->user_data = (void *)(s32)spaceIndex;
}

/* Space process */
// Shrinks a space until it can't be seen, then ends.
// Mario Party 2: sMBMasuShrinkProc
void SpaceDisappearAnim(void) {
   Process *process;
   BoardSpace *space;
   f32 fval;

   process = HuPrcCurrentGet();
   space = BoardSpaceGet((s32)process->user_data);

   fval = 1.0f;
   if (mbMasuFileData != NULL) {
      do {
         HuPrcVSleep();
         fval -= 0.1f;
         if (fval <= 0.0f) {
            fval = 0.0f;
         }

         space->sx = fval;
         space->sz = fval;
      }
      while (!(fval <= 0.0f) && mbMasuFileData != NULL);
   }

    EndProcess(NULL);
}

/* Init Space Process. */
// Let a space shrink away.
void SetSpaceDisappearAnim(s16 spaceIndex) {
   Process *process;
   process = omAddPrcObj(SpaceDisappearAnim, 0xEF00, 0, 0);
   process->user_data = (void *)(s32)spaceIndex;
}

/* Space process */
// Lets a space grow to its normal size, then ends.
// Mario Party 2: sMBMasuGrowProc
void SpaceSpawnAnim(void) {
   Process *process;
   BoardSpace *space;
   f32 fval;

   process = HuPrcCurrentGet();
   space = BoardSpaceGet((s32)process->user_data);

   fval = 0.0f;
   if (mbMasuFileData != NULL) {
      do {
         HuPrcVSleep();

         fval += 0.1f;
         if (fval >= 1.0f) {
            fval = 1.0f;
         }

         space->sx = fval;
         space->sz = fval;
      } while (!(fval >= 1.0f) && mbMasuFileData != NULL);
   }

   EndProcess(NULL);
}

/* Init Space process. */
// Let a space appear.
void SetSpaceSpawnAnim(s16 spaceIndex) {
   Process *process;
   process = omAddPrcObj(SpaceSpawnAnim, 0xEF00, 0, 0);
   process->user_data = (void *)(s32)spaceIndex;
}

// Attach an event list to a space; numbers -2 to -5 set four board-wide lists instead.
// Mario Party 2: MBMasuEventSet
void SetSpaceEventList(s16 index, EventListEntry *eventList) {
   BoardSpace *space;

   /* Event index. */
   switch (index) {
   case EVENT_INDEX_NEWTURN:
      mbMasuEventList2 = eventList;
      return;
   case EVENT_INDEX_UNUSED:
      mbMasuEventList3 = eventList;
      return;
   case EVENT_INDEX_PLAYERTURN:
      mbMasuEventList4 = eventList;
      return;
   case EVENT_INDEX_PLAYERDICE:
      mbMasuEventList5 = eventList;
      return;
   }

   /* Default is event from space index. */
   space = BoardSpaceGet(index);
   space->eventList = eventList;
}

// Attach every entry of a board's event table, up to the entry with space -1.
// Mario Party 2: MBMasuEventTblAdd
void EventTableHydrate(EventTableEntry *table) {
   while (table->spaceIndex != -1) {
      SetSpaceEventList(table->spaceIndex, table->eventList);
      table++;
   }
}

// Run the events of the given kind attached to a space.
// Mario Party 3: MBDMasuEventCall
// Mario Party 2: MBMasuEventCall
s32 ExecuteEventForSpace(s16 index, s16 activationType) {
   EventListEntry *eventList;
   s16 currSpaceIndex;
   s32 ret;

   /* Event index. */
   switch (index) {
      case EVENT_INDEX_NEWTURN:
         eventList = mbMasuEventList2;
         break;
      case EVENT_INDEX_UNUSED:
         eventList = mbMasuEventList3;
         break;
      case EVENT_INDEX_PLAYERTURN:
         eventList = mbMasuEventList4;
         break;
      case EVENT_INDEX_PLAYERDICE:
         eventList = mbMasuEventList5;
         break;
      default:
         /* Default is event from space index. */
         eventList = BoardSpaceGet(index)->eventList;
         break;
   }

   ret = 0;
   currSpaceIndex = GetCurrentSpaceIndex();
   SetCurrentSpaceIndex(index);

   if (eventList != NULL) {
      while (eventList->activationType != 0) {
         if (eventList->activationType == activationType) {
            mbMasuEventResultCur = 0;

            switch (eventList->executionType) {
               case 1:
                  eventList->eventFunc();
                  break;
               case 2:
                  {
                     Process *currProcess = HuPrcCurrentGet();
                     Process *spaceProcess = omAddPrcObj(eventList->eventFunc, 0x4800, 0, 0);
                     HuPrcChildLink(currProcess, spaceProcess);
                     HuPrcChildWatch();
                  }
                  break;
            }

            ret = ret | mbMasuEventResultCur;
         }
         eventList++;
      }
   }
   SetCurrentSpaceIndex(currSpaceIndex);
   return ret;
}

/* Set space event global return flags. */
// Set the result of the events of this space: 1 stops the turn for another overlay.
void SetEventReturnFlag(s32 flags) {
   mbMasuEventResultCur = flags;
}

// Set the current space.
// Mario Party 2: MBMasuCurSet
void SetCurrentSpaceIndex(s16 spaceIndex) {
   GwSystem.curSpaceIndex = spaceIndex;
}

// The current space.
// Mario Party 2: MBMasuCurGet
s16 GetCurrentSpaceIndex(void) {
   return GwSystem.curSpaceIndex;
}

/* Pick random chance time space. */
// Pick a random Chance Time space.
s16 GetRandomChanceSpace(void) {
   return BoardGetRandomSpaceOfType(SPACE_TYPE_CHANCE);
}