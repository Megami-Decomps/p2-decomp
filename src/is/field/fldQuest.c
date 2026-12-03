#include "common.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

static inline s32 fldQuestReadWord(const fldQuestFileWord_t *word)
{
    const u8 *b = word->bytes;
    return b[0] | ((u32)b[1] << 8) | ((u32)b[2] << 16) | ((u32)b[3] << 24);
}
static inline u32 fldQuestReadChunkKind(const fldParseQuestChunksWork_t *chunk)
{
    return chunk->kind[0] | (chunk->kind[1] << 8);
}
static inline s32 fldQuestReadChunkSize(const fldParseQuestChunksWork_t *chunk)
{
    return chunk->size[0] | ((u32)chunk->size[1] << 8) | ((u32)chunk->size[2] << 16) | ((u32)chunk->size[3] << 24);
}
static inline s32 *fldQuestCommandArgs(fldQuestFileHdr_t *pack, const fldQuestFileCmd_t *cmd)
{
    return (s32 *)((u8 *)pack + fldQuestReadWord(&cmd->argumentOffset));
}
static inline fldQuestFileCmd_t *fldQuestFindCommand(fldQuestFileCmd_t *cmd, s32 opcode)
{
    while (fldQuestReadWord(&cmd->opcode) != opcode)
        cmd++;
    return cmd;
}
static inline s32 fldQuestSpecialChunk(s32 id)
{
    return (u32)(id - 0x19A) < 2;
}
static inline void fldQuestEmitStandard(const fldSetupQuestPackLocal_t *commands, fldQuestDataBuf_t *work)
{
    s32 i;
    for (i = 0; i < 3; i++, commands++) {
        fldSetupQuestPackUpdate(commands->value, work->firstCommand, 2, 0, 0, 0, 0);
        work->firstCommand = 0;
    }
}

INCLUDE_ASM(fldParseQuestChunks);
INCLUDE_ASM(fldRestoreReturnLocation);

void mapRequestReload()
{
  fldLocation.evtMesArg = 1;
}

INCLUDE_ASM(fldSetupQuestPackUpdate);

u16 fldGetReturnMapFloor(void)
{
    return fldReturnMapFloor[0];
}

btlEcmWorkScrBuf_t *fldGetQuestPack(void)
{
    return utlZallocWork;
}

INCLUDE_ASM(fldGetQuestPackSet);
INCLUDE_ASM(fldCheckQuestReturn);

fldGetQuestDataWork_t *fldGetQuestData(void)
{
    return &utlDataWork;
}

s32 fldGetQuestId(void)
{
    return fldQuestId;
}

INCLUDE_ASM(fldStoreReturnPos);
INCLUDE_ASM(fldGetQuestChunkMapFloorCalc);

s32 *fldGetQuestChunkMapFloor(void)
{
    return &fldQuestChunkMapFloor;
}

INCLUDE_ASM(fldFindQuestChunkValue);

s32 qstGetBgmId(void)
{
    return qstBgmId;
}

INCLUDE_ASM(fldCheckQuestBattleChunk);
INCLUDE_ASM(fldFreeStartEvent);
INCLUDE_ASM(fldFreeStartEventProc);
INCLUDE_ASM(fldSetupQuestPackBuild);
INCLUDE_ASM(fldLoadQuest);

#ifdef NON_MATCHING
/* branch scheduling, register allocation and split work-area relocations (1854 words differ; size 1872 vs 1861) */
void fldSetupQuestPack(void)
{
    fldQuestFileHdr_t *pack;
    u8 *packData;
    fldQuestFileProc_t *proc;
    fldQuestFileCmd_t *cmd;
    fldQuestFileCmd_t *commands;
    fldQuestDataBuf_t *work;
    s32 commandOffset, dataOffset, textOffset;
    s32 oldSize, newSize;
    s32 i;
    s32 procIndex;
    s32 *offset;
    s32 *args;
    s32 reloadingSpecial;
    s32 addedSpecial;
    s32 processed;

    packData = fldDataBuf.packData;
    fldDataBuf.packLoaded = 0;
    memcpy(packData, fldPackHdrTable, sizeof(fldPackHdrTable));

    pack = fldDataBuf.pack;
    commandOffset = fldQuestReadWord(&pack->commandOffset);
    dataOffset = fldQuestReadWord(&pack->dataOffset);
    textOffset = fldQuestReadWord(&pack->textOffset);
    proc = (fldQuestFileProc_t *)(pack + 1);
    fldSetupQuestPackFlagC[1] = 0;
    fldSetupQuestPackFlagD[1] = 0;
    fldSetupQuestPackFlagC[0] = 0;
    fldSetupQuestPackFlagD[0] = 0;
    memset(&fldDataBuf.sizes, 0, sizeof(fldDataBuf.sizes));

    fldDataBuf.sizes.procCount = (commandOffset - (s32)sizeof(*pack)) / (s32)sizeof(*proc);
    for (i = 0, offset = fldDataBuf.sizes.commandIndices; i < fldDataBuf.sizes.procCount; i++, offset++, proc++)
        *offset = fldQuestReadWord(&proc->commandIndex);

    oldSize = fldDataBuf.sizes.commandIndices[1] * sizeof(*cmd);
    fldDataBuf.sizes.baseCmdSize = oldSize;
    memcpy(fldDataBuf.commands, (u8 *)fldDataBuf.pack + commandOffset, oldSize);
    cmd = (fldQuestFileCmd_t *)((u8 *)fldDataBuf.pack + commandOffset) + fldDataBuf.sizes.commandIndices[1];
    oldSize = fldQuestReadWord(&cmd->argumentOffset) - dataOffset;
    fldDataBuf.sizes.baseDataSize = oldSize;
    memcpy(fldDataBuf.data, (u8 *)fldDataBuf.pack + dataOffset, oldSize);
    oldSize = sizeof(fldPackHdrTable) - textOffset;
    fldDataBuf.sizes.baseTextSize = oldSize;
    memcpy(fldDataBuf.text, (u8 *)fldDataBuf.pack + textOffset, oldSize);

    reloadingSpecial = 0;
    if (fldLocation.field_23c0 == 1) {
        if ((u32)(fldDataBuf.mode - 1) < 2)
            reloadingSpecial = 1;
        fldDataBuf.mode = 0;
        if (fldGetQuestChunkKind() == 0x1013)
            fldLocation.field_23e0 = 1;
        else
            fldLocation.field_23e0 = 0;
    } else {
        fldParseQuestChunksWork_t *chunk = fldDataBuf.chunk;
        s16 kind;

        fldLocation.field_23d8 = 0;
        fldLocation.field_23e0 = 0;
        fldLocation.field_23f0 = 0;
        kind = fldQuestReadChunkKind(chunk);
        if (kind == 0x100E)
            fldSetQuestChunkValue(fldQuestReadChunkSize(chunk));
        if ((u16)kind == 0x1010) {
            fldLocation.field_23d8 = 1;
            fldLocation.field_23dc = fldQuestReadChunkSize(chunk);
        } else {
            kind = fldQuestReadChunkKind(chunk);
            if (kind == 0x100E)
                fldSetQuestChunkValue(fldQuestReadChunkSize(chunk));
            if ((u16)kind == 0x1013)
                fldLocation.field_23e0 = 1;
        }
    }

    fldDataBuf.firstCommand = 1;
    fldQuestPackFlag = 0;
    if (fldDataBuf.mode == 0 || (fldDataBuf.mode == 3 && fldDataBuf.specialMapFloor == fldDataBuf.mapFloor)) {
        if (fldLocation.field_23d8 != 0) {
            fldSetupQuestPackUpdate(0x8E, 1, 0, fldLocation.field_23dc, 0, 0, 0);
            fldDataBuf.firstCommand = 0;
            fldSetupQuestPackUpdate(0x12, 0, 0, 0, 0, 0, 0);
            fldDataBuf.firstCommand = 0;
            fldSetupQuestPackUpdate(0x8F, 0, 0, fldLocation.field_23dc, 0, 0, 0);
            fldDataBuf.firstCommand = 0;
            fldQuestPackFlag = 1;
            fldSetupQuestPackUpdate(0x90, 0, 0, fldLocation.field_23dc, 0, 0, 0);
            fldLocation.field_23d8 = 1;
            fldDataBuf.eventId = fldLocation.field_23dc;
            fldQuestPackFlag = 0;
            fldDataBuf.firstCommand = 0;
            fldDataBuf.eventLoaded = 1;
        } else if (fldLocation.field_23e0 != 0) {
            fldSetupQuestPackUpdate(0xEF, 1, 0, 0, 0, 0, 0);
            fldDataBuf.firstCommand = 0;
        }
        if (reloadingSpecial) {
            fldSetupQuestPackUpdate(0x43, fldDataBuf.firstCommand, 2, 0, 0, 0, 0);
            fldDataBuf.firstCommand = 0;
            fldSetupQuestPackUpdate(0x3F, 0, 2, fldDataBuf.specialChunkSource, 0, 0, 0);
            fldDataBuf.firstCommand = 0;
            if (fldQuestSpecialChunk(fldDataBuf.specialChunkId)) {
                fldSetupQuestPackUpdate(0x79, 0, 0, 0, 0, 0, 0);
                fldDataBuf.firstCommand = 0;
            }
        }
        fldSetupQuestPackUpdate(0x95, fldDataBuf.firstCommand, 0, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        fldSetupQuestPackUpdate(0x95, 0, 0, 1, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        fldSetupQuestPackBuild();
        fldSetupQuestPackUpdate(0xE, fldDataBuf.firstCommand, 0, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
    } else {
        fldSetupQuestPackUpdate(0x95, 1, 0, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        fldSetupQuestPackUpdate(0x95, 0, 0, 1, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        fldSetupQuestPackUpdate(0x44, 0, 0, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        fldSetupQuestPackUpdate(0xE, 0, 0, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
    }

    fldDataBuf.sizes.commandIndices[1] += fldDataBuf.sizes.addedCmdSize / (s32)sizeof(*cmd);
    for (i = 0, offset = &fldDataBuf.sizes.commandIndices[1]; i < 32; i++, offset++) {
        oldSize = fldDataBuf.sizes.addedCmdSize;
        if (i < fldDataBuf.objectCount) {
            work = lit_InitSetupQuestPack_08c13440;
            if (fldDataBuf.objects[i].valueE == fldDataBuf.mapFloor) {
                const fldSetupQuestPackLocal_t *init = fldSetupQuestPackInitD;
                s32 j;
                for (j = 0; j < 9; j++, init++) {
                    fldSetupQuestPackUpdate(init->value, work->firstCommand, 2, 0, 0, 0, 0);
                    work->firstCommand = 0;
                    if (j == 5) {
                        fldSetupQuestPackUpdate(0x79, 0, 0, 0, 0, 0, 0);
                        work->firstCommand = 0;
                    }
                }
            } else {
                fldQuestEmitStandard(fldSetupQuestPackInitC, work);
            }
        } else {
            work = lit_InitSetupQuestPack_08c13440;
            fldQuestEmitStandard(fldSetupQuestPackInitC, work);
        }
        newSize = lit_InitSetupQuestPack_08c13440->sizes.addedCmdSize;
        offset[1] = offset[0] + (newSize - oldSize) / (s32)sizeof(*cmd);
    }
    work = lit_InitSetupQuestPack_08c13440;
    if ((u32)(work->mode - 1) < 2 && work->specialMapFloor == work->mapFloor) {
        fldSetupQuestPackUpdate(0x43, work->firstCommand, 2, 0, 0, 0, 0);
        work->firstCommand = 0;
        fldSetupQuestPackUpdate(0x3F, 0, 2, work->specialChunkSource, 0, 0, 0);
        work->firstCommand = 0;
        if (fldQuestSpecialChunk(work->specialChunkId)) {
            fldSetupQuestPackUpdate(0x79, 0, 0, 0, 0, 0, 0);
            work->firstCommand = 0;
        }
        fldSetupQuestPackBuild();
        fldSetupQuestPackUpdate(0x48, fldDataBuf.firstCommand, 2, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        fldSetupQuestPackUpdate(0xE, 0, 0, 0, 0, 0, 0);
        fldDataBuf.firstCommand = 0;
        addedSpecial = 1;
    } else {
        fldQuestEmitStandard(fldSetupQuestPackInitC, &fldDataBuf);
        addedSpecial = 0;
    }
    fldDataBuf.sizes.commandIndices[34] = fldDataBuf.sizes.commandIndices[33] +
        (fldDataBuf.sizes.addedCmdSize - newSize) / (s32)sizeof(*cmd);
    for (i = 33, offset = &fldDataBuf.sizes.commandIndices[34]; i < 37; i++, offset++) {
        const fldSetupQuestPackLocal_t *init = fldSetupQuestPackInitC;
        s32 j = 3;
        oldSize = fldDataBuf.sizes.addedCmdSize;
        do {
            j--;
            fldSetupQuestPackUpdate(init->value, fldDataBuf.firstCommand, 2, 0, 0, 0, 0);
            init++;
            fldDataBuf.firstCommand = 0;
        } while (j != 0);
        offset[1] = offset[0] + (fldDataBuf.sizes.addedCmdSize - oldSize) / (s32)sizeof(*cmd);
    }

    oldSize = fldDataBuf.sizes.baseCmdSize + fldDataBuf.sizes.addedCmdSize;
    pack = fldDataBuf.pack;
    cmd = fldDataBuf.commands;
    for (i = 0; i < oldSize / (s32)sizeof(*cmd); i++, cmd++)
        cmd->argumentOffset.word += oldSize - (dataOffset - commandOffset);
    memcpy((u8 *)fldDataBuf.pack + commandOffset, fldDataBuf.commands, fldDataBuf.sizes.baseCmdSize + fldDataBuf.sizes.addedCmdSize);
    dataOffset = commandOffset + fldDataBuf.sizes.baseCmdSize + fldDataBuf.sizes.addedCmdSize;
    pack->dataOffset.word = dataOffset;
    memcpy((u8 *)fldDataBuf.pack + dataOffset, fldDataBuf.data, fldDataBuf.sizes.baseDataSize + fldDataBuf.sizes.addedDataSize);
    textOffset = commandOffset + fldDataBuf.sizes.baseCmdSize + fldDataBuf.sizes.addedCmdSize + fldDataBuf.sizes.baseDataSize + fldDataBuf.sizes.addedDataSize;
    pack->textOffset.word = textOffset;
    memcpy((u8 *)fldDataBuf.pack + textOffset, fldDataBuf.text, fldDataBuf.sizes.baseTextSize + fldDataBuf.sizes.addedTextSize);

    proc = (fldQuestFileProc_t *)(fldDataBuf.pack + 1);
    for (i = 0, offset = fldDataBuf.sizes.commandIndices; i < fldDataBuf.sizes.procCount; i++, offset++, proc++)
        proc->commandIndex.word = *offset;
    commands = (fldQuestFileCmd_t *)((u8 *)fldDataBuf.pack + commandOffset);
    if (fldLocation.fldQuestLoaded == 0) {
        cmd = fldQuestFindCommand(commands, 0x2C);
        args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
        args[0] = fldDataBuf.returnChunk;
        args[2] = 0;
        args[1] = fldDataBuf.returnX;
        args[3] = fldDataBuf.unk3C;
        cmd = fldQuestFindCommand(commands, 0x41);
        *fldQuestCommandArgs(fldDataBuf.pack, cmd) = fldDataBuf.returnChunk;
        fldLocation.fldQuestLoaded = 1;
    } else if (fldLocation.field_23c0 == 1) {
        cmd = fldQuestFindCommand(commands, 0x2C);
        args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
        args[0] = fldLocation.field_23d0;
        args[2] = 0;
        args[1] = fldLocation.field_23c8;
        args[3] = fldLocation.field_23cc;
        cmd = fldQuestFindCommand(commands, 0x41);
        *fldQuestCommandArgs(fldDataBuf.pack, cmd) = fldLocation.field_23d0;
        fldLocation.field_23c0 = 0;
    }

    cmd = commands;
    procIndex = 0;
    i = 0;
    processed = 0;
    while (i < fldDataBuf.objectCount) {
        fldQuestObjRec_t *obj;
        fldQuestFileCmd_t *scan;
        while (fldQuestReadWord(&cmd->opcode) != 0x30)
            cmd++;
        if (processed < 2) {
            cmd++;
            processed++;
            continue;
        }
        obj = &fldDataBuf.objects[i];
        i++;
        if (obj->valueE != fldDataBuf.mapFloor) {
            cmd++;
            continue;
        }
        *fldQuestCommandArgs(fldDataBuf.pack, cmd) = obj->valueB;
        cmd = fldQuestReadWord(&cmd[1].opcode) == 0x12 ? cmd + 2 : cmd + 1;
        if (fldQuestReadWord(&cmd->opcode) == 0x31) {
            args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
            args[0] = obj->value;
            args[1] = obj->valueB;
            args[3] = 0;
            args[2] = obj->valueG & 0x7FFFFFFF;
            args[6] = 0;
            args[5] = obj->valueF;
            args[4] = obj->valueH & 0x7FFFFFFF;
            cmd++;
        }
        if (fldQuestReadWord(&cmd->opcode) == 0x49) {
            args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
            args[1] = obj->valueF;
            args[0] = obj->value;
            cmd++;
        }
        if (fldQuestReadWord(&cmd->opcode) == 0x46) {
            args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
            args[0] = obj->value;
            args[2] = 0xFF;
            procIndex = args[1];
            args[3] = obj->valueD;
            cmd++;
        }
        pack = fldDataBuf.pack;
        scan = (fldQuestFileCmd_t *)((u8 *)pack + fldQuestReadWord(&pack->commandOffset)) + fldDataBuf.sizes.commandIndices[procIndex];
        textOffset = fldQuestReadWord(&pack->textOffset);
        for (;;) {
            s32 opcode = fldQuestReadWord(&scan->opcode);
            if (opcode == 0xE)
                break;
            switch (opcode) {
            case 0x3F:
            case 0x48:
                *fldQuestCommandArgs(pack, scan) = fldDataBuf.objects[procIndex - 1].value;
                break;
            case 0x79:
                *fldQuestCommandArgs(pack, scan) = (u16)(fldDataBuf.objects[procIndex - 1].valueB - 0x19A) < 2;
                break;
            case 0x13: {
                fldQuestObjRec_t *scriptObj = &fldDataBuf.objects[procIndex - 1];
                s32 length = scriptObj->valueI / (s32)sizeof(s16);
                s16 *out = (s16 *)((u8 *)fldDataBuf.pack + textOffset + fldDataBuf.sizes.addedTextSize);
                const s16 *in = scriptObj->script;
                s32 j;
                if (scriptObj->valueC != 1) {
                    for (j = 0; j < length; j++) {
                        if (j == 0) {
                            *out++ = -0xD5;
                            scriptObj->valueI += sizeof(s16);
                            fldDataBuf.sizes.addedTextSize += sizeof(s16);
                        }
                        *out++ = *in++;
                        fldDataBuf.sizes.addedTextSize += sizeof(s16);
                    }
                } else if (length > 0) {
                    s32 end = fldDataBuf.sizes.addedTextSize;
                    for (j = 0; j < length; j++) {
                        *out++ = *in++;
                        end += sizeof(s16);
                    }
                    fldDataBuf.sizes.addedTextSize = end;
                }
                *fldQuestCommandArgs(pack, scan) = fldDataBuf.sizes.addedTextSize;
                break;
            }
            }
            scan++;
        }
        processed++;
    }

    if (addedSpecial == 1 || reloadingSpecial == 1) {
        cmd = commands;
        for (i = 0; i < 34; i++) {
            cmd = fldQuestFindCommand(cmd, 0x30);
            if (i != 33)
                cmd++;
        }
        *fldQuestCommandArgs(fldDataBuf.pack, cmd) = fldDataBuf.specialChunkId;
        cmd = fldQuestReadWord(&cmd[1].opcode) == 0x12 ? cmd + 2 : cmd + 1;
        if (fldQuestReadWord(&cmd->opcode) == 0x31) {
            args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
            args[0] = fldDataBuf.specialChunkSource;
            args[1] = fldDataBuf.specialChunkId;
            args[3] = 0;
            args[2] = fldDataBuf.specialArgA & 0x7FFFFFFF;
            args[4] = fldDataBuf.specialArgB & 0x7FFFFFFF;
            args[6] = 0;
            args[5] = fldDataBuf.specialCmdParameter;
            cmd++;
        }
        if (fldQuestReadWord(&cmd->opcode) == 0x49) {
            args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
            args[0] = fldDataBuf.specialChunkSource;
            args[1] = fldDataBuf.specialCmdParameter;
            cmd++;
        }
        if (fldQuestReadWord(&cmd->opcode) == 0x46) {
            args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
            args[0] = fldDataBuf.specialChunkSource;
            args[2] = 0xFF;
            args[3] = fldDataBuf.mode == 1 ? 4 : 1;
        }
    }

    if (fldDataBuf.mode == 0 || (fldDataBuf.mode == 3 && fldDataBuf.specialMapFloor == fldDataBuf.mapFloor)) {
        cmd = commands;
        i = 0;
        processed = 0;
        while (i < fldDataBuf.chunkCount) {
            fldQuestChunkTable_t *chunk;
            cmd = fldQuestFindCommand(cmd, 0x30);
            if (processed < 35) {
                cmd++;
                processed++;
                continue;
            }
            chunk = &fldDataBuf.chunks[i++];
            *fldQuestCommandArgs(fldDataBuf.pack, cmd) = chunk->chunkId;
            cmd = fldQuestReadWord(&cmd[1].opcode) == 0x12 ? cmd + 2 : cmd + 1;
            if (fldQuestReadWord(&cmd->opcode) == 0x31) {
                args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
                args[0] = chunk->value + 0x10;
                args[1] = chunk->chunkId;
                args[3] = 0;
                args[2] = chunk->valueB & 0x7FFFFFFF;
                args[6] = 0;
                args[4] = chunk->valueC & 0x7FFFFFFF;
                args[5] = chunk->cmdParameter;
                cmd++;
            }
            if (fldQuestReadWord(&cmd->opcode) == 0x49) {
                args = fldQuestCommandArgs(fldDataBuf.pack, cmd);
                args[1] = chunk->cmdParameter;
                args[0] = chunk->value + 0x10;
                cmd++;
            }
            processed++;
        }
    }
}
#else
INCLUDE_ASM(fldSetupQuestPack);
#endif

INCLUDE_ASM(sysReturnToField);
INCLUDE_ASM(fldSetReturnLocation);
INCLUDE_ASM(fldStartQuest);
INCLUDE_ASM(fldInitQuest);
INCLUDE_ASM(fldReloadQuest);
