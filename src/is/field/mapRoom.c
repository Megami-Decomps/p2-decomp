#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcBufu.h"
#include "effect/efcCursedName.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/evtModel.h"
#include "event/evtModelList.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldBg.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "lib/sceGum/sceGumLoadContext.h"
#include "lib/sceGum/sceGumScale.h"
#include "lib/sceVfpu/sceVfpu.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"
#include "lib/sceGu/sceGuSetCallback2.h"

static inline s32 casHelpArrowPhase(s32 timer)
{
    if (timer == 1 || timer == 3) {
        return 0;
    }
    return timer == 2 ? -1 : 1;
}

static inline s32 mapRotationMagnitude(s32 angle)
{
    return angle > -angle ? angle : -angle;
}

static inline __attribute__((always_inline)) void mapDrawModelUpdateNode(mapDrawModelWorkB_t *model, s32 *scale)
{
    PushMatrix();
    scale[0] = model->scaleX;
    scale[1] = model->scaleY;
    scale[2] = model->scaleZ;
    model->node->m = mapDrawModelValueD;
    scale[3] = 0;
    gteLoadRotMatrixZYX(&model->rotation.vx, &model->node->m);
    ScaleMatrixL(model->node->m.m[0], scale);
    TransMatrix(&model->node->m, &model->translation);
    model->node->dirty = 0;
    PopMatrix();
}
static inline __attribute__((always_inline)) void mapDrawModelTranslate(ScePspFVector3 *translation, s32 x, s32 y, s32 z)
{
    f32 dx = x;
    f32 dy = -y;
    f32 dz = -z;

    translation->x = dx * 0.01;
    translation->y = dy * 0.01;
    translation->z = dz * 0.01;
    sceGumTranslate(translation);
}
static inline __attribute__((always_inline)) void mapDrawModelScale(mapDrawModelWorkB_t *model, ScePspFVector3 *scale)
{
    scale->x = model->scaleX;
    scale->y = model->scaleY;
    scale->z = model->scaleZ;
    if (scale->x != 0.0f)
        scale->x *= 0.000244140625f;
    if (scale->y != 0.0f)
        scale->y *= 0.000244140625f;
    if (scale->z != 0.0f)
        scale->z *= 0.000244140625f;
    sceGumScale(scale);
}

static inline s32 casHelpRaise(s32 *value, s32 step, s32 limit)
{
    if (*value < limit) {
        *value += step;
        if (*value > limit) {
            *value = limit;
        }
        return 1;
    }
    *value = limit;
    return 0;
}

static inline s32 casHelpLower(s32 *value, s32 step, s32 limit)
{
    if (*value > limit) {
        *value -= step;
        if (*value < limit) {
            *value = limit;
        }
        return 1;
    }
    *value = limit;
    return 0;
}

static inline __attribute__((always_inline)) void casHelpStepAxis(f32 *pos, const f32 *target, const f32 *speed, s32 *moving)
{
    if (*pos < *target) {
        *moving = 1;
        *pos += *speed;
        if (*target < *pos) {
            *pos = *target;
        }
    }
    if (*target < *pos) {
        *moving = 1;
        *pos -= *speed;
        if (*pos < *target) {
            *pos = *target;
        }
    }
}

static inline __attribute__((always_inline)) s32 casHelpStepTabs(casHelpWork_t *help)
{
    casHelpInitTable_t *tab = help->initTable;
    s32 moving = 0;
    s32 i;

    for (i = 0; i < help->count; i++, tab++) {
        if (!tab->delay) {
            casHelpStepAxis(&tab->posX, &tab->targetX, &tab->speed, &moving);
            casHelpStepAxis(&tab->x, &tab->targetY, &tab->speed, &moving);
        } else {
            tab->delay--;
            moving = 1;
        }
    }
    return moving;
}

static inline __attribute__((always_inline)) s32 casHelpStepPanel(casHelpWork_t *help)
{
    s32 moving = 0;

    if (help->panelDelay != 0) {
        help->panelDelay--;
        return 1;
    }
    casHelpStepAxis(&help->panelX, &help->panelTargetX, &help->panelSpeed, &moving);
    casHelpStepAxis(&help->panelY, &help->panelTargetY, &help->panelSpeed, &moving);
    return moving;
}

static inline void casHelpAimTabs(casHelpWork_t *help, s32 show)
{
    casHelpInitTable_t *tab = help->initTable;
    s32 i;

    for (i = 0; i < help->count; i++, tab++) {
        tab->delay = show ? i : help->count - i - 1;
        tab->targetX = show ? 40.0f : -255.0f;
        tab->speed = 15.0f;
    }
}

static inline s32 casHelpPageCount(char **pages)
{
    s32 count;

    for (count = 0; count != 16; count++, pages++) {
        if (*pages == NULL) {
            break;
        }
    }
    return count;
}

static inline s32 casSlotMoveBet(s32 amount)
{
    pkrCoinCounter_t *coins = casCoinWork->entries;
    s32 bet = coins[1].value + amount;
    s32 balance = coins[0].value - amount;

    coins[1].shown = bet;
    coins[1].remain = 0;
    coins[0].shown = balance;
    coins[0].remain = 0;
    coins[1].value = bet;
    coins[0].value = balance;
    return bet;
}

static inline void casSlotAnimatePayout(s32 amount, s32 maxFrames)
{
    pkrCoinCounter_t *win = &casCoinWork->entries[2];
    s32 value = win->value + amount;

    win->value = value;
    if (maxFrames > 0) {
        s32 diff = value - win->shown;
        s32 frames;
        if (diff > 0) {
            win->direction = 1;
        } else {
            diff = -diff;
            win->direction = -1;
        }
        frames = diff * 4;
        frames = frames < maxFrames ? frames : maxFrames;
        win->frames = frames;
        win->accum = 0;
        win->diff = diff;
        win->remain = frames;
    } else {
        win->shown = value;
        win->remain = 0;
    }
}

static inline void casSlotReelStopSound(const casSlotMainPtrM_t *result)
{
    if (result->symbol != 0) {
        sndPlayCasinoSe(0x5203);
    } else {
        casSlotMainPtrO_t *lights;
        s32 index;
        sndPlayCasinoSe(0x5204);
        lights = casSlotMainPtrO;
        index = lights->state;
        if (index < 9) {
            if (index >= 0) {
                lights->lamps[index].frames = 30;
            }
            lights->lamps[index + 1].frames = 100;
            lights->state = index + 1;
        }
    }
}

INCLUDE_DATA_CST4();
INCLUDE_DATA(D_08C155E4);
INCLUDE_DATA(lit_SBGM009A_08c155ec);
INCLUDE_DATA(lit_SBGM010A_08c155f8);
INCLUDE_DATA(lit_SBGM011A_08c15604);
INCLUDE_DATA(lit_SBGM012A_08c15610);
INCLUDE_DATA(lit_SBGM013A_08c1561c);
INCLUDE_DATA(lit_SBGM014A_08c15628);
INCLUDE_DATA(lit_SBGM015A_08c15634);
INCLUDE_DATA(lit_SBGM020A_08c15640);
INCLUDE_DATA(lit_SBGM021A_08c1564c);
INCLUDE_DATA(lit_SBGM022A_08c15658);
INCLUDE_DATA(lit_SBGM023A_08c15664);
INCLUDE_DATA(lit_SBGM024A_08c15670);
INCLUDE_DATA(lit_SBGM025A_08c1567c);
INCLUDE_DATA(lit_SBGM026A_08c15688);
INCLUDE_DATA(lit_SBGM027A_08c15694);
INCLUDE_DATA(lit_SBGM028A_08c156a0);
INCLUDE_DATA(lit_SBGM029A_08c156ac);
INCLUDE_DATA(lit_SBGM030A_08c156b8);
INCLUDE_DATA(lit_SBGM031A_08c156c4);
INCLUDE_DATA(lit_SBGM032A_08c156d0);
INCLUDE_DATA(lit_SBGM033A_08c156dc);
INCLUDE_DATA(lit_SBGM034A_08c156e8);
INCLUDE_DATA(lit_SBGM035A_08c156f4);
INCLUDE_DATA(lit_SBGM036A_08c15700);
INCLUDE_DATA(lit_SBGM037A_08c1570c);
INCLUDE_DATA(lit_SBGM038A_08c15718);
INCLUDE_DATA(lit_SBGM039A_08c15724);
INCLUDE_DATA(lit_SBGM040A_08c15730);
INCLUDE_DATA(lit_SBGM041A_08c1573c);
INCLUDE_DATA(lit_SBGM042A_08c15748);
INCLUDE_DATA(lit_SBGM043A_08c15754);
INCLUDE_DATA(lit_SBGM044A_08c15760);
INCLUDE_DATA(lit_SBGM045A_08c1576c);
INCLUDE_DATA(lit_SBGM050A_08c15778);
INCLUDE_DATA(lit_SBGM051A_08c15784);
INCLUDE_DATA(lit_SBGM052A_08c15790);
INCLUDE_DATA(lit_SBGM053A_08c1579c);
INCLUDE_DATA(lit_SBGM054A_08c157a8);
INCLUDE_DATA(lit_SBGM055A_08c157b4);
INCLUDE_DATA(lit_SBGM056A_08c157c0);
INCLUDE_DATA(lit_SBGM057A_08c157cc);
INCLUDE_DATA(lit_SBGM058A_08c157d8);
INCLUDE_DATA(lit_SBGM059A_08c157e4);
INCLUDE_DATA(lit_SBGM060A_08c157f0);
INCLUDE_DATA(lit_SBGM061A_08c157fc);
INCLUDE_DATA(lit_SBGM062A_08c15808);
INCLUDE_DATA(lit_SBGM063A_08c15814);
INCLUDE_DATA(lit_SBGM064A_08c15820);
INCLUDE_DATA(lit_SBGM065A_08c1582c);
INCLUDE_DATA(lit_SBGM066A_08c15838);
INCLUDE_DATA(lit_SBGM067A_08c15844);
INCLUDE_DATA(lit_SBGM068A_08c15850);
INCLUDE_DATA(lit_SBGM069A_08c1585c);
INCLUDE_DATA(lit_SBGM070A_08c15868);
INCLUDE_DATA(lit_SBGM071A_08c15874);
INCLUDE_DATA(lit_SBGM072A_08c15880);
INCLUDE_DATA(lit_SBGM073A_08c1588c);
INCLUDE_DATA(lit_SBGM074A_08c15898);
INCLUDE_DATA(lit_SBGM075A_08c158a4);
INCLUDE_DATA(lit_SBGM076A_08c158b0);
INCLUDE_DATA(lit_SBGM077A_08c158bc);
INCLUDE_DATA(lit_SBGM078A_08c158c8);
INCLUDE_DATA(lit_SBGM079A_08c158d4);
INCLUDE_DATA(lit_SBGM080A_08c158e0);
INCLUDE_DATA(lit_SBGM081A_08c158ec);
INCLUDE_DATA(lit_SBGM082A_08c158f8);
INCLUDE_DATA(lit_SBGM083A_08c15904);
INCLUDE_DATA(lit_SBGM085A_08c15910);
INCLUDE_DATA(lit_SBGM086A_08c1591c);
INCLUDE_DATA(lit_SBGM087A_08c15928);
INCLUDE_DATA(lit_SBGM088A_08c15934);
INCLUDE_DATA(lit_SBGM089A_08c15940);
INCLUDE_DATA(lit_SBGM090A_08c1594c);
INCLUDE_DATA(lit_SBGM091A_08c15958);
INCLUDE_DATA(lit_SBGM092A_08c15964);
INCLUDE_DATA(lit_SBGM093A_08c15970);
INCLUDE_DATA(lit_SBGM094A_08c1597c);
INCLUDE_DATA(lit_SBGM095A_08c15988);
INCLUDE_DATA(lit_SBGM096A_08c15994);
INCLUDE_DATA(lit_SBGM097A_08c159a0);
INCLUDE_DATA(lit_SBGM098A_08c159ac);
INCLUDE_DATA(lit_SBGM099A_08c159b8);
INCLUDE_DATA(lit_SBGM100A_08c159c4);
INCLUDE_DATA(lit_SBGM101A_08c159d0);
INCLUDE_DATA(lit_SBGM102A_08c159dc);
INCLUDE_DATA(lit_SBGM103A_08c159e8);
INCLUDE_DATA(lit_SBGM104A_08c159f4);
INCLUDE_DATA(lit_SBGM105A_08c15a00);
INCLUDE_DATA(lit_SBGM106A_08c15a0c);
INCLUDE_DATA(lit_SBGM107A_08c15a18);
INCLUDE_DATA(lit_SBGM108A_08c15a24);
INCLUDE_DATA(lit_SBGM109A_08c15a30);
INCLUDE_DATA(lit_SBGM110A_08c15a3c);
INCLUDE_DATA(lit_SBGM111A_08c15a48);
INCLUDE_DATA(lit_SBGM112A_08c15a54);
INCLUDE_DATA(lit_SBGM113A_08c15a60);
INCLUDE_DATA(lit_SBGM114A_08c15a6c);
INCLUDE_DATA(lit_SBGM115A_08c15a78);
INCLUDE_DATA(lit_SBGM116A_08c15a84);
INCLUDE_DATA(lit_SBGM117A_08c15a90);
INCLUDE_DATA(lit_SBGM118A_08c15a9c);
INCLUDE_DATA(lit_SBGM119A_08c15aa8);
INCLUDE_DATA(lit_SBGM120A_08c15ab4);
INCLUDE_DATA(lit_SBGM121A_08c15ac0);
INCLUDE_DATA(lit_SBGM122A_08c15acc);
INCLUDE_DATA(lit_SBGM123A_08c15ad8);
INCLUDE_DATA(lit_SBGM124A_08c15ae4);
INCLUDE_DATA(lit_SBGM125A_08c15af0);
INCLUDE_DATA(lit_SBGM127A_08c15afc);
INCLUDE_DATA(lit_SBGM128A_08c15b08);
INCLUDE_DATA(lit_SBGM129A_08c15b14);
INCLUDE_DATA(lit_SBGM130A_08c15b20);
INCLUDE_DATA(lit_SBGM131A_08c15b2c);
INCLUDE_DATA(lit_SBGM132A_08c15b38);
INCLUDE_DATA(lit_SBGM133A_08c15b44);
INCLUDE_DATA(lit_SBGM134A_08c15b50);
INCLUDE_DATA(lit_SBGM135A_08c15b5c);
INCLUDE_DATA(lit_SBGM136A_08c15b68);
INCLUDE_DATA(lit_SBGM137A_08c15b74);
INCLUDE_DATA(lit_SBGM138A_08c15b80);
INCLUDE_DATA(lit_SBGM139A_08c15b8c);
INCLUDE_DATA(lit_SBGM140A_08c15b98);
INCLUDE_DATA(lit_SBGM141A_08c15ba4);
INCLUDE_DATA(lit_SBGM142A_08c15bb0);
INCLUDE_DATA(lit_SBGM143A_08c15bbc);
INCLUDE_DATA(lit_SBGM144A_08c15bc8);
INCLUDE_DATA(lit_SBGM145A_08c15bd4);
INCLUDE_DATA(lit_SBGM146A_08c15be0);
INCLUDE_DATA(lit_SBGM147A_08c15bec);
INCLUDE_DATA(lit_SBGM148A_08c15bf8);
INCLUDE_DATA(lit_SBGM150A_08c15c04);
INCLUDE_DATA(lit_SBGM151A_08c15c10);
INCLUDE_DATA(lit_SBGM152A_08c15c1c);
INCLUDE_DATA(lit_SBGM153A_08c15c28);
INCLUDE_DATA(lit_SBGM154A_08c15c34);
INCLUDE_DATA(lit_SBGM155A_08c15c40);
INCLUDE_DATA(lit_SBGM001_08c15c4c);
INCLUDE_DATA(lit_SBGM002_08c15c54);
INCLUDE_DATA(lit_SBGM003_08c15c5c);
INCLUDE_DATA(lit_SBGM004_08c15c64);
INCLUDE_DATA(lit_SBGM005_08c15c6c);
INCLUDE_DATA(lit_SBGM006_08c15c74);
INCLUDE_DATA(lit_SBGM067NLOOP_08c15c7c);
INCLUDE_DATA(lit_SBGM009_08c15c8c);
INCLUDE_DATA(lit_SBGM010_08c15c94);
INCLUDE_DATA(lit_SBGM011_08c15c9c);
INCLUDE_DATA(lit_SBGM012_08c15ca4);
INCLUDE_DATA(lit_SBGM013_08c15cac);
INCLUDE_DATA(lit_SBGM014_08c15cb4);
INCLUDE_DATA(lit_SBGM015_08c15cbc);
INCLUDE_DATA(lit_SBGM020_08c15cc4);
INCLUDE_DATA(lit_SBGM021_08c15ccc);
INCLUDE_DATA(lit_SBGM022_08c15cd4);
INCLUDE_DATA(lit_SBGM023_08c15cdc);
INCLUDE_DATA(lit_SBGM024_08c15ce4);
INCLUDE_DATA(lit_SBGM025_08c15cec);
INCLUDE_DATA(lit_SBGM026_08c15cf4);
INCLUDE_DATA(lit_SBGM027_08c15cfc);
INCLUDE_DATA(lit_SBGM028_08c15d04);
INCLUDE_DATA(lit_SBGM029_08c15d0c);
INCLUDE_DATA(lit_SBGM030_08c15d14);
INCLUDE_DATA(lit_SBGM031_08c15d1c);
INCLUDE_DATA(lit_SBGM032_08c15d24);
INCLUDE_DATA(lit_SBGM033_08c15d2c);
INCLUDE_DATA(lit_SBGM034_08c15d34);
INCLUDE_DATA(lit_SBGM035_08c15d3c);
INCLUDE_DATA(lit_SBGM036_08c15d44);
INCLUDE_DATA(lit_SBGM037_08c15d4c);
INCLUDE_DATA(lit_SBGM038_08c15d54);
INCLUDE_DATA(lit_SBGM039_08c15d5c);
INCLUDE_DATA(lit_SBGM040_08c15d64);
INCLUDE_DATA(lit_SBGM041_08c15d6c);
INCLUDE_DATA(lit_SBGM042_08c15d74);
INCLUDE_DATA(lit_SBGM043_08c15d7c);
INCLUDE_DATA(lit_SBGM044_08c15d84);
INCLUDE_DATA(lit_SBGM045_08c15d8c);
INCLUDE_DATA(lit_SBGM050_08c15d94);
INCLUDE_DATA(lit_SBGM051_08c15d9c);
INCLUDE_DATA(lit_SBGM052_08c15da4);
INCLUDE_DATA(lit_SBGM053_08c15dac);
INCLUDE_DATA(lit_SBGM054_08c15db4);
INCLUDE_DATA(lit_SBGM055_08c15dbc);
INCLUDE_DATA(lit_SBGM056_08c15dc4);
INCLUDE_DATA(lit_SBGM057_08c15dcc);
INCLUDE_DATA(lit_SBGM058_08c15dd4);
INCLUDE_DATA(lit_SBGM059_08c15ddc);
INCLUDE_DATA(lit_SBGM060_08c15de4);
INCLUDE_DATA(lit_SBGM061_08c15dec);
INCLUDE_DATA(lit_SBGM062_08c15df4);
INCLUDE_DATA(lit_SBGM063_08c15dfc);
INCLUDE_DATA(lit_SBGM064_08c15e04);
INCLUDE_DATA(lit_SBGM065_08c15e0c);
INCLUDE_DATA(lit_SBGM066_08c15e14);
INCLUDE_DATA(lit_SBGM067_08c15e1c);
INCLUDE_DATA(lit_SBGM068_08c15e24);
INCLUDE_DATA(lit_SBGM069_08c15e2c);
INCLUDE_DATA(lit_SBGM070_08c15e34);
INCLUDE_DATA(lit_SBGM071_08c15e3c);
INCLUDE_DATA(lit_SBGM072_08c15e44);
INCLUDE_DATA(lit_SBGM073_08c15e4c);
INCLUDE_DATA(lit_SBGM074_08c15e54);
INCLUDE_DATA(lit_SBGM075_08c15e5c);
INCLUDE_DATA(lit_SBGM076_08c15e64);
INCLUDE_DATA(lit_SBGM077_08c15e6c);
INCLUDE_DATA(lit_SBGM078_08c15e74);
INCLUDE_DATA(lit_SBGM079_08c15e7c);
INCLUDE_DATA(lit_SBGM080_08c15e84);
INCLUDE_DATA(lit_SBGM081_08c15e8c);
INCLUDE_DATA(lit_SBGM082_08c15e94);
INCLUDE_DATA(lit_SBGM083_08c15e9c);
INCLUDE_DATA(lit_SBGM085_08c15ea4);
INCLUDE_DATA(lit_SBGM086_08c15eac);
INCLUDE_DATA(lit_SBGM087_08c15eb4);
INCLUDE_DATA(lit_SBGM088_08c15ebc);
INCLUDE_DATA(lit_SBGM089_08c15ec4);
INCLUDE_DATA(lit_SBGM090_08c15ecc);
INCLUDE_DATA(lit_SBGM091_08c15ed4);
INCLUDE_DATA(lit_SBGM092_08c15edc);
INCLUDE_DATA(lit_SBGM093_08c15ee4);
INCLUDE_DATA(lit_SBGM094_08c15eec);
INCLUDE_DATA(lit_SBGM095_08c15ef4);
INCLUDE_DATA(lit_SBGM096_08c15efc);
INCLUDE_DATA(lit_SBGM097_08c15f04);
INCLUDE_DATA(lit_SBGM098_08c15f0c);
INCLUDE_DATA(lit_SBGM099_08c15f14);
INCLUDE_DATA(lit_SBGM100_08c15f1c);
INCLUDE_DATA(lit_SBGM101_08c15f24);
INCLUDE_DATA(lit_SBGM102_08c15f2c);
INCLUDE_DATA(lit_SBGM103_08c15f34);
INCLUDE_DATA(lit_SBGM104_08c15f3c);
INCLUDE_DATA(lit_SBGM105_08c15f44);
INCLUDE_DATA(lit_SBGM106_08c15f4c);
INCLUDE_DATA(lit_SBGM107_08c15f54);
INCLUDE_DATA(lit_SBGM108_08c15f5c);
INCLUDE_DATA(lit_SBGM109_08c15f64);
INCLUDE_DATA(lit_SBGM110_08c15f6c);
INCLUDE_DATA(lit_SBGM111_08c15f74);
INCLUDE_DATA(lit_SBGM112_08c15f7c);
INCLUDE_DATA(lit_SBGM113_08c15f84);
INCLUDE_DATA(lit_SBGM114_08c15f8c);
INCLUDE_DATA(lit_SBGM115_08c15f94);
INCLUDE_DATA(lit_SBGM116_08c15f9c);
INCLUDE_DATA(lit_SBGM117_08c15fa4);
INCLUDE_DATA(lit_SBGM118_08c15fac);
INCLUDE_DATA(lit_SBGM119_08c15fb4);
INCLUDE_DATA(lit_SBGM120_08c15fbc);
INCLUDE_DATA(lit_SBGM121_08c15fc4);
INCLUDE_DATA(lit_SBGM122_08c15fcc);
INCLUDE_DATA(lit_SBGM123_08c15fd4);
INCLUDE_DATA(lit_SBGM124_08c15fdc);
INCLUDE_DATA(lit_SBGM125_08c15fe4);
INCLUDE_DATA(lit_SBGM127_08c15fec);
INCLUDE_DATA(lit_SBGM128_08c15ff4);
INCLUDE_DATA(lit_SBGM129_08c15ffc);
INCLUDE_DATA(lit_SBGM130_08c16004);
INCLUDE_DATA(lit_SBGM131_08c1600c);
INCLUDE_DATA(lit_SBGM132_08c16014);
INCLUDE_DATA(lit_SBGM133_08c1601c);
INCLUDE_DATA(lit_SBGM134_08c16024);
INCLUDE_DATA(lit_SBGM135_08c1602c);
INCLUDE_DATA(lit_SBGM136_08c16034);
INCLUDE_DATA(lit_SBGM137_08c1603c);
INCLUDE_DATA(lit_SBGM138_08c16044);
INCLUDE_DATA(lit_SBGM139_08c1604c);
INCLUDE_DATA(lit_SBGM140_08c16054);
INCLUDE_DATA(lit_SBGM141_08c1605c);
INCLUDE_DATA(lit_SBGM142_08c16064);
INCLUDE_DATA(lit_SBGM143_08c1606c);
INCLUDE_DATA(lit_SBGM144_08c16074);
INCLUDE_DATA(lit_SBGM145_08c1607c);
INCLUDE_DATA(lit_SBGM146_08c16084);
INCLUDE_DATA(lit_SBGM147_08c1608c);
INCLUDE_DATA(lit_SBGM148_08c16094);
INCLUDE_DATA(lit_SBGM150_08c1609c);
INCLUDE_DATA(lit_SBGM151_08c160a4);
INCLUDE_DATA(lit_SBGM152_08c160ac);
INCLUDE_DATA(lit_SBGM153_08c160b4);
INCLUDE_DATA(lit_SBGM154_08c160bc);
INCLUDE_DATA(lit_SBGM155_08c160c4);
INCLUDE_DATA(lit_SEditorMAP_08c160cc);
INCLUDE_DATA(lit_SEditorEVT_08c160d8);
INCLUDE_DATA(lit_SSym_08c160e4);
INCLUDE_DATA(lit_SMAPD_08c160e8);
INCLUDE_DATA(lit_SSNDD_08c160f4);
INCLUDE_DATA(lit_S10Up10Down_08c16100);
INCLUDE_DATA(lit_S1Left1Right_08c16114);
INCLUDE_DATA(lit_SBGMORG_08c1612c);
INCLUDE_DATA(lit_SBGMARG_08c16138);
INCLUDE_DATA(lit_SVOICE_08c16144);
INCLUDE_DATA(lit_SSym_08c16150);
INCLUDE_DATA(lit_SNO_08c16154);
INCLUDE_DATA(lit_SSym_08c16160);
INCLUDE_DATA(lit_SDNGSPR_08c16164);
INCLUDE_DATA(lit_SEVTSPR_08c16170);
INCLUDE_DATA(lit_SDVLSPR_08c1617c);
INCLUDE_DATA(lit_SDNGNO_08c16188);
INCLUDE_DATA(lit_SNO_08c16194);
INCLUDE_DATA(lit_SFL_08c16198);
INCLUDE_DATA(lit_SX_08c1619c);
INCLUDE_DATA(lit_SY_08c161a0);
INCLUDE_DATA(lit_SZ_08c161a4);
INCLUDE_DATA(lit_SPSPNEW_08c161a8);
INCLUDE_DATA(lit_SPSORG_08c161b4);
INCLUDE_DATA(lit_SEBGNO_08c161c0);
INCLUDE_DATA(lit_SSELECTNO_08c161cc);
INCLUDE_DATA(lit_SMODESELECT_08c161d8);
INCLUDE_DATA(lit_SGAMESTART_08c161e4);
INCLUDE_DATA(lit_SMOVIETEST_08c161f8);
INCLUDE_DATA(lit_SSOUNDNODISP_08c1620c);
INCLUDE_DATA(lit_SSym_08c16220);
INCLUDE_DATA(lit_STIMTEST_08c16234);
INCLUDE_DATA(lit_SDNGTEST_08c16248);
INCLUDE_DATA(lit_SBATTLE_08c1625c);
INCLUDE_DATA(lit_SEVENT_08c16270);
INCLUDE_DATA(lit_SMMPTEST_08c16284);
INCLUDE_DATA(lit_SADHOCTEST_08c16298);
INCLUDE_DATA(lit_SEVENTBGVIEW_08c162ac);
INCLUDE_DATA(lit_SDUNGEONVIEW_08c162c0);
INCLUDE_DATA(lit_SPSSTORE_08c162d4);
INCLUDE_DATA(lit_STRANSTEST_08c162e8);
INCLUDE_DATA(lit_SCHARVIEW_08c162fc);
INCLUDE_DATA(lit_SBGMVOICEPLAY_08c16310);
INCLUDE_DATA(lit_SAMAPVIEW_08c16324);
INCLUDE_DATA(lit_SEDITOR_08c16338);
INCLUDE_DATA(lit_SMCTEST_08c1634c);
INCLUDE_DATA(lit_SLOGON_08c16360);
INCLUDE_DATA(lit_SLOGOFF_08c16368);
INCLUDE_DATA(lit_SChu01Tim_08c16370);
INCLUDE_DATA(lit_SChu02Tim_08c1637c);
INCLUDE_DATA(lit_SCHUSHIELANM_08c16388);
INCLUDE_DATA(lit_SCHUF00TSQ_08c16398);
INCLUDE_DATA(lit_SCHUF01TSQ_08c163a8);
INCLUDE_DATA(lit_SCHUF02TSQ_08c163b8);
INCLUDE_DATA(lit_SCHUF03TSQ_08c163c8);
INCLUDE_DATA(lit_SCHUF04TSQ_08c163d8);
INCLUDE_DATA(lit_SCHUB00TSQ_08c163e8);
INCLUDE_DATA(lit_SCHUB01TSQ_08c163f8);
INCLUDE_DATA(lit_SCHUB02TSQ_08c16408);
INCLUDE_DATA(lit_SCHUB03TSQ_08c16418);
INCLUDE_DATA(lit_SCHUB04TSQ_08c16428);
INCLUDE_DATA(lit_SPERSEP16TIM_08c16438);
INCLUDE_DATA(lit_SPERSEPANM_08c16448);
INCLUDE_DATA(lit_SPERF00TSQ_08c16454);
INCLUDE_DATA(lit_SPERF01TSQ_08c16464);
INCLUDE_DATA(lit_SPERF02TSQ_08c16474);
INCLUDE_DATA(lit_SPERF03TSQ_08c16484);
INCLUDE_DATA(lit_SPERF04TSQ_08c16494);
INCLUDE_DATA(lit_SPERF05TSQ_08c164a4);
INCLUDE_DATA(lit_SPERB00TSQ_08c164b4);
INCLUDE_DATA(lit_SPERB01TSQ_08c164c4);
INCLUDE_DATA(lit_SPERB02TSQ_08c164d4);
INCLUDE_DATA(lit_SPERB03TSQ_08c164e4);
INCLUDE_DATA(lit_SPERB05TSQ_08c164f4);
INCLUDE_DATA(lit_SPackTim_08c16504);
INCLUDE_DATA(lit_SSS_08c16510);
INCLUDE_DATA(lit_STIMVIEWER_08c16518);
INCLUDE_DATA(lit_SPSN1SNDSEMA_08c16524);
INCLUDE_DATA(lit_SSndpThread_08c16534);
INCLUDE_DATA(lit_SPackMovieF0142Pmf_08c16540);
INCLUDE_DATA(lit_SPackMovieF0143Pmf_08c16558);
INCLUDE_DATA(lit_SPackMovieF0144Pmf_08c16570);
INCLUDE_DATA(lit_SPackMovieF0145Pmf_08c16588);
INCLUDE_DATA(lit_SPackMovieF0146Pmf_08c165a0);
INCLUDE_DATA(lit_SPackMovieF0147Pmf_08c165b8);
INCLUDE_DATA(lit_SPackMovieF0148Pmf_08c165d0);
INCLUDE_DATA(lit_SPackMovieF0149Pmf_08c165e8);
INCLUDE_DATA(lit_SPackMovieF0150Pmf_08c16600);
INCLUDE_DATA(lit_SPackMovieF0151Pmf_08c16618);
INCLUDE_DATA(lit_SPackMovieF0152Pmf_08c16630);
INCLUDE_DATA(lit_SPackMovieF0153Pmf_08c16648);
INCLUDE_DATA(lit_SPackMovieF0154Pmf_08c16660);
INCLUDE_DATA(lit_SPackMovieF0155Pmf_08c16678);
INCLUDE_DATA(lit_SPackMovieF0156Pmf_08c16690);
INCLUDE_DATA(lit_SPackMovieF0157Pmf_08c166a8);
INCLUDE_DATA(lit_SPackMovieF0158Pmf_08c166c0);
INCLUDE_DATA(lit_SPackMovieF0159Pmf_08c166d8);
INCLUDE_DATA(lit_SPackMovieF0140Pmf_08c166f0);
INCLUDE_DATA(lit_SPackMovieF0141Pmf_08c16708);

void casSlotDrawNumber(u32 layer, s32 x, s32 y, s32 number, s32 color)
{
    if (number != -1) {
        s32 value = number;
        s32 digits = 0;

        do {
            value /= 10;
            digits++;
        } while (value > 0);

        {
            s32 drawX = x;
            u32 i;
            s32 remaining = number;

            for (i = 0; (s32)i < digits; i++) {
                drawCmdCreateSprite(casGetTexture(3), layer, color,
                                    (f32)((remaining % 10) * 16), 0.0f,
                                    16.0f, 16.0f, (f32)drawX, (f32)y);
                remaining /= 10;
                drawX -= 10;
            }
        }
    } else {
        const f32 size = 16.0f;
        drawCmdCreateSprite(casGetTexture(3), layer, color,
                            160.0f, 0.0f, size, size, (f32)x, (f32)y);
    }
}

INCLUDE_DATA(casSlotMainLoopFlagE);

INCLUDE_ASM(casDrawCoinPanels);
INCLUDE_DATA(lit_F4_08c1269c);
INCLUDE_DATA(lit_F8_08c126a0);

INCLUDE_ASM(casSlotDrawPayoutTable);

typedef struct {
    s32 texture;
    s32 u;
    s32 v;
    s32 w;
    s32 h;
} casSlotTile_t;

static inline void casSlotDrawTile(const casSlotTile_t *tile, u32 layer, s32 color, f32 x, f32 y)
{
    drawCmdCreateSprite(tile->texture, layer, color, tile->u, tile->v, tile->w, tile->h, x, y);
}

static inline s32 casSlotLampColor(const casSlotRollSpinWork_t *lamp)
{
    return ((u32)(lamp->frame * 255 / 100) << 24) | 0xFFFFFF;
}

INCLUDE_DATA(lit_F173_08c126a4);
INCLUDE_DATA(lit_F12_08c126a8);
INCLUDE_DATA(lit_F36_08c126ac);
INCLUDE_DATA(lit_F27_08c126b0);
INCLUDE_DATA(lit_F143_08c126b4);
INCLUDE_DATA(lit_F6_08c126b8);
INCLUDE_DATA(lit_F4_08c126bc);
INCLUDE_DATA(lit_F144_08c126c0);
INCLUDE_DATA(lit_F29_08c126c4);
INCLUDE_DATA(lit_F18_08c126c8);
INCLUDE_DATA(lit_F148_08c126cc);
INCLUDE_DATA(lit_F53_08c126d0);
INCLUDE_DATA(lit_F52_08c126d4);
INCLUDE_DATA(lit_F328_08c126d8);
INCLUDE_DATA(lit_F384_08c126dc);
INCLUDE_DATA(lit_F383_08c126e0);
INCLUDE_DATA(lit_F170_08c126e4);
INCLUDE_DATA(lit_F106_08c126e8);
INCLUDE_DATA(lit_F392_08c126ec);
INCLUDE_DATA(lit_F48_08c126f0);
INCLUDE_DATA(lit_F56_08c126f4);
INCLUDE_DATA(lit_F24_08c126f8);
INCLUDE_DATA(lit_F168_08c126fc);
INCLUDE_DATA(lit_F32_08c12700);
INCLUDE_DATA(lit_F224_08c12704);
INCLUDE_DATA(lit_F128_08c12708);
INCLUDE_DATA(lit_F64_08c1270c);
INCLUDE_DATA(lit_F207_08c12710);
INCLUDE_DATA(lit_F142_08c12714);
INCLUDE_DATA(lit_F104_08c12718);
INCLUDE_DATA(lit_F129_08c1271c);
INCLUDE_DATA(lit_F158_08c12720);
INCLUDE_DATA(lit_F214_08c12724);
INCLUDE_DATA(lit_F236_08c12728);
INCLUDE_DATA(lit_F480_08c1272c);
INCLUDE_DATA(lit_F272_08c12730);
INCLUDE_DATA(lit_F136_08c12734);
INCLUDE_DATA(lit_InitFuncIs088c1c10_08c12738);

#ifdef NON_MATCHING
/* Stack frame, draw-loop scheduling and literal relocations (2122 words differ) */
void casSlotDraw(void)
{
    s32 texture = casSlotBuf[0];
    casSlotTile_t meterTiles[] = {
        {texture, 0x88, 0x50, 0xB0, 0x30}, {texture, 0x14A, 0, 0x74, 0x10},
        {texture, 0x118, 0, 0x1A, 0x24}, {texture, 0x110, 0x20, 8, 8},
        {texture, 0xF8, 0x20, 0x18, 0x18}, {texture, 0xE8, 0x38, 0x18, 0x18},
        {texture, 0xD0, 0x38, 0x18, 0x18}, {texture, 0xB8, 0x38, 0x18, 0x18},
        {texture, 0xA0, 0x38, 0x18, 0x18}, {texture, 0x88, 0x38, 0x18, 0x18},
        {texture, 0x110, 0x28, 8, 8}, {texture, 0x140, 0x1B, 8, 0xC},
        {texture, 0x118, 0x2B, 8, 0xC}, {texture, 0x120, 0x2B, 8, 0xC},
        {texture, 0x128, 0x2B, 8, 0xC}, {texture, 0x130, 0x2B, 8, 0xC},
        {texture, 0x138, 0x2B, 8, 0xC}, {texture, 0x140, 0x2B, 8, 0xC},
        {texture, 0x100, 0x3B, 8, 0xC}, {texture, 0x108, 0x3B, 8, 0xC},
    };
    casSlotZallocWork_t *meter = casSlotZallocWork;
    s16 meterPos = meter->meterPos;
    s32 meterWidth = meterPos - 2;
    s16 betX = meterWidth / 2 + 141;
    s16 betIcon = casCoinWork->bet + 11;
    s32 hideSymbols = (meter->flag == 0 ? 16 : 8) & meter->flags;
    casSlotLoop_t *symbol;
    s16 x;
    s32 i;
    u32 layer;

    menuDrawRect(16, 148, 12, 165, 34, 0x7F0A0A0A, 0x7F0A0A0A, 0x7F0A0A0A, 0x7F0A0A0A);
    casSlotDrawTile(&meterTiles[1], 16, -1, 173.0f, 12.0f);
    symbol = meter->quakeData;
    x = 154 - meter->shakeY;
    for (i = 0; i != 9; i++, symbol = symbol->next, x += 21) {
        if ((!hideSymbols || !symbol->flag) && (u16)(x - 151) < 159) {
            s16 index = symbol->bonus + 3;
            if (index == 3) {
                casSlotDrawTile(&meterTiles[3], 16, -1, x, 36.0f);
            } else {
                casSlotDrawTile(&meterTiles[index], 16, -1, x - 7, 27.0f);
            }
        }
    }
    casSlotDrawTile(&meterTiles[0], 16, -1, 143.0f, 6.0f);
    menuDrawRect(16, 148, 51, meterWidth, 12, 0x7F00CCAF, 0x7F00CCAF, 0x7F00CCAF, 0x7F00CCAF);
    drawCmdCreateSprite(meterTiles[2].texture, 16, -1, meterTiles[2].u, meterTiles[2].v,
                        4.0f, meterTiles[2].h, 144.0f, 29.0f);
    drawCmdCreateSpriteRotAt(meterTiles[2].texture, 16, -1, meterTiles[2].u + 4, meterTiles[2].v,
                             18.0f, meterTiles[2].h, 148.0f, 29.0f, meterWidth, meterTiles[2].h);
    drawCmdCreateSprite(meterTiles[2].texture, 16, -1, meterTiles[2].u + 22, meterTiles[2].v,
                        4.0f, meterTiles[2].h, meterPos + 146, 29.0f);
    layer = casSlotMainPtrN->flag ? 16 : 15;
    casSlotDrawTile(&meterTiles[10], layer, -1, betX, 53.0f);
    casSlotDrawTile(&meterTiles[betIcon], layer, -1, betX + 8, 52.0f);
    casSlotDrawPayoutTable();

    {
        s32 header = casGetTexture(12);
        s32 row0 = casGetTexture(2);
        s32 row1 = casGetTexture(2);
        s32 row2 = casGetTexture(2);
        s32 row3 = casGetTexture(2);
        s32 row4 = casGetTexture(2);
        s32 row5 = casGetTexture(2);
        s32 row6 = casGetTexture(2);
        s32 row7 = casGetTexture(2);
        s32 row8 = casGetTexture(2);
        s32 row9 = casGetTexture(2);
        s32 extra = casGetTexture(2);
        s32 marker = casGetTexture(2);
        s32 special = casGetTexture(2);
        s32 slotTexture = casSlotBuf[0];
        casSlotTile_t payoutTiles[] = {
            {header, 0x78, 0, 0x90, 0x18},
            {row0, 0xE8, 0x10, 0x40, 0x10}, {row1, 0x128, 0x10, 0x48, 0x10},
            {row2, 0, 0x20, 0x20, 0x10}, {row3, 0x20, 0x20, 0x48, 0x10},
            {row4, 0x68, 0x20, 0x50, 0x10}, {row5, 0xC0, 0x20, 0x28, 0x10},
            {row6, 0xE8, 0x20, 0x48, 0x10}, {row7, 0, 0x20, 0x20, 0x10},
            {row8, 0x128, 0x10, 0x48, 0x10}, {row9, 0x130, 0x20, 0x50, 0x10},
            {extra, 0x68, 0x20, 0x28, 0x10}, {marker, 0x170, 0x10, 0x10, 0x10},
            {special, 0, 0x30, 0x50, 0x10},
            {slotTexture, 0xF8, 0x20, 0x18, 0x18}, {slotTexture, 0xE8, 0x38, 0x18, 0x18},
            {slotTexture, 0xD0, 0x38, 0x18, 0x18}, {slotTexture, 0xB8, 0x38, 0x18, 0x18},
            {slotTexture, 0xA0, 0x38, 0x18, 0x18}, {slotTexture, 0x88, 0x38, 0x18, 0x18},
        };
        sysIntPair_t background[10];
        sysIntPair_t payoutPos[10];
        const sysIntPair_t *row;
        casSlotMainPtrO_t *payout;
        casSlotRollSpinWork_t *lamp;
        s16 bonusTile = 13;

        memcpy(background, casSlotDrawBufB, sizeof(background));
        memcpy(payoutPos, casSlotDrawInitD, sizeof(payoutPos));
        payout = casSlotMainPtrO;
        meter = casSlotZallocWork;
        lamp = payout->lamps;
        menuDrawRect(16, 380, 73, 87, 188, 0x72CE6B00, 0x72CE6B00, 0x72E7C900, 0x72E7C900);
        for (x = 334; x != 379; x++) {
            s32 shade = x & 1 ? 0xFF050505 : 0xFF212121;
            menuDrawLine(16, x, 73, x, 261, shade, shade);
        }
        for (row = background; row != background + 10; row++) {
            drawCmdCreateSprite(payoutTiles[0].texture, 16, -1, payoutTiles[0].u, row->x,
                                payoutTiles[0].w, payoutTiles[0].h, 328.0f, row->y);
        }
        for (i = 0; i < 10; i++, lamp++) {
            s32 y = i * 19;
            casSlotDrawNumber(16, 342, y + 75, -1, casSlotLampColor(lamp));
            casSlotDrawNumber(16, 353, y + 74, i, casSlotLampColor(lamp));
            if (i != 5) {
                casSlotDrawTile(&payoutTiles[i + 1], 16, casSlotLampColor(lamp), payoutPos[i].x, payoutPos[i].y);
            } else if (meter->bonusLayout) {
                casSlotDrawTile(&payoutTiles[13], 16, casSlotLampColor(lamp), 384.0f, payoutPos[i].y);
            } else {
                casSlotDrawTile(&payoutTiles[6], 16, casSlotLampColor(lamp), payoutPos[i].x, payoutPos[i].y);
                if (!meter->bonusLayout) {
                    drawCmdCreateSprite(payoutTiles[11].texture, 16, casSlotLampColor(lamp), payoutTiles[11].u,
                                        payoutTiles[11].v, payoutTiles[11].w, payoutTiles[1].h, 383.0f, 170.0f);
                }
            }
            if (i == 1 || i == 8) {
                s16 bonus = payout->bonusOffset;
                if (bonus && payout->state == i) {
                    bonusTile += bonus;
                    casSlotDrawTile(&payoutTiles[bonusTile], 16, casSlotLampColor(lamp), payoutPos[i].x - 18, payoutPos[i].y - 5);
                } else {
                    casSlotDrawTile(&payoutTiles[12], 16, casSlotLampColor(lamp), payoutPos[i].x - 15, payoutPos[i].y - 2);
                }
            }
        }
    }

    {
        s32 slotTexture = casSlotBuf[0];
        casSlotTile_t reelTiles[] = {
            {slotTexture, 0, 0, 0x88, 0x88}, {slotTexture, 0x88, 0, 0x19, 0x18},
            {slotTexture, 0xF8, 0, 0x20, 0x20}, {slotTexture, 0xA0, 0, 0x28, 0x18},
            {slotTexture, 0x88, 0x18, 0x28, 0x20}, {slotTexture, 0xB0, 0x18, 0x28, 0x20},
            {slotTexture, 0xCB, 0, 0x23, 0x18}, {slotTexture, 0xD9, 0x1A, 0x20, 0x1E},
        };
        casSlotReelOffset_t offsets[7];
        s16 topOffset[8];
        casSlotMainPtrR_t *reel = casSlotMainPtrR;
        s16 rowY;

        memcpy(offsets, casSlotDrawValueD.offsets, sizeof(offsets));
        memcpy(topOffset, lit_InitFuncIs088c1c10_08bfdb84, sizeof(topOffset));
        drawCmdCreateSprite(slotTexture, 16, -1, 0.0f, 0.0f, 136.0f, 136.0f, 170.0f, 106.0f);
        for (rowY = 110; rowY != 239; rowY += 43) {
            for (x = 175; x != 304; x += 43, reel++) {
                s32 pos = reel->pos;
                const s16 *symbols = &casSlotDrawBufC[pos >> 21];
                s16 symbolId = symbols[0];
                const casSlotTile_t *tile = &reelTiles[symbolId];
                s16 reelX = reel->x;
                s16 reelY = reel->y;
                s32 pixel = (pos >> 16) & 31;
                s16 offsetY;
                s32 y;
                s32 h;
                s16 visible;

                menuDrawRect(16, x, rowY + 1, 40, 40, -1, -1, -1, -1);
                offsetY = offsets[symbolId].y;
                y = reelY + pixel + offsetY;
                h = (s16)(reelY + 40) - y;
                visible = h < (s16)tile->h ? h : tile->h;
                drawCmdCreateSprite(tile->texture, 16, -1, tile->u, tile->v, tile->w, visible,
                                    reelX + offsets[symbolId].x, y);
                symbolId = symbols[1];
                pixel += topOffset[symbolId];
                if (pixel - offsetY > 0) {
                    s16 cut = pixel;
                    s16 startV;
                    s16 belowTop;
                    tile = &reelTiles[symbolId];
                    if (tile->h >= cut) {
                        startV = tile->h - cut;
                        belowTop = 0;
                    } else {
                        startV = 0;
                        belowTop = cut - (s16)tile->h;
                        cut = tile->h;
                    }
                    drawCmdCreateSprite(tile->texture, 16, -1, tile->u, (s16)(tile->v + startV),
                                        tile->w, cut, reelX + offsets[symbolId].x, reelY + belowTop);
                }
                menuDrawRect(16, x, rowY, 40, 20, 0xFFFFFF, 0xB2000000, 0xFFFFFF, 0xB2000000);
                menuDrawRect(16, x, rowY + 21, 40, 20, 0xB2000000, 0xFFFFFF, 0xB2000000, 0xFFFFFF);
            }
        }
        if (casSlotState == 3) {
            s16 number = bngCallWork->number;
            slotTexture = casSlotBuf[0];
            if (number >= 0 && (bngCallWork->flag || (bngCallWork->owner & 16))) {
                const s16 *cells = casSlotDrawValueE + number * 3;
                for (i = 0; i < 3; i++) {
                    drawCmdCreateSprite(slotTexture, 16, -1, 392.0f, 48.0f, 56.0f, 56.0f,
                                        (cells[i] % 3) * 44 + 166, (cells[i] / 3) * 43 + 103);
                }
            }
        }
    }

    {
        s32 slotTexture = casSlotBuf[0];
        casSlotTile_t indicatorTiles[] = {
            {slotTexture, 0x138, 0x50, 0x18, 0x30}, {slotTexture, 0x150, 0x50, 0x18, 0x30},
            {slotTexture, 0x110, 0x38, 0x30, 0x18}, {slotTexture, 0x158, 0x38, 0x30, 0x18},
            {slotTexture, 0x140, 0x38, 0x18, 0x18}, {slotTexture, 0x168, 0x50, 0x18, 0x18},
            {slotTexture, 0x148, 0x10, 0x10, 0x10}, {slotTexture, 0x148, 0x20, 0x10, 0x10},
            {slotTexture, 0x158, 0x10, 0x10, 0x10}, {slotTexture, 0x158, 0x20, 0x10, 0x10},
            {slotTexture, 0x168, 0x10, 0x10, 0x10}, {slotTexture, 0x168, 0x20, 0x10, 0x10},
            {slotTexture, 0x178, 0x10, 0x10, 0x10}, {slotTexture, 0x178, 0x20, 0x10, 0x10},
            {slotTexture, 0x188, 0x10, 0x10, 0x10}, {slotTexture, 0x188, 0x20, 0x10, 0x10},
            {slotTexture, 0x198, 0x10, 0x10, 0x10}, {slotTexture, 0x198, 0x20, 0x10, 0x10},
            {slotTexture, 0x1A8, 0x10, 0x10, 0x10}, {slotTexture, 0x1A8, 0x20, 0x10, 0x10},
            {slotTexture, 0x1B8, 0x10, 0x10, 0x10}, {slotTexture, 0x1B8, 0x20, 0x10, 0x10},
        };
        casSlotIndicator_t indicators[8];
        s32 step;
        s32 target;

        memcpy(indicators, casSlotDrawInitC, sizeof(indicators));
        step = *casSlotMainPtrL;
        target = casCoinWork->bet * 2;
        if (step != target) {
            step += step < target ? 1 : -1;
            *casSlotMainPtrL = step;
        }
        for (i = 0; i != 8; i++) {
            s32 inactive = i >= (step >> 1);
            casSlotIndicator_t *marker = &indicators[i];
            const casSlotTile_t *tile = &indicatorTiles[marker->icon + inactive];
            if (i == 7) {
                drawFreeAllPicturesProcB(tile->texture, 15, -1, 1, marker->label.x, marker->label.y,
                                         tile->w, tile->h, tile->u, tile->v);
                casSlotDrawTile(&indicatorTiles[6 + i * 2 + inactive], 15, -1, marker->marker.x, marker->marker.y);
            } else {
                casSlotDrawTile(tile, 15, -1, marker->label.x, marker->label.y);
                casSlotDrawTile(&indicatorTiles[6 + i * 2 + inactive], 15, -1, marker->marker.x, marker->marker.y);
            }
        }
    }

    {
        casSlotMainPtrN_t *panel = casSlotMainPtrN;
        s32 prompt = casGetTexture(7);
        s32 promptExtra = casGetTexture(7);
        s32 promptKey = casGetTexture(7);
        s32 state = casSlotState;
        s16 fade;

        if (state == 2) {
            panel->fadeState = 2;
        }
        fade = panel->fadeState;
        if (fade != 3) {
            s32 color;
            s32 dim;
            switch (fade) {
            case 0:
                panel->spriteAlpha += 0x40000;
                if (panel->spriteAlpha > 0x640000) {
                    panel->spriteAlpha = 0x640000;
                    fade = 1;
                    panel->fadeState = fade;
                }
                break;
            case 1:
                panel->spriteAlpha -= 0x40000;
                if (panel->spriteAlpha >= 0xF0000) {
                    dim = panel->dimAlpha;
                    goto drawPrompt;
                }
                panel->spriteAlpha = 0xF0000;
                fade = 0;
                panel->fadeState = fade;
                break;
            case 2:
                panel->spriteAlpha -= 0x40000;
                if (panel->spriteAlpha < 0) {
                    panel->spriteAlpha = 0;
                    if (panel->dimAlpha == 0) {
                        fade = 3;
                        panel->fadeState = fade;
                    }
                }
                break;
            }
            dim = panel->dimAlpha;
            if (fade < 2) {
                dim += 0x80000;
                panel->dimAlpha = dim;
                if (dim > 0x3C0000) {
                    dim = 0x3C0000;
                    panel->dimAlpha = dim;
                }
            } else if (fade == 2) {
                dim -= 0x80000;
                panel->dimAlpha = dim;
                if (dim < 0) {
                    dim = 0;
                    panel->dimAlpha = dim;
                }
            }
        drawPrompt:
            if (state != 1 && !casSlotMainLoopFlagF) {
                if (panel->bounceDir == 0) {
                    if (casCoinWork->bet != 0) {
                        panel->bounceDir = 1;
                    } else {
                        panel->spriteY += 0x40000;
                        if (panel->spriteY > 0x800000) {
                            panel->spriteY = 0x800000;
                        }
                    }
                } else if (panel->bounceDir == 1 && !casSlotMainLoopFlagE) {
                    if (casCoinWork->bet > 0) {
                        panel->spriteY -= 0x40000;
                        if (panel->spriteY < 0x720000) {
                            panel->spriteY = 0x720000;
                            panel->extraShown = 1;
                        }
                    } else {
                        panel->bounceDir = 0;
                        panel->extraShown = 0;
                    }
                }
            }
            color = (u32)(dim * 255 / 6553600) << 24;
            menuDrawRect(16, 0, 0, 480, 272, color, color, color, color);
            color = ((u32)(panel->spriteAlpha * 255 / 6553600) << 24) | 0xFFFFFF;
            drawCmdCreateSprite(prompt, 15, color, 0.0f, 0.0f, 144.0f, 24.0f, 168.0f, (s16)(panel->spriteY >> 16));
            if (panel->extraShown) {
                color = ((u32)(panel->spriteAlpha * 255 / 6553600) << 24) | 0xFFFFFF;
                drawCmdCreateSprite(promptExtra, 15, color, 0.0f, 24.0f, 32.0f, 24.0f, 224.0f, 128.0f);
                color = ((u32)(panel->spriteAlpha * 255 / 6553600) << 24) | 0xFFFFFF;
                drawCmdCreateSprite(promptKey, 15, color, 32.0f, 24.0f, 64.0f, 24.0f, 207.0f, 142.0f);
            }
        }

        if (panel->flag) {
            s32 drawBanner = 1;
            switch (panel->bannerState) {
            case 0:
                panel->bannerSpeed -= 0x10000;
                panel->count += panel->bannerSpeed;
                if (panel->bannerSpeed <= 0) {
                    panel->bannerState = 1;
                }
                break;
            case 2:
                panel->bannerSpeed += 0x10000;
                panel->count -= panel->bannerSpeed;
                if (panel->count <= -0x500000) {
                    panel->bannerSpeed = 0x120000;
                    panel->count = -0x5A0000;
                    panel->flag = 0;
                    panel->bannerState = 0;
                    drawBanner = 0;
                }
                break;
            }
            if (drawBanner) {
                casSlotMainPtrN_t *banner = casSlotMainPtrN;
                s32 edge = casGetTexture(11);
                s32 label0 = casGetTexture(6);
                s32 word0 = casGetTexture(1);
                s32 word1 = casGetTexture(1);
                s32 word2 = casGetTexture(1);
                s32 label1 = casGetTexture(6);
                s32 word3 = casGetTexture(1);
                s32 word4 = casGetTexture(1);
                s32 word5 = casGetTexture(1);
                casSlotTile_t bannerTiles[] = {
                    {edge, 0, 0, 0x118, 8}, {label0, 0x30, 0, 0x18, 0x18},
                    {word0, 0, 0, 0x30, 0x10}, {word1, 0xD0, 0, 0x10, 0x10},
                    {word2, 0, 0, 0x30, 0x10}, {label1, 0x50, 0x18, 0x18, 0x10},
                    {word3, 0, 0, 0x30, 0x10}, {word4, 0xB0, 0, 0x10, 0x10},
                    {word5, 0x30, 0, 0x40, 0x10},
                };
                s32 colors[7];
                s16 y = 325 - (s16)(banner->count >> 16);
                s16 innerX = 108;
                s16 outerX = 104;
                const casSlotTile_t *tile;

                memcpy(colors, casSlotTable, sizeof(colors));
                menuDrawRect(15, 110, y - 55, 261, 49, colors[0], colors[0], colors[1], colors[1]);
                casSlotDrawTile(&bannerTiles[0], 15, colors[6], 104.0f, y - 61);
                drawFreeAllPicturesProcB(bannerTiles[0].texture, 15, colors[6], 1, 104.0f, y - 8,
                                         bannerTiles[0].w, bannerTiles[0].h, bannerTiles[0].u, bannerTiles[0].v);
                for (i = 0; i != 2; i++, outerX += 271, innerX += 263) {
                    s32 outerColor = colors[2 + i];
                    s32 innerColor = colors[4 + i];
                    menuDrawLine(15, outerX, y - 53, outerX, y - 8, outerColor, outerColor);
                    menuDrawLine(15, outerX + 1, y - 53, outerX + 1, y - 8, outerColor, outerColor);
                    menuDrawLine(15, innerX, y - 53, innerX, y - 8, innerColor, innerColor);
                    menuDrawLine(15, innerX + 1, y - 53, innerX + 1, y - 8, innerColor, innerColor);
                }
                tile = &bannerTiles[1];
                for (i = 0; i != 2; i++, tile += 4, y += 24) {
                    casSlotDrawTile(&tile[0], 15, colors[6], 129.0f, y - 55);
                    casSlotDrawTile(&tile[1], 15, colors[6], 158.0f, y - 51);
                    casSlotDrawTile(&tile[2], 15, colors[6], 214.0f, y - 51);
                    casSlotDrawTile(&tile[3], 15, colors[6], 236.0f, y - 51);
                }
                casDrawBanner(0, 240, (s16)(panel->count >> 16));
            }
        }
    }
    casDrawCoinPanels();
    drawCmdCreateSprite(casSlotBuf[1], 54, -1, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f);
}
#else
INCLUDE_ASM(casSlotDraw);
#endif

INCLUDE_ASM(casSlotDrawCallback);

INCLUDE_DATA(casSlotRollSpinCountB);
INCLUDE_DATA(casSlotMainLoopFlagF);
INCLUDE_DATA(lit_InitFuncIs088c3e50_08c1273c);

#ifdef NON_MATCHING
/* Lottery and scoring block layout, induction and saved registers, and scheduling (550 vs 552 words) */
void casSlotRollSpin(void)
{
    struct {
        casSlotMainPtrM_t *cells[3];
        casSlotSpinSymbols_t candidates;
        s16 available[7];
    } work;
    casSlotMainPtrM_t *result;
    casSlotMainPtrR_t *reel;
    casSlotMainPtrK_t *spin;
    const casSlotReelPair_t **pairs;
    const s16 *line;
    const s16 *lineTable;
    const s16 *lineEnd;
    const u8 *countLottery;
    const u8 *symbolLottery;
    s16 *prizes;
    s16 *prize;
    s16 *shuffleCursor;
    s32 count;
    s32 i;
    s32 bestScore;
    s32 bestCell;
    s32 forced;
    u8 *resultPanelFlag = bngResultPanelFlag;

    casSlotMainPtrN->bannerState = 2;
    if (*resultPanelFlag != 0) {
        *resultPanelFlag = 0;
    }

    result = casSlotMainPtrM;
    for (i = 9; i != 0; i--, result++) {
        result->symbol = -1;
    }
    prizes = casSlotMainPtrQ;
    countLottery = casSlotCountLottery;
    symbolLottery = casSlotSymbolLottery;
    j_memset(prizes, 0, 8 * sizeof(*prizes));
    count = countLottery[sysRand() & 0xFF];
    shuffleCursor = casSlotMainPtrQ;
    if (__builtin_expect(count > 0, 0)) {
        goto drawLottery;
    }
shuffle:
    {
        s16 *base = shuffleCursor;
        s16 *end = shuffleCursor + 8;
        do {
            s16 *other = &base[sysRand() & 7];
            s16 tmp = *shuffleCursor;
            *shuffleCursor++ = *other;
            *other = tmp;
        } while (shuffleCursor != end);
    }

    line = lineTable = casSlotDrawValueE;
    prize = casSlotMainPtrQ;
    do {
        if (*prize == 0) {
            const u8 *pattern = casSlotPatternLottery;
            casSlotMainPtrM_t *base = casSlotMainPtrM;
            casSlotMainPtrM_t **cell = work.cells;
            const s16 *index = line;
            s32 choice;

            do {
                *cell++ = &base[*index++];
            } while (cell != work.cells + 3);
            choice = pattern[sysRand() & 0xFF];
            switch (choice) {
            case 1:
                work.cells[0]->symbol = -1;
                work.cells[1]->symbol = -1;
                work.cells[2]->symbol = -1;
                work.cells[sysRand() % 3]->symbol = 0;
                break;
            case 0:
                work.cells[0]->symbol = -1;
                work.cells[1]->symbol = -1;
                work.cells[2]->symbol = -1;
                break;
            case 2:
                work.cells[0]->symbol = 0;
                work.cells[1]->symbol = 0;
                work.cells[2]->symbol = 0;
                work.cells[sysRand() % 3]->symbol = -1;
                break;
            case 3:
                work.cells[0]->symbol = 0;
                work.cells[1]->symbol = 0;
                work.cells[2]->symbol = 0;
                break;
            }
        }
        line += 3;
        prize++;
    } while (line != lineTable + 24);

    prize = casSlotMainPtrQ;
    result = casSlotMainPtrM;
    lineEnd = line;
    for (line = lineTable; line != lineEnd; line += 3, prize++) {
        s32 code = *prize;
        if (code > 0) {
            const s16 *symbols = casSlotRollSpinBufB[code];
            const s16 *cell = line;
            s32 remaining = 3;
            do {
                s16 symbol = *symbols++;
                if (symbol != 0) {
                    result[*cell].symbol = symbol;
                }
                cell++;
            } while (--remaining != 0);
        }
    }

    prize = casSlotMainPtrQ;
    result = casSlotMainPtrM;
    for (line = lineTable; line != lineTable + 24; line += 3, prize++) {
        s32 middle = result[line[1]].symbol & 15;
        s32 first = result[line[0]].symbol & 15;
        s32 last = result[line[2]].symbol & 15;
        u16 code = first | (middle << 4) | (last << 8);
        s16 value;
        for (i = 0; i != 6; i++) {
            if (code == casSlotRollSpinValueD[i]) {
                value = i + 1;
                goto storePrize;
            }
        }
        if ((code & 0xFF) == 0x11) {
            value = 7;
        } else if ((code & 15) == 1) {
            value = 8;
        } else {
            value = 0;
        }
storePrize:
        *prize = value;
    }

    result = casSlotMainPtrM;
    pairs = casSlotRollSpinEndB;
    for (i = 0; i != 9; i++, result++, pairs++) {
        if (__builtin_expect(result->symbol == -1, 1)) {
            s32 bet = casCoinWork->bet;
            const casSlotReelPair_t *pair = *pairs;
            casSlotMainPtrM_t *base;
            s16 *from;
            s16 *to;
            s32 n = 0;
            s16 symbol;

            work.candidates = lit_InitFuncIs088c3e50_08bfdc70;
            base = casSlotMainPtrM;
            if (bet > 0) {
                const s32 *cell = casSlotRollSpinBuf;
                s32 checked = 0;
                if (i == casSlotRollSpinValueC) {
                    goto rejectCherry;
                }
                while (++checked != bet) {
                    if (*cell++ == i) {
                        goto rejectCherry;
                    }
                }
            }
            goto nextPair;
rejectCherry:
            work.candidates.symbols[1] = -1;
nextPair:
            if (pair->first >= 0) {
                do {
                    s32 first = base[pair->first].symbol;
                    s32 second = base[pair->second].symbol;
                    pair++;
                    if (first == second && first > 0) {
                        work.candidates.symbols[first] = -1;
                    }
                    if (first == 1) {
                        goto rejectCherry;
                    }
                } while (pair->first >= 0);
            }
            to = work.available;
            for (from = work.candidates.symbols; from != work.candidates.symbols + 7; from++) {
                if (*from != -1) {
                    *to++ = *from;
                    n++;
                }
            }
            symbol = work.available[sysRand() % n];
            result->stopOffset = 0;
            result->symbol = symbol;
        } else {
            result->stopOffset = 0;
        }
    }

    bestScore = 0;
    bestCell = 0;
    result = casSlotMainPtrM;
    pairs = casSlotRollSpinEndB;
    {
        casSlotMainPtrM_t *cell = result;
        for (i = 0; i != 9; i++, pairs++, cell++) {
            const casSlotReelPair_t *pair = *pairs;
            s32 symbol = cell->symbol;
            s32 score = 0;
            s32 index = pair->first;

            if (index >= 0) {
                if (__builtin_expect(symbol == 6, 0)) {
                    goto scoreSix;
                }
                do {
                    s32 second = result[pair->second].symbol;
                    s32 first = result[index].symbol;
                    if (first == second && second >= 5) {
                        score += second;
                        if (symbol == second) {
                            score += symbol;
                        }
                    }
                    pair++;
                } while ((index = pair->first) >= 0);
            }
recordScore:
            if (score > bestScore) {
                bestScore = score;
                bestCell = i;
            }
            continue;

scoreSix:
            do {
                s32 second = result[pair->second].symbol;
                s32 first = result[index].symbol;
                if (first == second && second >= 5) {
                    score += second;
                    if (symbol == second) {
                        score += 18;
                    }
                }
                pair++;
            } while ((index = pair->first) >= 0);
            goto recordScore;
        }
    }
    if (bestScore != 0) {
        s32 bet = casCoinWork->bet;
        for (line = casSlotDrawValueE, i = 0; i < bet; line += 3, i++) {
            if (bestCell == line[0] || bestCell == line[1] || bestCell == line[2]) {
                result[bestCell].stopOffset = bestScore < 7 ? 16 : 24;
                break;
            }
        }
    }

    reel = casSlotMainPtrR;
    result = casSlotMainPtrM;
    spin = casSlotMainPtrK;
    forced = 0;
    for (i = 9; i != 0; i--, result++, reel++) {
        s32 pos = reel->pos >> 21;
        s32 offset = result->stopOffset;
        if (offset == 0) {
            goto freeSpin;
        }
        {
            s32 distance = offset + 1;
            s32 index = pos + distance;
            s32 symbol = result->symbol;
            if (casSlotDrawBufC[index & 31] != symbol) {
                do {
                    distance++;
                    index++;
                } while (casSlotDrawBufC[index & 31] != symbol);
            }
            reel->spinTimer = 100;
            forced = 1;
            reel->stopDistance = distance * 16 - 5;
        }
startReel:
        reel->state = 1;
        continue;

freeSpin:
        {
            s32 index = sysRand() & 31;
            s32 symbol = result->symbol;
            if (casSlotDrawBufC[index] != symbol) {
                const s16 *strip = lit_InitFuncIs088c3e50_08c1273c;
                do {
                    index = (index + 1) & 31;
                } while (strip[index] != symbol);
            }
            reel->spinTimer = 100 + 2 * (index + (sysRand() & 1) * 32 - pos);
            reel->stopDistance = 0;
        }
        goto startReel;
    }
    spin->loopTimer = 9;
    spin->timer = 9;
    spin->forced = forced;
    sndPlayCasinoSe(0x5202);
    {
        casSlotMainPtrO_t *lights = casSlotMainPtrO;
        s32 state = lights->state;
        if (state < 9) {
            if (state >= 0) {
                lights->lamps[state].frames = 30;
            }
            lights->lamps[state + 1].frames = 100;
            lights->state = state + 1;
        }
    }
    casSlotState = 2;
    casSlotRollSpinCountB[0] = 0;
    return;

drawLottery:
    i = 0;
    do {
        *prizes++ = symbolLottery[sysRand() & 0xFF];
    } while (++i != count);
    shuffleCursor = casSlotMainPtrQ;
    goto shuffle;
}
#else
INCLUDE_ASM(casSlotRollSpin);
#endif

INCLUDE_DATA(casSlotPayoutRates);
INCLUDE_DATA(casSlotMainLoopFlagG);
INCLUDE_DATA(casSlotMainLoopFlagH);
INCLUDE_DATA(casSlotState);
INCLUDE_DATA(casSlotBuf);
INCLUDE_DATA(casSlotDrawValueF);

#ifdef NON_MATCHING
/* Switch tables in non-data unit, stack spill and scheduling (1345 words differ) */
void casSlotMainLoop(void)
{
    s32 done = 0;

frame:
    {
        casSlotZallocWork_t *meter = casSlotZallocWork;
        u16 shakeTimer = meter->shakeTimer;
        s16 shakeIndex;
        s16 meterTarget;
        u8 busy;
        casSlotRollSpinWork_t *lamp;
        pkrCoinCounter_t *counter;
        casSlotMainPtrR_t *reel;
        casSlotMainPtrM_t *result;
        casSlotMainPtrK_t *spin;
        s32 i;

        if ((s16)shakeTimer <= 0) {
            busy = 0;
            if (meter->quake == meter->quakeData) {
                goto updateMeterPosition;
            }
            sndPlayCasinoSe(meter->note);
            shakeTimer = meter->shakeTimer = 20;
        }
        shakeIndex = shakeTimer - 1;
        meter->shakeTimer = shakeIndex;
        busy = 1;
        meter->shakeY = casSlotMainLoopBufF[shakeIndex];
        if (shakeIndex == 0) {
            meter->shakeY = 0;
            meter->quakeData = meter->quakeData->next;
        }
updateMeterPosition:
        meterTarget = meter->state * 21;
        if (meterTarget != meter->meterPos) {
            s16 pos = meter->meterPos;
            busy = 1;
            meter->meterPos = pos + (pos < meterTarget ? 1 : -1);
        } else {
            sndStopCasinoSe(0x520F);
        }
        if (meter->flags > 0) {
            meter->flags -= 2;
        }
        meter->busy = busy;

        lamp = casSlotMainPtrO->lamps;
        for (i = 0; i != 10; i++, lamp++) {
            s32 frame = lamp->frame;
            s32 target = lamp->frames;
            if (frame != target) {
                if (frame < target) {
                    frame += 16;
                    if (frame > target) {
                        frame = target;
                    }
                } else {
                    frame -= 16;
                    if (frame < target) {
                        frame = target;
                    }
                }
                lamp->frame = frame;
            }
        }

        counter = casCoinWork->entries;
        for (i = 4; i != 0; i--, counter++) {
            if (counter->remain > 0) {
                s32 accum = counter->accum + counter->diff;
                s32 frames = counter->frames;
                counter->remain--;
                counter->accum = accum;
                if (accum >= frames) {
                    s32 step = accum / frames;
                    if (step == 0) {
                        step = 1;
                    }
                    counter->accum = accum - step * frames;
                    counter->shown += step * counter->direction;
                }
            } else {
                if (casCoinWork->entries[1].value == 8) {
                    sndStopCasinoSe(0x5201);
                }
                if (i == 2) {
                    sndStopCasinoSe(0x5207);
                }
            }
        }

        switch (casSlotState) {
        case 0:
            if (casUpdateWipe(0) != 0) {
                break;
            }
            casHelpUpdate();
            if (!casSlotMainLoopFlagG && !casSlotMainLoopFlagF) {
                if (sysPadCheckTrigger(0x100)) {
                    if (casCoinWork->entries[1].value < 8) {
                        sndPlaySe(0, 0);
                        casSlotMainLoopFlagF = 1;
                    } else {
                        goto invalidBet;
                    }
                } else if (sysPadCheckTrigger(0x2000) && casCoinWork->entries[1].value < 8) {
                    casSlotMainPtrN->bannerState = 2;
                    casSlotRollSpinCountB[0] = 0;
                    if (casCoinWork->entries[0].value <= 0) {
                        goto invalidBet;
                    }
                    sndPlayCasinoSe(0x5200);
                    if (casSlotMoveBet(1) >= 8) {
                        goto startSpin;
                    }
                } else if (sysPadCheckTrigger(0x1000) && casCoinWork->entries[1].value < 8) {
                    if (casCoinWork->entries[0].value < 8 - casCoinWork->entries[1].value) {
                        goto invalidBet;
                    }
                    casSlotMainLoopFlagE = 1;
                    casSlotMainLoopFlagG = 1;
                    sndPlayCasinoSe(0x5201);
                } else if (sysPadCheckTrigger(0x200)) {
                    if (casCoinWork->entries[1].value <= 0) {
                        goto invalidBet;
                    }
startSpin:
                    casSlotRollSpin();
                } else if (sysPadCheckTrigger(0x4000)) {
                    casSlotMainPtrN->bannerState = 2;
                    casSlotRollSpinCountB[0] = 0;
                    if (casCoinWork->entries[1].value > 0) {
                        sndPlayCasinoSe(0x5200);
                        casSlotMoveBet(-1);
                    } else {
invalidBet:
                        sndPlaySe(0, 4);
                    }
                } else if (!casSlotMainPtrN->flag) {
                    s16 idle = casSlotRollSpinCountB[0] + 1;
                    casSlotRollSpinCountB[0] = idle;
                    if (idle >= 150) {
                        casSlotMainPtrN->flag = 1;
                        casSlotMainPtrN->bannerState = 0;
                        casSlotRollSpinCountB[0] = 0;
                    }
                } else {
                    casSlotRollSpinCountB[0] = 0;
                }
            }
            if (casSlotMainLoopFlagG) {
                if (casCoinWork->entries[1].value < 8) {
                    casSlotMoveBet(1);
                } else {
                    casSlotMainLoopFlagG = 0;
                    casSlotRollSpin();
                }
            }
            if (casSlotMainLoopFlagF) {
                if (casCoinWork->entries[1].value > 0) {
                    casSlotMoveBet(-1);
                } else {
                    casSlotMainLoopFlagF = 0;
                    casSlotState = 1;
                }
            }
            break;

        case 1:
            if (casUpdateWipe(1) == 0) {
                done = 1;
            }
            break;

        case 2: {
            casSlotMainPtrK_t *timing = casSlotMainPtrK;
            s16 timer = timing->timer;
            if (timing->forced && timer != (s16)timing->loopTimer && timer == 1) {
                sndStopCasinoSe(0x5202);
                sndPlayCasinoSe(0x5205);
            }
            if (timer == 0) {
                casSlotMainPtrO_t *lights;
                sndStopCasinoSe(0x5202);
                sndStopCasinoSe(0x5205);
                lights = casSlotMainPtrO;
                if (lights->state == 1 || lights->state == 8) {
                    casSlotState = 3;
                    lights->bonusOffset = casSlotMainLoopBufC[casCoinWork->entries[0].value % 10];
                } else {
                    casSlotState = 3;
                }
            }
            timing->loopTimer = timer;
            break;
        }

        case 3: {
            const s16 *prizes = casSlotMainPtrQ;
            bngCallWork_t *call = bngCallWork;
            if (sysPadCheckTrigger(0x8000) || sysPadCheckTrigger(0x1000) ||
                sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000)) {
                if (!call->flag) {
                    call->flag = 1;
                    if (call->drawValue == 1 && (s16)call->owner >= 9) {
                        call->owner = 8;
                    }
                }
            }
            switch (call->drawValue) {
            case 0: {
                s16 number = call->number;
                s16 prize = 0;
                do {
                    number++;
                    call->number = number;
                    if (number >= casCoinWork->entries[1].value) {
                        break;
                    }
                    prize = prizes[number];
                } while (prize <= 0);
                if (prize > 0) {
                    casSlotAnimatePayout(casSlotPayoutRates[prize - 1], call->flag ? 16 : 120);
                    sndPlayCasinoSe(0x5207);
                    call->drawValue = 1;
                    call->timer = prize;
                    call->owner = call->flag ? 8 : 64;
                } else {
                    bngCallWork_t *work = bngCallWork;
                    casSlotMainPtrO_t *lights = casSlotMainPtrO;
                    casSlotZallocWork_t *bonus = casSlotZallocWork;
                    s32 nextState = 4;
                    work->drawValue = 0;
                    work->flag = 0;
                    work->number = -1;
                    work->timer = 0;
                    work->owner = 0;
                    switch (lights->state) {
                    case 1:
                    case 8: {
                        casSlotLoop_t *node = bonus->ringPos;
                        bonus->ringPos = node->next;
                        bonus->note = 0x5209;
                        node->bonus = lights->bonusOffset;
                        bonus->quake = bonus->quake->next;
                        break;
                    }
                    case 2:
                    case 7:
                        nextState = 5;
                        break;
                    case 3: {
                        casSlotLoop_t *node = bonus->ringPos;
                        casSlotLoop_t *end = bonus->quake;
                        s32 count = 3;
                        do {
                            node->bonus = 0;
                            node = node->next;
                            bonus->ringPos = node;
                            end = end->next;
                            bonus->quake = end;
                        } while (--count);
                        bonus->note = 0x5208;
                        break;
                    }
                    case 4:
                        if (bonus->state >= 2) {
                            bonus->state = 1;
                            sndPlayCasinoSe(0x520F);
                        }
                        break;
                    case 5:
                        if (bonus->state < 8) {
                            bonus->state++;
                            sndPlayCasinoSe(0x520B);
                        }
                        break;
                    case 6: {
                        casSlotLoop_t *node = bonus->ringPos;
                        casSlotLoop_t *end = bonus->quake;
                        s32 count = 2;
                        do {
                            casSlotLoop_t *next = node->next;
                            node->bonus = 0;
                            node = next;
                            bonus->ringPos = next;
                            end = end->next;
                            bonus->quake = end;
                        } while (--count);
                        bonus->note = 0x5208;
                        break;
                    }
                    }
                    casSlotState = nextState;
                    casCoinWork->entries[2].remain = 0;
                    casCoinWork->entries[2].shown = casCoinWork->entries[2].value;
                }
                break;
            }
            case 1: {
                s16 timer = call->owner - 1;
                if (call->flag) {
                    if (timer == 7) {
                        sndPlayCasinoSe(0x520D);
                    }
                } else if ((timer & 0xF) == 0xF) {
                    if (timer & 0x30) {
                        sndPlayCasinoSe(0x5206);
                    } else {
                        sndPlayCasinoSe(0x520D);
                    }
                }
                if (timer <= 0) {
                    call->drawValue = 0;
                }
                call->owner = timer;
                break;
            }
            }
            break;
        }

        case 4: {
            casSlotZallocWork_t *bonus = casSlotZallocWork;
            u16 *rate = &bngCallWork->timer;
            casSlotMainPtrO_t *lights = casSlotMainPtrO;
            bngCalledBalls_t *called = bngCalledBalls;
            if (bonus->busy) {
                break;
            }
            if (sysPadCheckTrigger(0x8000) || sysPadCheckTrigger(0x1000) ||
                sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000)) {
                if (!bonus->flag) {
                    bonus->flag = 1;
                    if (bonus->payoutState == 2 && bonus->flags >= 16) {
                        bonus->flags = 16;
                    }
                }
            }
            switch (bonus->payoutState) {
            case 0:
                bonus->count = 0;
                bonus->payoutNode = bonus->quake;
                if (lights->state == 0) {
                    casSlotAnimatePayout(500, 192);
                } else if (lights->state == 9) {
                    casSlotAnimatePayout(50000, 192);
                } else {
                    bonus->payoutState = 1;
                    break;
                }
                bonus->flags = 128;
                sndPlayCasinoSe(0x5207);
                bonus->payoutState = 3;
                break;
            case 1: {
                s16 count = bonus->count;
                s16 limit = bonus->state;
                if (count < limit) {
                    casSlotLoop_t *node = bonus->payoutNode;
                    do {
                        if ((s16)node->bonus > 0) {
                            s16 prize;
                            u32 value;
                            bonus->payoutStarted = 1;
                            node->flag = 1;
                            prize = 7 - bonus->payoutNode->bonus;
                            *rate = prize;
                            value = casSlotPayoutRates[prize - 1] * casCoinWork->entries[1].value;
                            called->slotRates[prize - 1] = value;
                            casSlotAnimatePayout(value, bonus->flag ? 16 : 120);
                            sndPlayCasinoSe(0x5207);
                            bonus->payoutState = 2;
                            bonus->flags = bonus->flag ? 8 : 64;
                            goto updateReels;
                        }
                        count++;
                        node = node->next;
                        bonus->payoutNode = node;
                        bonus->count = count;
                    } while (count < limit);
                }
                if (!bonus->payoutStarted && bonus->bonusLayout && lights->state == 5) {
                    casSlotAnimatePayout(100000, 192);
                    bonus->flags = 128;
                    sndPlayCasinoSe(0x5207);
                    bonus->payoutState = 3;
                } else {
                    bonus->payoutState = 4;
                }
                break;
            }
            case 2: {
                s16 timer = bonus->flags;
                if (bonus->flag) {
                    if (timer == 7) {
                        sndPlayCasinoSe(0x520E);
                    }
                } else if (timer & 0x10) {
                    if (timer & 0x30) {
                        sndPlayCasinoSe(0x520A);
                    } else {
                        sndPlayCasinoSe(0x520E);
                    }
                }
                if (timer <= 0) {
                    casSlotLoop_t *node = bonus->payoutNode;
                    node->flag = 0;
                    node->bonus = 0;
                    j_memcpy(bngCalledBalls->slotRates, casSlotPayoutRates, sizeof(casSlotPayoutRates));
                    *rate = 0;
                    bonus->flags = timer;
                    bonus->payoutState = 1;
                    bonus->payoutNode = bonus->payoutNode->next;
                    bonus->count++;
                } else {
                    bonus->flags = timer;
                }
                break;
            }
            case 3: {
                s16 timer = bonus->flags;
                if (timer & 0x10) {
                    if (timer & 0x30) {
                        sndPlayCasinoSe(0x520A);
                    } else {
                        sndPlayCasinoSe(0x520E);
                    }
                }
                lights->lamps[lights->state].frames = bonus->flags & 8 ? 0x30 : 0xB0;
                if (timer <= 0) {
                    bonus->payoutState = 4;
                }
                bonus->flags = timer;
                break;
            }
            case 4:
                bonus->payoutState = 0;
                bonus->flag = 0;
                bonus->payoutNode = NULL;
                casCoinWork->entries[2].remain = 0;
                casCoinWork->entries[2].shown = casCoinWork->entries[2].value;
                bonus->count = 0;
                if (bonus->payoutStarted) {
                    bonus->state = 1;
                    bonus->payoutStarted = 0;
                }
                bonus->bonusLayout = bonus->state == 8;
                goto finishPayout;
            }
            break;
        }

        case 5: {
            casSlotZallocWork_t *bonus = casSlotZallocWork;
            if (bonus->busy) {
                break;
            }
            switch (bonus->payoutState) {
            case 0:
                bonus->payoutState = 2;
                bonus->payoutNode = bonus->quake;
                bonus->count = 0;
                /* fall through */
            case 1: {
                s16 count = bonus->count;
                if (count < 8) {
                    casSlotLoop_t *node = bonus->payoutNode;
                    do {
                        s16 level = node->bonus;
                        if (level > 0) {
                            bonus->level = level;
                            bonus->payoutY = count * 16 + 96;
                            bonus->payoutTimer = 16;
                            node->flag = 0;
                            node->bonus = 0;
                            sndPlayCasinoSe(0x5210);
                            bonus->payoutState = 2;
                            goto updateReels;
                        }
                        count++;
                        node = node->next;
                        bonus->payoutNode = node;
                        bonus->count = count;
                    } while (count < 8);
                }
                bonus->payoutState = 3;
                break;
            }
            case 2: {
                s16 timer = bonus->payoutTimer - 1;
                bonus->payoutTimer = timer;
                if (timer <= 0) {
                    bonus->payoutState = 1;
                    bonus->payoutNode = bonus->payoutNode->next;
                    bonus->count++;
                }
                break;
            }
            case 3:
                bonus->payoutState = 0;
                bonus->payoutY = 0;
                bonus->payoutNode = NULL;
                bonus->count = 0;
                bonus->payoutTimer = 0;
                bonus->level = 0;
                goto finishPayout;
            }
            break;
        }

        case 6: {
            s32 winnings = casCoinWork->entries[2].value;
            s32 coins = casCoinWork->entries[0].value;
            s32 transfer = 1;
            if (!sysPadCheckHeld(0xF000)) {
                casSlotMainLoopFlagH[0] = 1;
            }
            if (sysPadCheckHeld(0xF000) && casSlotMainLoopFlagH[0]) {
                s32 digits;
                for (digits = (winnings - 1) / 10; digits != 0; digits /= 10) {
                    transfer *= 10;
                }
            }
            winnings -= transfer;
            coins += transfer;
            coins = coins < 9999999 ? coins : 9999999;
            casCoinWork->entries[0].shown = coins;
            casCoinWork->entries[0].remain = 0;
            casCoinWork->entries[2].value = winnings;
            casCoinWork->entries[2].remain = 0;
            casCoinWork->entries[0].value = coins;
            casCoinWork->entries[2].shown = winnings;
            if (winnings <= 0) {
                sndStopCasinoSe(0x520C);
                casSlotMainLoopFlagH[0] = 0;
                casCoinWork->entries[1].value = 0;
                casCoinWork->entries[1].remain = 0;
                casCoinWork->entries[1].shown = 0;
                casSlotState = 7;
                *casSlotMainPtrP = 45;
            }
            break;
        }

        case 7:
            if (--*casSlotMainPtrP <= 0) {
                casSlotMainPtrO_t *lights = casSlotMainPtrO;
                casSlotMainPtrN_t *banner;
                lights->state = -1;
                lights->bonusOffset = 0;
                lamp = lights->lamps;
                for (i = 0; i != 10; i++, lamp++) {
                    lamp->frames = 30;
                }
                banner = casSlotMainPtrN;
                banner->count = -0x5A0000;
                banner->spriteY = 0x800000;
                banner->bannerSpeed = 0x120000;
                banner->extraShown = 0;
                banner->flag = 1;
                banner->bannerState = 0;
                banner->fadeState = 0;
                banner->bounceDir = 0;
                banner->dimAlpha = 0;
                banner->spriteAlpha = 0;
                if (casCoinWork->entries[0].value > 0 && !*bngResultPanelFlag) {
                    *bngResultPanelFlag = 1;
                }
                casSlotMainLoopFlagE = 0;
                casSlotState = 0;
            }
            break;

        default:
            done = 1;
            break;
        }

        goto updateReels;

finishPayout:
        if (casCoinWork->entries[2].value > 0) {
            sndPlayCasinoSe(0x520C);
            casSlotState = 6;
        } else {
            pkrCoinCounter_t *bet = &casCoinWork->entries[1];
            casSlotState = 7;
            bet->value = 0;
            bet->remain = 0;
            bet->shown = 0;
            *casSlotMainPtrP = 45;
        }

updateReels:
        reel = casSlotMainPtrR;
        result = casSlotMainPtrM;
        spin = casSlotMainPtrK;
        for (i = 0; i != 9; i++, reel++, result++) {
            switch (reel->state) {
            case 1:
                reel->speed += 0x4000;
                if (reel->speed > 0x100000) {
                    reel->speed = 0x100000;
                    reel->state = 2;
                }
                break;
            case 2: {
                s16 timer = reel->spinTimer - 1;
                reel->spinTimer = timer;
                if (timer <= 0) {
                    reel->state = 3;
                }
                break;
            }
            case 3:
                reel->speed -= 0x1000;
                if (reel->speed <= 0x30000) {
                    if ((s16)reel->stopDistance > 0) {
                        reel->state = 4;
                    } else {
                        reel->state = 5;
                        spin->timer--;
                        casSlotReelStopSound(result);
                    }
                }
                break;
            case 4: {
                s16 distance;
                reel->speed -= 0x1000;
                if (reel->speed < 0x20000) {
                    reel->speed = 0x20000;
                }
                distance = reel->stopDistance - 1;
                reel->stopDistance = distance;
                if (distance <= 0) {
                    reel->state = 6;
                    spin->timer--;
                    casSlotReelStopSound(result);
                }
                break;
            }
            case 5: {
                s16 distance = reel->stopDistance;
                reel->speed = casSlotMainLoopBufE[distance];
                reel->stopDistance = ++distance;
                if (distance >= 19) {
                    reel->stopDistance = 0;
                    reel->pos &= 0xFFFF0000;
                    reel->state = 0;
                }
                break;
            }
            case 6: {
                s16 distance = reel->stopDistance;
                reel->speed = casSlotMainLoopBufD[distance];
                reel->stopDistance = ++distance;
                if (distance >= 23) {
                    reel->stopDistance = 0;
                    reel->pos &= 0xFFFF0000;
                    reel->state = 0;
                }
                break;
            }
            }
            if (reel->state != 0) {
                reel->pos = (reel->pos + reel->speed) & 0x3FFFFFF;
            }
        }
        sysWaitFrame(0);
    }
    if (!done) {
        goto frame;
    }

    sysGameWork.delta = casCoinWork->entries[0].value;
    sysGameWork.jackpot = casCoinWork->entries[3].value;
}
#else
INCLUDE_ASM(casSlotMainLoop);
#endif

INCLUDE_DATA(casSlotPatternWeights);
INCLUDE_DATA(casSlotSymbolWeights);
INCLUDE_DATA(casSlotCountWeights);
INCLUDE_DATA(casSlotDrawValueE);
INCLUDE_DATA(casSlotRollSpinEndB);
INCLUDE_DATA(casSlotRollSpinEndBUnused);
INCLUDE_DATA(casSlotRollSpinEndBUnusedB);
INCLUDE_DATA(casSlotRollSpinEndBUnusedC);
INCLUDE_DATA(casSlotRollSpinEndBUnusedD);
INCLUDE_DATA(casSlotRollSpinEndBUnusedE);
INCLUDE_DATA(casSlotRollSpinEndBUnusedF);
INCLUDE_DATA(casSlotRollSpinEndBUnusedG);
INCLUDE_DATA(casSlotRollSpinEndBUnusedH);
INCLUDE_DATA(casSlotRollSpinBufC);
INCLUDE_DATA(casSlotDrawBufC);
INCLUDE_DATA(casSlotMainLoopBufC);
INCLUDE_DATA(casSlotRollSpinValueC);
INCLUDE_DATA(casSlotRollSpinBuf);
INCLUDE_DATA(casSlotRollSpinValueD);
INCLUDE_DATA(casSlotRollSpinBufB);
INCLUDE_DATA(casSlotMainLoopBufD);
INCLUDE_DATA(casSlotMainLoopBufE);
INCLUDE_DATA(casSlotMainLoopBufF);
INCLUDE_DATA(casSlotTableSettings);
INCLUDE_DATA(D_08C4CF58);
INCLUDE_DATA(casBingoHelpJackpot_FourthBall);
INCLUDE_DATA(casBingoHelpTitle_Jackpot);
INCLUDE_DATA(casBingoHelpDoubleUp_Payout);
INCLUDE_DATA(casBingoHelpDoubleUp_Buttons);
INCLUDE_DATA(casBingoHelpDoubleUp_Intro);
INCLUDE_DATA(casBingoHelpTitle_DoubleUp);
INCLUDE_DATA(casBingoHelpRule_DoubleUp);
INCLUDE_DATA(casBingoHelpRule_Draw);
INCLUDE_DATA(casBingoHelpRule_Cards);
INCLUDE_DATA(casBingoHelpRule_Bet);
INCLUDE_DATA(casBingoHelpRule_Intro);
INCLUDE_DATA(casHelpPageTable_3Data);
INCLUDE_DATA(casSlotHelpHand_100000Coins);
INCLUDE_DATA(casSlotHelpHand_TakeTwoSteps);
INCLUDE_DATA(casSlotHelpHand_FrameDefault);
INCLUDE_DATA(casSlotHelpHand_Wipe);
INCLUDE_DATA(casSlotHelpHand_500Coins);
INCLUDE_DATA(casSlotHelpHand_Intro);
INCLUDE_DATA(casSlotHelpTitle_StarHands);
INCLUDE_DATA(casSlotHelpRule_GaugeFrame);
INCLUDE_DATA(casSlotHelpRule_Spin);
INCLUDE_DATA(casSlotHelpRule_Coins);
INCLUDE_DATA(casSlotHelpRule_Intro);
INCLUDE_DATA(casHelpPageTable_2Data);
INCLUDE_DATA(casBlackjackHelpHand_OneToSix);
INCLUDE_DATA(casBlackjackHelpHand_AceJackTheta);
INCLUDE_DATA(casBlackjackHelpHand_TripleSeven);
INCLUDE_DATA(casBlackjackHelpHand_AceJackSuited);
INCLUDE_DATA(casBlackjackHelpHand_SevenCards);
INCLUDE_DATA(casBlackjackHelpHand_SixCards);
INCLUDE_DATA(casBlackjackHelpHand_BlackJack);
INCLUDE_DATA(casBlackjackHelpHand_Win);
INCLUDE_DATA(casBlackjackHelpHand_Intro);
INCLUDE_DATA(casBlackjackHelpTitle_Hands);
INCLUDE_DATA(casBlackjackHelpStand_Auto);
INCLUDE_DATA(casBlackjackHelpStand_Intro);
INCLUDE_DATA(casBlackjackHelpTitle_Stand);
INCLUDE_DATA(casBlackjackHelpSplit_NoBlackJack);
INCLUDE_DATA(casBlackjackHelpSplit_CoinLimit);
INCLUDE_DATA(casBlackjackHelpSplit_Intro);
INCLUDE_DATA(casBlackjackHelpTitle_Split);
INCLUDE_DATA(casBlackjackHelpDoubleDown_Payout);
INCLUDE_DATA(casBlackjackHelpDoubleDown_Intro);
INCLUDE_DATA(casBlackjackHelpTitle_DoubleDown);
INCLUDE_DATA(casBlackjackHelpRule_Tie);
INCLUDE_DATA(casBlackjackHelpRule_DealerTurn);
INCLUDE_DATA(casBlackjackHelpRule_AutoStand);
INCLUDE_DATA(casBlackjackHelpRule_CardValues);
INCLUDE_DATA(casBlackjackHelpRule_HitStand);
INCLUDE_DATA(casBlackjackHelpRule_Deal);
INCLUDE_DATA(casBlackjackHelpRule_ManualAuto);
INCLUDE_DATA(casBlackjackHelpRule_Bet);
INCLUDE_DATA(casBlackjackHelpRule_Intro);
INCLUDE_DATA(casHelpPageTable_1Data);
INCLUDE_DATA(casPokerHelpJackpot_RoyalFlush);
INCLUDE_DATA(casPokerHelpTitle_Jackpot);
INCLUDE_DATA(casPokerHelpHand_WildRoyalFlush);
INCLUDE_DATA(casPokerHelpHand_StraightFlush);
INCLUDE_DATA(casPokerHelpHand_FullHouse);
INCLUDE_DATA(casPokerHelpHand_Straight);
INCLUDE_DATA(casPokerHelpHand_TwoPair);
INCLUDE_DATA(casPokerHelpHand_Intro);
INCLUDE_DATA(casPokerHelpTitle_Hands);
INCLUDE_DATA(casPokerHelpRule_Payout);
INCLUDE_DATA(casPokerHelpRule_HoldCards);
INCLUDE_DATA(casPokerHelpRule_Intro);
INCLUDE_DATA(casHelpPageTable_0Data);
INCLUDE_DATA(casHelpTitle_Bingogeemu);
INCLUDE_DATA(casHelpTitle_Surottomashin);
INCLUDE_DATA(casHelpTitle_Burakkujakku);
INCLUDE_DATA(casHelpTitle_Pookaa);
INCLUDE_DATA(casHelpWork);

#ifdef NON_MATCHING
/* 50 aligned diffs: picture-loop layout, callback/global registers, and coin/meter store scheduling */
void casSlotMain(s32 a1)
{
    u32 *pictureFile;
    u32 pictureSize;
    s32 *picture;
    s32 index;
    casCoinMoveWork_t *move;
    casCoinWork_t *coins;
    pkrCoinCounter_t *bet, *win, *rate;
    s32 delta, jackpot;
    casSlotSettings_t *settings;
    s32 table;
    s32 baseCountWeightRow, countWeightRow;
    s32 baseSymbolWeightRow, symbolWeightRow;
    const u8 *weight;
    u8 *lottery;
    casSlotMainPtrR_t *reel;
    casSlotMainPtrN_t *panel;
    bngCallWork_t *call;
    casSlotLoop_t *ring;
    casSlotLoop_t *node;
    casSlotZallocWork_t *meter;
    casSlotMainPtrO_t *payout;
    casSlotRollSpinWork_t *lamp;
    u32 sound;

    casSlotMainPtrR = sysMemZalloc(9 * sizeof(*casSlotMainPtrR));
    casSlotMainPtrM = sysMemZalloc(9 * sizeof(*casSlotMainPtrM));
    bngResultPanelFlag = sysMemZalloc(sizeof(*bngResultPanelFlag));
    casSlotMainPtrN = sysMemZalloc(sizeof(*casSlotMainPtrN));
    casSlotMainPtrL = sysMemZalloc(sizeof(*casSlotMainPtrL));
    bngCallWork = sysMemZalloc(sizeof(*bngCallWork));
    casSlotMainValueB = sysMemZalloc(8);
    casSlotMainPtrO = sysMemZalloc(sizeof(*casSlotMainPtrO));
    casSlotMainPtrJ = sysMemZalloc(12 * sizeof(*casSlotMainPtrJ));
    casSlotZallocWork = sysMemZalloc(sizeof(*casSlotZallocWork));
    casSlotMainPtrK = sysMemZalloc(sizeof(*casSlotMainPtrK));
    casSlotSettings = sysMemZalloc(sizeof(*casSlotSettings));
    casCoinWork = sysMemZalloc(sizeof(*casCoinWork));
    casSlotMainPtrQ = sysMemZalloc(8 * sizeof(*casSlotMainPtrQ));
    casSlotCountLottery = sysMemZalloc(256);
    casSlotSymbolLottery = sysMemZalloc(256);
    casSlotPatternLottery = sysMemZalloc(256);
    casSlotMainPtrP = sysMemZalloc(sizeof(*casSlotMainPtrP));
    bngCalledBalls = sysMemZalloc(sizeof(casSlotPayoutRates));
    casCoinMoveWork = sysMemZalloc(sizeof(*casCoinMoveWork));

    sysFlushStart();
    sysReopenPack();
    casResetScreen();
    casLoadTextures();
    for (picture = casSlotBuf; picture != casSlotBuf + 2; ++picture) {
        if (*picture != 0) {
            drawFreePicture(*picture);
            *picture = 0;
        }
    }
    fileLoadByIdWait(2007, &pictureFile, &pictureSize, 0, 0x79780);
    picture = casSlotBuf;
    for (index = 0; index < 2; ++index, ++picture) {
        s32 slot = drawFindFreePictureSlot();
        *picture = slot;
        drawLoadPictureFile(pictureFile, slot, index);
    }
    fileFreeBuf(pictureFile);
    casHelpInit(2, 10);
    sndLoadCasinoBank(2);
    sysFlushPendingFrames();
    sysCallbackRemove(casSlotDrawCallback);
    sysCallbackAdd(casSlotDrawCallback, 0);

    j_memset(casCoinWork, 0, sizeof(*casCoinWork));
    coins = casCoinWork;
    move = casCoinMoveWork;
    bet = &coins->entries[1];
    win = &coins->entries[2];
    rate = &coins->entries[3];
    coins->entries[2].value = 0;
    coins->entries[1].value = 0;
    win->shown = 0;
    bet->shown = 0;
    win->remain = 0;
    bet->remain = 0;
    delta = sysGameWork.delta;
    coins->entries[0].remain = 0;
    coins->entries[0].shown = delta;
    coins->entries[0].value = delta;
    jackpot = sysGameWork.jackpot;
    move->flag = 0;
    coins->entries[3].value = jackpot;
    rate->shown = jackpot;
    rate->remain = 0;
    menuMoveStart(&move->countBoxMove, -105, 0, 0, 0, 1, 12, 4);
    menuMoveStart(&move->coinBoxMove, -110, 0, 0, 0, 1, 12, 4);
    menuMoveStart(&move->move, -100, 0, 0, 0, 1, 12, 4);
    menuMoveStart(&move->betPromptMove, -100, 0, 0, 0, 1, 12, 4);

    settings = casSlotSettings;
    j_memset(settings, 0, sizeof(*settings));
    table = fldLocation.casTableNo;
    if (table <= 0) {
        fldLocation.casTableNo = 1;
        table = 1;
    } else if (table >= 9) {
        fldLocation.casTableNo = 8;
        table = 8;
    }
    baseCountWeightRow = (casSlotTableSettings + table)[-1];
    if (table == 1 && (sysGameWork.flags[27] & 0x100000)) {
        countWeightRow = 7;
    } else {
        countWeightRow = 0;
        if (baseCountWeightRow >= 0) {
            countWeightRow = baseCountWeightRow < 7 ? baseCountWeightRow : 7;
        }
    }
    settings->countWeightRow = countWeightRow;
    baseSymbolWeightRow = (datGetMemberLuck(1) - 1) / 20;
    symbolWeightRow = 0;
    if (baseSymbolWeightRow >= 0) {
        symbolWeightRow = baseSymbolWeightRow < 4 ? baseSymbolWeightRow : 4;
    }
    settings->symbolWeightRow = symbolWeightRow;

    lottery = casSlotCountLottery;
    weight = &casSlotCountWeights[casSlotSettings->countWeightRow * 9];
    for (index = 0; index != 9; ++index, ++weight) {
        if (*weight != 0) {
            j_memset(lottery, index, *weight);
            lottery += *weight;
        }
    }
    lottery = casSlotSymbolLottery;
    weight = &casSlotSymbolWeights[casSlotSettings->symbolWeightRow * 8];
    index = 0;
    do {
        s32 count = *weight;
        if (count != 0) {
            ++index;
            j_memset(lottery, index, count);
            lottery += *weight;
        } else {
            ++index;
        }
        ++weight;
    } while (index < 8);
    lottery = casSlotPatternLottery;
    weight = casSlotPatternWeights;
    for (index = 0; index < 4; ++index, ++weight) {
        if (*weight != 0) {
            j_memset(lottery, index, *weight);
            lottery += *weight;
        }
    }

    reel = casSlotMainPtrR;
    for (index = 0; index < 9; ++index, ++reel) {
        reel->pos = (sysRand() & 31) << 21;
        reel->speed = 0;
        reel->x = 175 + (index % 3) * 43;
        reel->y = 110 + (index / 3) * 43;
        reel->spinTimer = 0;
        reel->stopDistance = 0;
        reel->state = 0;
    }
    j_memset(casSlotMainPtrM, 0, 9 * sizeof(*casSlotMainPtrM));
    j_memset(bngResultPanelFlag, 0, sizeof(*bngResultPanelFlag));
    panel = casSlotMainPtrN;
    coins = casCoinWork;
    panel->count = -0x5A0000;
    panel->spriteY = 0x800000;
    panel->bannerSpeed = 0x120000;
    delta = coins->entries[0].value;
    panel->extraShown = 0;
    panel->flag = 1;
    panel->bannerState = 0;
    panel->fadeState = 0;
    panel->bounceDir = 0;
    panel->spriteAlpha = 0;
    panel->dimAlpha = 0;
    if (delta > 0 && *bngResultPanelFlag == 0) {
        *bngResultPanelFlag = 1;
    }
    call = bngCallWork;
    call->number = -1;
    *casSlotMainPtrL = 0;
    call->drawValue = 0;
    call->flag = 0;
    ring = casSlotMainPtrJ;
    call->owner = 0;
    call->timer = 0;
    meter = casSlotZallocWork;
    j_memset(ring, 0, 12 * sizeof(*ring));
    node = ring;
    index = 11;
    do {
        node->next = node + 1;
        ++node;
    } while (--index != 0);
    node->next = ring;
    meter->busy = 0;
    meter->payoutState = 0;
    meter->payoutStarted = 0;
    meter->bonusLayout = 0;
    meter->flag = 0;
    meter->ringPos = &ring[8];
    meter->state = 1;
    meter->meterPos = 20;
    meter->note = 0;
    meter->quakeData = meter->quake = ring;
    meter->payoutNode = NULL;
    meter->level = meter->payoutY = meter->payoutTimer = meter->flags =
        meter->shakeTimer = meter->shakeY = meter->count = 0;
    j_memcpy(bngCalledBalls, casSlotPayoutRates, sizeof(casSlotPayoutRates));
    payout = casSlotMainPtrO;
    payout->state = -1;
    lamp = payout->lamps;
    payout->bonusOffset = 0;
    index = 10;
    do {
        lamp->frames = 30;
        ++lamp;
    } while (--index != 0);
    casSlotState = 0;
    sound = 0x5200;
    casSlotMainLoopFlagE = 0;
    drawFadeInBlack(64);
    drawFadeWait();
    casSlotMainLoop();
    drawFadeOutBlack(64);
    drawFadeWait();
    for (; sound != 0x5211; ++sound) {
        sndStopCasinoSe(sound);
    }
    sndFreeFieldBank();
    casHelpFree();
    casFreeTextures();

    picture = casSlotBuf;
    sysMemFree(casSlotMainPtrR);
    sysMemFree(casSlotMainPtrM);
    sysMemFree(bngResultPanelFlag);
    sysMemFree(casSlotMainPtrN);
    sysMemFree(casSlotMainPtrL);
    sysMemFree(bngCallWork);
    sysMemFree(casSlotMainValueB);
    sysMemFree(casSlotMainPtrO);
    sysMemFree(casSlotMainPtrJ);
    sysMemFree(casSlotZallocWork);
    sysMemFree(casSlotMainPtrK);
    sysMemFree(casSlotSettings);
    sysMemFree(casCoinWork);
    sysMemFree(casSlotMainPtrQ);
    sysMemFree(casSlotCountLottery);
    sysMemFree(casSlotSymbolLottery);
    sysMemFree(casSlotPatternLottery);
    sysMemFree(casSlotMainPtrP);
    sysMemFree(bngCalledBalls);
    sysMemFree(casCoinMoveWork);
    for (; picture != casSlotBuf + 2; ++picture) {
        if (*picture != 0) {
            drawFreePicture(*picture);
            *picture = 0;
        }
    }
    sysCallbackRemove(casSlotDrawCallback);
}
#else
INCLUDE_ASM(casSlotMain);
#endif

INCLUDE_ASM(casHelpFree);

INCLUDE_DATA(lit_F51_08c12740);
INCLUDE_DATA(lit_Fm255_08c12744);
INCLUDE_DATA(lit_F40_08c12748);
INCLUDE_DATA(lit_F15_08c1274c);
INCLUDE_DATA(lit_F25_08c12750);
INCLUDE_DATA(lit_F480_08c12754);
INCLUDE_DATA(lit_F83_08c12758);

#ifdef NON_MATCHING
/* two initial stores exchange order; a2/a3 register swap (25 words differ) */
void casHelpInit(s32 index, s32 layer)
{
    void *pack;
    u32 size;
    casHelpWork_t *help = sysMemZalloc(sizeof(*help));
    casHelpInit_t *pages = casHelpPageTable[index];
    casHelpInit_t *page = pages;
    casHelpInitTable_t *tab;
    s32 i = 0;

    help->layer = layer;
    casHelpWork = help;
    help->index = index;
    help->blinkTimer = 0;
    help->percent = 0;
    help->bgPercent = 0;
    help->panelPercent = 0;
    help->state = 0;
    help->init = pages;
    help->arrowTimer[0] = 0;
    help->arrowTimer[1] = 0;
    do {
        if ((page++)->title == NULL) {
            break;
        }
    } while (++i != 8);
    help->count = i;
    tab = help->initTable;
    if (i > 0) {
        f32 y = lit_F51_08c12740;
        f32 x = lit_Fm255_08c12744;
        f32 targetX = lit_F40_08c12748;
        f32 speed = lit_F15_08c1274c;
        f32 gap = lit_F25_08c12750;
        page = help->init;
        i = 0;
        do {
            tab->delay = i++;
            tab->x = y;
            tab->targetY = y;
            y += gap;
            tab->text = (page++)->title;
            tab->posX = x;
            tab->targetX = targetX;
            tab->speed = speed;
            tab++;
        } while (i < help->count);
    }
    help->cursor = -1;
    help->panelX = lit_F480_08c12754;
    help->panelY = lit_F83_08c12758;
    for (i = 0; i < 7; i++) {
        if (casHelpWork->pictureSlots[i] != 0) {
            drawFreePicture(casHelpWork->pictureSlots[i]);
            casHelpWork->pictureSlots[i] = 0;
        }
    }
    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(0x7D5, &pack, &size, 0, 0x100B0) != 1);
    i = 0;
    do {
        casHelpWork_t *work = casHelpWork;
        work->pictureSlots[i] = drawFindFreePictureSlot();
        drawLoadPictureFile(pack, casHelpWork->pictureSlots[i], i);
    } while (++i != 7);
    fileFreeBuf(pack);
    sysWaitFrame(7);
}
#else
INCLUDE_ASM(casHelpInit);
#endif

INCLUDE_DATA(casHelpTitleTable);
INCLUDE_DATA(casHelpPageTable);
INCLUDE_DATA(casHelpPageTable_3);
INCLUDE_DATA(casBingoHelpLines_Jackpot);
INCLUDE_DATA(casBingoHelpLines_DoubleUp);
INCLUDE_DATA(casBingoHelpLines_Rules);
INCLUDE_DATA(casHelpPageTable_2);
INCLUDE_DATA(casSlotHelpLines_StarHands);
INCLUDE_DATA(casSlotHelpLines_Rules);
INCLUDE_DATA(casHelpPageTable_1);
INCLUDE_DATA(casBlackjackHelpLines_Hands);
INCLUDE_DATA(casBlackjackHelpLines_Stand);
INCLUDE_DATA(casBlackjackHelpLines_Split);
INCLUDE_DATA(casBlackjackHelpLines_DoubleDown);
INCLUDE_DATA(casBlackjackHelpLines_Rules);
INCLUDE_DATA(casHelpPageTable_0);
INCLUDE_DATA(casPokerHelpLines_Jackpot);
INCLUDE_DATA(casPokerHelpLines_Hands);
INCLUDE_DATA(casPokerHelpLines_Rules);

drawCmd_t *casHelpDraw(void)
{
    casHelpWork_t *help = casHelpWork;
    casHelpInitTable_t *tab;
    u32 layer = help->layer;
    u32 tabLayer, panelLayer;
    s32 timer, phase, blink, glow, state, i, arrowTimer, arrowX;
    u32 color, lineColors[2];
    f32 panelX, panelY;
    s16 y, right;

    timer = help->blinkTimer + 1;
    help->blinkTimer = timer;
    if (timer >= 720) {
        help->blinkTimer = 0;
    }
    phase = help->blinkTimer % 60;
    if (phase < 30) {
        blink = phase * 100 / 30;
    } else {
        blink = 100 - (phase * 100 - 3000) / 30;
    }
    color = (u32)(help->percent * 22440 / 10000) << 24;
    menuDrawRect(layer, 0, 0, 480, 272, color, color, color, color);

    if (casHelpWork->state == 0 || casHelpWork->state == 5) {
        drawCmdCreateSprite(casGetTexture(6), layer, -1, 136.0f, 0.0f, 40.0f, 16.0f, 12.0f, 249.0f);
        drawCmdCreateSpriteDstAlpha(casGetTexture(6), layer, ((u32)(blink * 255 / 100) << 24) | 0xFFFFFF,
                                    136.0f, 0.0f, 40.0f, 16.0f, 12.0f, 249.0f);
    }
    help = casHelpWork;
    state = help->state;
    if (state == 0) {
        return drawCmdCreateSprite(casGetTexture(1), layer, -1, 168.0f, 144.0f, 32.0f, 16.0f, 51.0f, 249.0f);
    }
    if (state == 5) {
        drawCmdCreateSprite(casGetTexture(1), layer, -1, 200.0f, 112.0f, 40.0f, 16.0f, 51.0f, 249.0f);
    }

    help = casHelpWork;
    timer = help->blinkTimer % 60;
    tabLayer = help->layer;
    tab = help->initTable;
    if (timer < 30) {
        glow = timer * 75 / 30 + 25;
    } else {
        glow = 100 - (timer * 75 - 2250) / 30;
    }
    for (i = 0; i < help->count; i++, tab++) {
        if (i != help->cursor) {
            drawCmdCreateSpriteDstAlpha(help->valueC, tabLayer, 0x7F585858, 0.0f, 0.0f, 255.0f, 20.0f,
                                        tab->posX, tab->x);
            fontDrawStrDrawB(tab->text, (s16)(s32)(tab->posX + 27.0f), (s16)(s32)(tab->x + 3.0f),
                             14, 14, tabLayer, 0xFF525252, -1, 20);
        }
        help = casHelpWork;
    }
    if (help->cursor != -1) {
        tab = &help->initTable[help->cursor];
        drawCmdCreateSpriteDstAlpha(help->valueC, tabLayer, 0x7F797979, 0.0f, 0.0f, 255.0f, 20.0f, tab->posX, tab->x);
        drawCmdCreateSpriteDstAlpha(casHelpWork->valueE, tabLayer, 0x33FFFFFF, 0.0f, 0.0f, 255.0f, 20.0f, tab->posX, tab->x);
        drawCmdCreateSpriteDstAlpha(casHelpWork->valueD, tabLayer, 0x7FFFFFFF, 0.0f, 0.0f, 255.0f, 20.0f, tab->posX, tab->x);
        drawCmdCreateSpriteDstAlpha(casHelpWork->valueD, tabLayer, ((u32)(glow * 255 / 100) << 24) | 0xFFFFFF,
                                    0.0f, 0.0f, 255.0f, 20.0f, tab->posX, tab->x);
        if (casHelpWork->state != 11) {
            fontDrawStrDrawB(tab->text, (s16)(s32)(tab->posX + 27.0f), (s16)(s32)(tab->x + 3.0f),
                             14, 14, tabLayer, 0xFFA0A0A0, -1, 20);
        } else {
            u32 slideLayer = casHelpWork->layer;
            for (i = 0; i != 2; i++) {
                help = casHelpWork;
                fontDrawStrSpaced(help->initTable[help->slide[i].index].text,
                                  (s16)(s32)help->slide[i].x, (s16)(s32)help->slide[i].y,
                                  14, 14, slideLayer, 0xFFA0A0A0, -1, 20, 1, 40, 295);
            }
        }
    }

    help = casHelpWork;
    arrowTimer = help->arrowTimer[0];
    arrowX = 18 + casHelpArrowPhase(arrowTimer);
    if (help->cursor != 0) {
        goto leftActive;
    }
    drawCmdCreateSpriteDstAlpha(help->valueG, layer, ((u32)(help->panelPercent * 255 / 100) << 24) | 0xFFFFFF,
                                0.0f, 0.0f, 16.0f, 16.0f, (f32)arrowX, 50.0f);
rightSetup:
    help = casHelpWork;
    arrowTimer = help->arrowTimer[1];
    arrowX = 304 - casHelpArrowPhase(arrowTimer);
    if (help->cursor != help->count - 1) {
        f32 x = arrowX;
        drawCmdCreateSpriteDstAlpha(help->valueH, layer, ((u32)(help->panelPercent * 255 / 100) << 24) | 0xFFFFFF,
                                    16.0f, 0.0f, 16.0f, 16.0f, x, 50.0f);
        help = casHelpWork;
        drawCmdCreateSpriteDstAlpha(help->valueH, layer, ((u32)(blink * help->panelPercent * 255 / 20000) << 24) | 0xFFFFFF,
                                    16.0f, 0.0f, 16.0f, 16.0f, x, 50.0f);
    } else {
        drawCmdCreateSpriteDstAlpha(help->valueG, layer, ((u32)(help->panelPercent * 255 / 100) << 24) | 0xFFFFFF,
                                    16.0f, 0.0f, 16.0f, 16.0f, (f32)arrowX, 50.0f);
    }

    color = (u32)(casHelpWork->percent * 255 / 100) << 24;
    lineColors[0] = color | 0x191919;
    lineColors[1] = color | 0x0C0C0C;
    for (y = 0; y != 272; y++) {
        color = lineColors[y & 1];
        menuDrawLineDstAlpha(layer, 0, y, 480, y, color, color);
    }
    help = casHelpWork;
    panelLayer = help->layer;
    panelX = help->panelX;
    panelY = help->panelY;
    menuDrawRect(panelLayer, (s16)(s32)panelX, (s16)(s32)panelY, 480, 137,
                 0x995B5B5B, 0x99FFFFFF, 0x995B5B5B, 0x99FFFFFF);
    right = (s16)(s32)(panelX + 480.0f);
    for (i = 0; i != 137; i++) {
        y = (s16)(s32)(panelY + (f32)i);
        color = i & 1 ? 0xFF212121 : 0xFF101010;
        menuDrawLineDstAlpha(panelLayer, (s16)(s32)(panelX + 0.0f), y, right, y, color, color);
    }
    drawCmdCreateSprite(casHelpWork->valueF, panelLayer, 0x7F000000, 0.0f, 0.0f, 460.0f, 130.0f,
                        panelX + 10.0f, panelY + 3.0f);
    help = casHelpWork;
    if (help->cursor != -1 && help->panelX == 0.0f) {
        char *text = help->init[help->cursor].count[help->page];
        help->pageText = text;
        fontDrawStrDrawB(text, (s16)(s32)(panelX + 54.0f), (s16)(s32)(panelY + 12.0f),
                         14, 19, panelLayer, -1, -1, 156);
        menuDrawWaitIcon(panelLayer, 428, 196, -1, 0xFF939393);
    }
    help = casHelpWork;
    fontDrawStrDrawB(casHelpTitleTable[help->index], 23, 14, 14, 14, layer,
                     ((u32)(help->percent * 255 / 100) << 24) | 0x5EF9, -1, 20);
    help = casHelpWork;
    fontDrawStrDrawB(casHelpTitleTable[help->index], 23, 14, 14, 14, layer,
                     ((u32)(help->percent * 12750 / 10000) << 24) | 0x5EF9, -1, 20);
    help = casHelpWork;
    return drawCmdCreateSprite(help->pictures, layer, ((u32)(help->bgPercent * 255 / 100) << 24) | 0xFFFFFF,
                               0.0f, 0.0f, 165.0f, 139.0f, 315.0f, 132.0f);

leftActive:
    {
        f32 x = arrowX;
        drawCmdCreateSpriteDstAlpha(help->valueH, layer, ((u32)(help->panelPercent * 255 / 100) << 24) | 0xFFFFFF,
                                    0.0f, 0.0f, 16.0f, 16.0f, x, 50.0f);
        help = casHelpWork;
        drawCmdCreateSpriteDstAlpha(help->valueH, layer, ((u32)(blink * help->panelPercent * 255 / 20000) << 24) | 0xFFFFFF,
                                    0.0f, 0.0f, 16.0f, 16.0f, x, 50.0f);
    }
    goto rightSetup;
}

INCLUDE_DATA(lit_F40_08c127c0);
INCLUDE_DATA(lit_F15_08c127c4);
INCLUDE_DATA(lit_Fm255_08c127c8);
INCLUDE_DATA(lit_F51_08c127cc);
INCLUDE_DATA(lit_F8_08c127d0);
INCLUDE_DATA(lit_F480_08c127d4);
INCLUDE_DATA(lit_F83_08c127d8);
INCLUDE_DATA(lit_F32_08c127dc);
INCLUDE_DATA(lit_F67_08c127e0);
INCLUDE_DATA(lit_F54_08c127e4);
INCLUDE_DATA(lit_F295_08c127e8);
INCLUDE_DATA(lit_Fm170_08c127ec);
INCLUDE_DATA(casHelpUpdateValueB);

#ifdef NON_MATCHING
/* Switch table and float pools in non-data unit; block layout and scheduling (1149 words differ) */
void casHelpUpdate(void)
{
    if (sysPadCheckTrigger(1)) {
        s32 running = 1;
        casHelpWork_t *help;
        sndPlaySe(0, 0);
        help = casHelpWork;
        help->state = 1;
        do {
            s32 i;
            switch (help->state) {
            case 1:
                casHelpRaise(&help->percent, 10, 100);
                casHelpRaise(&help->bgPercent, 2, 15);
                help->state = 2;
                break;
            case 2: {
                s32 moving = casHelpRaise(&help->percent, 10, 100);
                moving |= casHelpRaise(&help->bgPercent, 2, 15);
                moving |= casHelpRaise(&help->openPercent, 10, 100);
                if (!moving) {
                    casHelpAimTabs(help, 1);
                    help->state = 3;
                    help->cursor = -1;
                }
                break;
            }
            case 3:
                if (!casHelpStepTabs(help)) {
                    help->state = 5;
                    help->cursor = 0;
                }
                break;
            case 4:
                if (!casHelpStepTabs(help)) {
                    help->state = 5;
                }
                break;
            case 5:
                if (sysPadCheckTrigger(0x10)) {
                    sndPlaySe(0, 2);
                    help = casHelpWork;
                    if (--help->cursor < 0) {
                        help->cursor = help->count - 1;
                    }
                } else if (sysPadCheckTrigger(0x40)) {
                    sndPlaySe(0, 2);
                    help = casHelpWork;
                    if (++help->cursor > help->count - 1) {
                        help->cursor = 0;
                    }
                } else if (sysPadCheckTrigger(0x2000)) {
                    casHelpInitTable_t *tab;
                    sndPlaySe(0, 0);
                    help = casHelpWork;
                    help->state = 6;
                    help->pageCount = casHelpPageCount(help->init[help->cursor].count);
                    help->page = 0;
                    casHelpAimTabs(help, 0);
                    tab = &help->initTable[help->cursor];
                    tab->speed = 8.0f;
                    tab->targetX = 40.0f;
                    tab->targetY = 51.0f;
                    tab->delay = 0;
                } else if (sysPadCheckTrigger(1) || sysPadCheckTrigger(0x4000)) {
                    sndPlaySe(0, 1);
                    help = casHelpWork;
                    help->state = 12;
                    help->cursor = -1;
                    casHelpAimTabs(help, 0);
                }
                break;
            case 6:
                if (!casHelpStepTabs(help)) {
                    help->panelX = 480.0f;
                    help->state = 7;
                    help->panelTargetY = 83.0f;
                    help->panelSpeed = 32.0f;
                    help->page = 0;
                    help->panelY = 83.0f;
                    help->panelTargetX = 0.0f;
                    help->panelDelay = 0;
                }
                break;
            case 7: {
                s32 moving = casHelpRaise(&help->panelPercent, 10, 100);
                moving |= casHelpLower(&help->bgPercent, 2, 4);
                moving |= casHelpStepPanel(help);
                if (!moving) {
                    help->state = 8;
                }
                break;
            }
            case 8:
                if (sysPadCheckTrigger(0x100)) {
                    if (casHelpWork->cursor > 0) {
                        s32 cursor;
                        sndPlaySe(0, 0);
                        help = casHelpWork;
                        help->state = 11;
                        cursor = help->cursor;
                        help->valueZ = 295.0f;
                        help->arrowTimers = 1;
                        help->updateIndex = cursor - 1;
                        help->valueQ = -170.0f;
                        help->valueR = 54.0f;
                        help->valueS = 67.0f;
                        help->slides = cursor;
                        help->valueX = 67.0f;
                        help->valueY = 54.0f;
                    }
                } else if (sysPadCheckTrigger(0x200)) {
                    if (casHelpWork->cursor < casHelpWork->count - 1) {
                        s32 cursor;
                        sndPlaySe(0, 0);
                        help = casHelpWork;
                        help->state = 11;
                        cursor = help->cursor;
                        help->valueZ = -170.0f;
                        help->flag = 1;
                        help->updateIndex = cursor + 1;
                        help->valueQ = 295.0f;
                        help->valueR = 54.0f;
                        help->valueS = 67.0f;
                        help->slides = cursor;
                        help->valueX = 67.0f;
                        help->valueY = 54.0f;
                    }
                } else if (sysPadCheckTrigger(0x2000)) {
                    help = casHelpWork;
                    if (++help->page > help->pageCount - 1) {
                        sndPlaySe(0, 1);
                        help = casHelpWork;
                        help->state = 9;
                        help->page = help->pageCount - 1;
                        help->panelTargetY = 83.0f;
                        help->panelTargetX = 480.0f;
                        help->panelDelay = 0;
                        help->panelSpeed = 32.0f;
                        help->panelX = 0.0f;
                        help->panelY = 83.0f;
                    } else {
                        sndPlaySe(0, 3);
                    }
                } else if (sysPadCheckTrigger(0x4000)) {
                    sndPlaySe(0, 1);
                    help = casHelpWork;
                    help->state = 9;
                    help->panelTargetX = 480.0f;
                    help->panelTargetY = 83.0f;
                    help->panelSpeed = 32.0f;
                    help->panelDelay = 0;
                    help->panelX = 0.0f;
                    help->panelY = 83.0f;
                }
                break;
            case 9: {
                s32 moving = casHelpLower(&help->panelPercent, 10, 0);
                moving |= casHelpRaise(&help->bgPercent, 2, 15);
                moving |= casHelpStepPanel(help);
                if (!moving) {
                    casHelpInitTable_t *tab;
                    casHelpAimTabs(help, 1);
                    tab = &help->initTable[help->cursor];
                    tab->delay = 0;
                    tab->speed = 8.0f;
                    tab->targetX = 40.0f;
                    tab->targetY = help->cursor * 25 + 51;
                    help->state = 4;
                }
                break;
            }
            case 10:
                if (!casHelpStepTabs(help)) {
                    help->state = 5;
                }
                break;
            case 11: {
                s32 moving = 0;
                f32 speed = casHelpUpdateValueB;
                casHelpSlide_t *slide = help->slide;
                for (i = 0; i < 2; i++, slide++) {
                    f32 x = slide->x;
                    f32 target = slide->targetX;
                    if (x < target) {
                        x += speed;
                        slide->x = x;
                        if (target <= x) {
                            slide->x = target;
                        }
                        moving = 1;
                    } else if (target < x) {
                        x -= speed;
                        slide->x = x;
                        if (x <= target) {
                            slide->x = target;
                        }
                        moving = 1;
                    }
                }
                if (!moving) {
                    s32 from = help->slides;
                    s32 to = help->updateIndex;
                    f32 y = from * 25 + 51;
                    char **pages = help->init[to].count;
                    casHelpInitTable_t *outgoing = &help->initTable[from];
                    casHelpInitTable_t *incoming = &help->initTable[to];
                    s32 count;

                    outgoing->x = y;
                    outgoing->posX = -255.0f;
                    outgoing->targetX = -255.0f;
                    outgoing->targetY = y;
                    incoming->x = 51.0f;
                    incoming->posX = 40.0f;
                    incoming->targetX = 40.0f;
                    incoming->targetY = 51.0f;
                    help->cursor = to;
                    count = casHelpPageCount(pages);
                    help->state = 8;
                    help->pageCount = count;
                    help->page = 0;
                }
                break;
            }
            case 12: {
                s32 moving = casHelpLower(&help->percent, 10, 0);
                moving |= casHelpLower(&help->bgPercent, 2, 0);
                moving |= casHelpLower(&help->openPercent, 10, 0);
                moving |= casHelpStepTabs(help);
                if (!moving) {
                    running = 0;
                    help->state = 0;
                }
                break;
            }
            }
            help = casHelpWork;
            for (i = 0; i != 2; i++) {
                if (help->arrowTimer[i] != 0) {
                    if (++help->arrowTimer[i] >= 4) {
                        help->arrowTimer[i] = 0;
                    }
                }
            }
            casHelpDraw();
            sysWaitFrame(0);
            help = casHelpWork;
        } while (running);
    }
    casHelpDraw();
}
#else
INCLUDE_ASM(casHelpUpdate);
#endif

INCLUDE_ASM(casHelpUpdateNopProc);

void casHelpUpdateNop(void)
{
}

void mapLoadTexPagesPreNop(void)
{
}

INCLUDE_DATA(mapViewEyeX);
INCLUDE_DATA(D_08CECCF4);

#ifdef NON_MATCHING
/* 11 of 11 words differ: error/nonmatch: view center and eye are float[3] vectors in retail (one base, +4/+8); header has separate floats and lacks D_08CECCF0 (header_gaps.tsv) */
float *mapSetViewEye(float a1, float a2, float a3)
{
  float *result;
  result = mapViewEyeX;
  mapViewEyeX[0] = a1;
  mapViewEyeX[1] = a2;
  if (mapViewCenter.z != a3)
    mapViewEyeX[2] = a3;
  return result;
}
#else
INCLUDE_ASM(mapSetViewEye);
#endif

void mapSetViewCenter(float f1, float f2, float f3)
{
    mapViewCenter.x = f1;
    mapViewCenter.y = f2;
    if (mapViewEyeX[2] != f3) {
        mapViewCenter.z = f3;
    }
}

INCLUDE_DATA(mapInitViewValueB);
INCLUDE_DATA(mapViewCenter);
INCLUDE_DATA(D_08C4F56C);

INCLUDE_ASM(mapGetViewEyeSet);

#ifdef NON_MATCHING
/* 6 of 10 words differ: error/nonmatch: view center and eye are float[3] vectors in retail (one base, +4/+8); header has separate floats and lacks D_08CECCF0 (header_gaps.tsv) */
ScePspFVector3 mapGetViewEye(void)
{
    ScePspFVector3 v;

    v.x = mapViewEyeX[0];
    v.y = mapViewEyeX[1];
    v.z = mapViewEyeX[2];
    return v;
}
#else
INCLUDE_ASM(mapGetViewEye);
#endif

INCLUDE_ASM(mapGetViewCenter);

INCLUDE_DATA(D_08C127F4);

void mapMoveViewEye(float f1, float f2, float f3)
{
    float z = mapViewEyeX[2];

    mapViewEyeX[0] += f1;
    mapViewEyeX[1] += f2;
    if (z + f3 != mapViewCenter.z) {
        mapViewEyeX[2] = z + f3;
    } else {
        mapViewEyeX[2] = z + f3 * D_08C127F4;
    }
}

INCLUDE_DATA(D_08C127F8);

void mapMoveViewCenter(float f1, float f2, float f3)
{
    mapViewCenter.x += f1;
    mapViewCenter.y += f2;
    if (mapViewCenter.z + f3 != mapViewEyeX[2]) {
        mapViewCenter.z += f3;
    } else {
        mapViewCenter.z += f3 * D_08C127F8;
    }
}

INCLUDE_ASM(casHelpUpdateRetGet);
INCLUDE_ASM(casHelpUpdateRetSet);

s32 casHelpUpdateRet0(void)
{
    return 0;
}

INCLUDE_ASM(casHelpUpdateRetCalc);

void casHelpUpdateNopB(void)
{
}

void casHelpUpdateNopC(void)
{
}

INCLUDE_ASM(casHelpUpdateNopCDraw);
INCLUDE_ASM(casHelpUpdateNopCDrawB);
INCLUDE_ASM(mapInitViewProc);
INCLUDE_ASM(mapInitViewSet);

#ifdef NON_MATCHING
/* 40 of 40 words differ: retail copies vec3 constants from rodata literal tables (lit_InitFuncIs088c8b70_*) and compares via c.eq.s; ours uses mtc1 zero; likely vec3 struct assigns, not tried */
void mapInitView(void)
{
    f32 center_z;
    sysFloatPair_t pair;

    mapViewEyeX[0] = 0.0f;
    mapViewEyeX[1] = 0.0f;
    if (mapViewCenter.z == 0.0f) {
        center_z = mapViewEyeX[2];
    } else {
        center_z = 0.0f;
        mapViewEyeX[2] = 0.0f;
    }
    mapViewCenter.x = 0.0f;
    mapViewCenter.y = 0.0f;
    if (center_z != 1.0f) {
        mapViewCenter.z = 1.0f;
    }
    pair.d = 0.0078125;
    mapInitViewValueB[0] = 0.0f;
    mapInitViewValueB[1] = pair.v.x;
    mapInitViewValueB[2] = pair.v.y;
}
#else
INCLUDE_ASM(mapInitView);
#endif

u8 *casHelpUpdateNopDCalc(s32 index)
{
    u8 *v2[3];

    v2[0] = &mapPrimWork->pad_64[20];
    v2[1] = &mapPrimWork->pad_64[52];
    v2[2] = mapPrimWork->summonPrims[0];
    return v2[index];
}

void casHelpUpdateNopD(void)
{
}

INCLUDE_ASM(casHelpUpdateNopDSet);

void casHelpUpdateNopE(void)
{
}

void casHelpUpdateNopF(void)
{
}

#ifdef NON_MATCHING
/* 3 of 84 words differ: 3 register-only (addu operand order, bnel order); for loop form; header gap: raw offsets into mapLoadTexPagesWork_t (entries of 2 words), sysCreateGimAlloc a1/a4 pointer types */
void mapLoadTexPages(mapLoadTexPagesWork_t *a1)
{
    s32 *entry;
    s32 n;
    s32 count;
    s16 *tex;
    u16 *gim;
    s32 slot;
    s32 page;
    size_t size[4];

    entry = &a1->buf;
    fldClearTexPages();
    count = a1->value / 2;
    for (n = 0; n < count; n++) {
        tex = (s16 *)(entry[1] + (char *)a1);
        gim = (u16 *)sysCreateGimAlloc((s32)(tex + 4), 2 * tex[2], tex[3],
                                       (u16 *)(8 + entry[0] + (char *)a1),
                                       *(s16 *)((char *)a1 + 4 + entry[0]),
                                       *(s16 *)((char *)a1 + 6 + entry[0]), size);
        slot = drawFindFreePictureSlot();
        page = 16 * (tex[1] / 256) + tex[0] / 64;
        drawLoadPicture(slot, gim, size[0]);
        fldSetTexPage(slot, page, tex[0], tex[1]);
        entry += 2;
        sysMemFree(gim);
    }
}
#else
INCLUDE_ASM(mapLoadTexPages);
#endif

void mapLoadTexPagesNop(void)
{
}

void mapAllocPrimPreNop(void)
{
}

#ifdef NON_MATCHING
/* 103 of 103 words differ: header gap: mapPrimWork_t is fldPrimList_t[6] (3 groups of 2, 0x14 each), buf/valueD are pointers; draft uses casts; untuned, all words differ from frame/regs */
void mapInitPrimWork(mapPrimWork_t *a1)
{
    fldPrimList_t *list;
    fldPrimList_t *end;
    u8 *buf;

    mapPrimWork = a1;
    a1->valueN = 2;
    a1->flags = 0;
    buf = &a1->pad_64[20];
    for (list = (fldPrimList_t *)a1, end = list + 2; list != end; list++) {
        list->buf = (s32)buf;
        list->valueD = (s32)(buf + 12);
        list->value = 2;
        list->valueC = 0;
        list->valueB = 0;
        fldSetPrimPtrNopV(0, 0, a1);
        buf += 16;
    }
    buf = &a1->pad_64[52];
    a1->valueK = ((fldPrimList_t *)a1)[a1->flags].buf;
    for (list = (fldPrimList_t *)&mapPrimWork->bufB, end = list + 2; list != end; list++) {
        list->buf = (s32)buf;
        list->valueD = (s32)(buf + 4092);
        list->value = 10;
        list->valueC = 0;
        list->valueB = 0;
        fldSetPrimPtrNopV(0, 0, (mapPrimWork_t *)&mapPrimWork->bufB);
        buf += 4096;
    }
    buf = &a1->pad_64[8244];
    mapPrimWork->valueL = ((fldPrimList_t *)&mapPrimWork->bufB)[mapPrimWork->flags].buf;
    for (list = (fldPrimList_t *)&mapPrimWork->bufD, end = list + 2; list != end; list++) {
        list->buf = (s32)buf;
        list->valueD = (s32)(buf + 28);
        list->value = 3;
        list->valueC = 0;
        list->valueB = 0;
        fldSetPrimPtrNopV(0, 0, (mapPrimWork_t *)&mapPrimWork->bufD);
        buf += 32;
    }
    mapPrimWork->valueM = ((fldPrimList_t *)&mapPrimWork->bufD)[mapPrimWork->flags].buf;
}
#else
INCLUDE_ASM(mapInitPrimWork);
#endif

INCLUDE_ASM(mapInitModelWorkProc);

void mapLoadTexPagesNopB(void)
{
}

void mapLoadTexPagesNopC(void)
{
}

s32 mapLoadTexPagesRet0(void)
{
    return 0;
}

#ifdef NON_MATCHING
/* 28 of 29 words differ: retail uses li/mtlo/madd for *0xAC, ours sll chain; no C shape */
void *mapAllocPrim(s32 *id)
{
    s32 n;
    drawCmd_t *cmd;

    n = mapPrimPoolNext;
    if (n >= (u32)mapPrimPoolSize) {
        *id = 0;
        return NULL;
    }
    *id = n | 0x8000;
    mapPrimPoolNext = n + 1;
    cmd = &mapPrimPool[n];
    cmd->vertex_count = 4;
    cmd->blend_dst = 3;
    cmd->blend_src = 2;
    cmd->blend_op = 0;
    return cmd;
}
#else
INCLUDE_ASM(mapAllocPrim);
#endif

INCLUDE_ASM(mapInitModelWorkGet);

#ifdef NON_MATCHING
/* Register allocation and scheduling around the work-header setup and model-record loop (47 aligned differences). */
void mapInitModelWork(mapModelWork_t *work, mapModelData_t *data)
{
    mapDrawModelWorkB_t *models = work->models;
    mapModelNodeSlot_t *nodes = work->nodes;
    s32 *offset = data->modelOffsets;
    mapModelDef_t *def;
    mapModelWork_t *current;
    mapModelAnimSlot_t *move;
    mapModelStartRotWorkB_t *rotation;
    s32 remaining;
    s32 i;
    s32 count;
    u32 sizeAndCount;

    mapModelWork = &work->header;
    mapModelWorkPtr = work;
    work->header.modelValue = models;
    work->header.flags = 1;
    work->header.primTotal = 0;
    strncpy(work->header.fileName, data->fileName, sizeof(work->header.fileName));
    sizeAndCount = data->sizeAndCount;
    count = (s16)sizeAndCount;
    work->header.size = (sizeAndCount & 0xFFFF0000u) >> 14;
    work->header.modelCount = count;
    work->header.vertices = (struct mapPrimCtxVerticesRec_tag *)((u8 *)data + data->verticesOffset);
    def = (mapModelDef_t *)((u8 *)data + data->modelDefsOffset);
    work->header.modelDefs = def;
    mapInitModelWorkProc(def, nodes, count);
    for (i = 0; i < count; i++, offset++, def++) {
        mapDrawModelWorkB_t *model = &work->header.modelValue[i];
        mapModelPrimGroup_t *group = (mapModelPrimGroup_t *)((u8 *)data + *offset);
        s16 primCount;
        s32 rx, ry, rz;
        s32 z, parent;

        model->flags = 1;
        model->prims = group->primitives;
        primCount = group->primCount;
        model->x = def->transform.t[0];
        rx = def->rotation[0];
        model->primCount = primCount;
        work->header.primTotal += primCount;
        model->index = i;
        ry = def->rotation[1];
        model->y = def->transform.t[1];
        rz = def->rotation[2];
        z = def->transform.t[2];
        parent = def->parent;
        model->node = &nodes[group->nodeIndex].node;
        model->rotX = rx;
        model->rotY = ry;
        model->rotZ = rz;
        model->z = z;
        model->parent = parent;
        model->rotSlot = NULL;
        model->scaleX = 4096;
        model->scaleY = 4096;
        model->scaleZ = 4096;
        model->moveSlot = NULL;
    }

    current = mapModelWorkPtr;
    move = current->moves;
    remaining = 16;
    do {
        move->flag = 0;
        move++;
    } while (--remaining != 0);
    rotation = current->rotations;
    remaining = 16;
    do {
        rotation->inUse = 0;
        rotation++;
    } while (--remaining != 0);
    mapPrimPoolReady = 0;
}
#else
INCLUDE_ASM(mapInitModelWork);
#endif

void mapInitModelWorkNop(void)
{
}

void mapMakeRotMatrixPreNop(void)
{
}

INCLUDE_DATA(lit_F0p00024414062_08c127fc);
INCLUDE_DATA(lit_F3p1415927_08c12800);
INCLUDE_DATA(lit_F180_08c12804);
INCLUDE_DATA(lit_F1_08c12808);

#ifdef NON_MATCHING
/* 38 of 92 words differ: retail multiplies a3 and rot by -360 with li/mult, ours synthesizes shifts (tried a*-360, -(a*360)); also 5 float literal relocs (lit_F*_08c127fc..08, header_gaps) */
void mapMakeRotMatrix(s32 m, s32 rot, s32 a3, float *a4, ScePspFMatrix4 *a5)
{
    ScePspFMatrix4 mat;
    f32 x;
    f32 y;
    f32 z;

    x = m * 360;
    z = -(a3 * 360);
    y = -(rot * 360);
    if (x != 0.0f)
        x = x * 0.00024414062f;
    x = x * 3.1415927f / 180.0f;
    if (y != 0.0f)
        y = y * 0.00024414062f;
    y = y * 3.1415927f / 180.0f;
    if (z != 0.0f)
        z = z * 0.00024414062f;
    a4[1] = y;
    a4[0] = x;
    a4[3] = 1.0f;
    a4[2] = z * 3.1415927f / 180.0f;
    sceVfpuMatrix4Unit(&mat);
    sceVfpuMatrix4RotZ(&mat, &mat, a4[2]);
    sceVfpuMatrix4Mul3(a5, a5, &mat);
    sceVfpuMatrix4Unit(&mat);
    sceVfpuMatrix4RotY(&mat, &mat, a4[1]);
    sceVfpuMatrix4Mul3(a5, a5, &mat);
    sceVfpuMatrix4Unit(&mat);
    sceVfpuMatrix4RotX(&mat, &mat, a4[0]);
    sceVfpuMatrix4Mul3(a5, a5, &mat);
}
#else
INCLUDE_ASM(mapMakeRotMatrix);
#endif

#ifdef NON_MATCHING
/* Saved matrix, slot and count registers plus divide/store scheduling differ (50 words) */
void mapModelStartMove(mapModelStartMoveWork_t *model, s32 dx, s32 dy, s32 dz,
                       s32 frames, u8 *status)
{
    MATRIX *matrix;
    mapModelAnimSlot_t *slot;
    s32 distance, speedX, speedY, speedZ, step;

    if (model->moveSlot == NULL)
        goto allocate;
    *model->moveSlot->status = 3;

setup:
    slot = model->moveSlot;
    if (((dx | dy) | dz) != 0) {
        matrix = &model->node->m;
        goto prepare;
    }
    if (frames > 0) {
        matrix = &model->node->m;
prepare:
        distance = evtInitObjPoolCalcB(mapRotationMagnitude(dx), mapRotationMagnitude(dy),
                                      mapRotationMagnitude(dz));
        speedX = (s32)((u32)dx << 12) / frames;
        slot->remain = (u32)distance << 12;
        slot->status = status;
        step = slot->remain / frames;
        speedY = (s32)((u32)dy << 12) / frames;
        speedZ = (s32)((u32)dz << 12) / frames;
        slot->speedX = (u32)speedX << 1;
        slot->step = (u32)step << 1;
        slot->speedY = (u32)speedY << 1;
        slot->speedZ = (u32)speedZ << 1;
        slot->x = (u32)matrix->t[0] << 12;
        slot->y = (u32)matrix->t[1] << 12;
        slot->z = (u32)matrix->t[2] << 12;
        slot->drawModelValueD6 = dx + matrix->t[0];
        slot->drawModelValueD7 = dy + matrix->t[1];
        slot->drawModelValueD8 = dz + matrix->t[2];
        *status = 2;
        return;
    }
    slot->flag = 0;
    model->moveSlot = NULL;
    *status = 3;
    return;

allocate:
    {
        mapModelAnimSlot_t *next = mapModelWorkPtr->moves;
        s32 remaining = 16;
        do {
            if (!next->flag)
                goto assign;
            ++next;
        } while (--remaining);
        next = NULL;
        goto attach;
    assign:
        next->flag = 1;
    attach:
        model->moveSlot = next;
        goto setup;
    }
}
#else
INCLUDE_ASM(mapModelStartMove);
#endif

void fldMdlStopMove(fldMdlStopRotWork_t *a1)
{
    mapModelAnimSlot_t *ptr;

    ptr = a1->ptr;
    if (ptr)
    {
        *ptr->status = 3;
        ptr->flag = 0;
        a1->ptr = NULL;
    }
}

#ifdef NON_MATCHING
/* three divide/store groups are scheduled in a different order (15 words differ) */
void mapModelStartRot(mapModelStartRotWork_t *model, s16 x, s16 y, s16 z,
                      s32 frames, s32 mode, u8 *status)
{
    mapModelStartRotWorkB_t *slot;
    s16 dz, dy, dx;
    s32 distance, vx, vy, vz, step;
    s16 currentX, currentZ, currentY;
    s32 targetX, targetZ, targetY;
    s16 *angles;

    if (model->rotSlot == NULL)
        goto allocate;
    *model->rotSlot->status = 3;
    slot = model->rotSlot;

setup:
    dx = x * 46603 >> 12;
    dy = 4096;
    if (y != 360)
        dy = y * 46603 >> 12;
    dz = z * 46603 >> 12;
    if ((dz | (dy | dx)) == 0 && frames <= 0)
        goto cancel;
    slot->flagB = 0;
    if (mode != 0)
        slot->flagB = 1;
    distance = evtInitObjPoolCalcB(mapRotationMagnitude(dx), mapRotationMagnitude(dy),
                                   mapRotationMagnitude(dz));
    slot->remain = distance * 4096;
    angles = model->rotation;
    currentX = model->rotX;
    currentZ = angles[2];
    currentY = angles[1];
    targetX = dx + currentX;
    targetY = dy + currentY;
    targetZ = dz + currentZ;
    slot->rotX = currentX * 4096;
    slot->rotY = currentY * 4096;
    slot->rotZ = currentZ * 4096;
    slot->targetRotX = targetX;
    slot->targetRotY = targetY;
    slot->targetRotZ = targetZ;
    slot->status = status;
    vz = (dz * 4096) / frames;
    step = slot->remain / frames;
    vx = (dx * 4096) / frames;
    vy = (dy * 4096) / frames;
    slot->step = (u32)step << 1;
    slot->speedX = (u32)vx << 1;
    slot->speedY = (u32)vy << 1;
    slot->speedZ = (u32)vz << 1;
    *status = 2;
    return;

cancel:
    slot->inUse = 0;
    model->rotSlot = NULL;
    *status = 3;
    return;

allocate:
    {
        mapModelStartRotWorkB_t *next = mapModelWorkPtr->rotations;
        s32 remaining = 16;
        do {
            if (!next->inUse)
                goto assign;
            ++next;
        } while (--remaining);
        next = NULL;
        goto attach;
    assign:
        next->inUse = 1;
    attach:
        slot = next;
        model->rotSlot = next;
        goto setup;
    }
}
#else
INCLUDE_ASM(mapModelStartRot);
#endif

void fldMdlStopRot(fldMdlStopRotWork_t *a1)
{
    mapModelStartRotWorkB_t *ptrB;

    ptrB = a1->ptrB;
    if (ptrB) {
        *ptrB->status = 3;
        ptrB->inUse = 0;
        a1->ptrB = 0;
    }
}

INCLUDE_ASM(mapGetModelRec);
INCLUDE_ASM(fldMdlGetWaitState);
INCLUDE_ASM(fldMdlGetWaitStateUpdate);
INCLUDE_ASM(fldMdlGetWaitStateProc);
INCLUDE_ASM(mapGetBgGridSizeProc);
INCLUDE_ASM(mapGetBgGridSizeCalc);
INCLUDE_ASM(qstGetRoomNameGet);

s32 mapGetBgGridSizeGet(s32 a1, s32 a2)
{
    return mapGetBgGridSizeGetBuf[16 * a1 - 624 + a2];
}

#ifdef NON_MATCHING
/* 1 of 9 words differ: match on retest (was error): header gap: mapBgGridSizeTable is u8[280] but asm reads s32 pairs (header_gaps.tsv); draft uses a cast only to show the shape */
void mapGetBgGridSize(s32 bgId, s32 *width, s32 *depth)
{
  s32 *v3;

  v3 = (s32 *)(mapBgGridSizeTable + 8 * bgId);
  *width = v3[0];
  *depth = v3[1];
}
#else
INCLUDE_ASM(mapGetBgGridSize);
#endif

void mapGetBgSize(s32 bgId, s32 *width, s32 *depth)
{
    s32 *v3;

    v3 = (s32 *)&mapBgSizeTable[8 * bgId];
    *width = *v3;
    *depth = v3[1];
}

INCLUDE_ASM(mapGetRoomMapType);

void mapInit(void)
{
    mapPolyAlpha = 0x80000000;
    mapTexData = NULL;
    mapModelData = NULL;
    mapOfsData = NULL;
    mapAtrData = NULL;
    mapEffectData = NULL;
    mapAreaData = NULL;
    mapEmkData = NULL;
}

INCLUDE_ASM(mapFreeFiles);
INCLUDE_ASM(mapFree);

void *mapGetAreaData(void)
{
    return mapAreaData;
}

INCLUDE_DATA(mapBgFileTable);
INCLUDE_DATA(mapRoomTable);

INCLUDE_ASM(mapLoadRoom);

s32 mapGetRoomId(void)
{
    return mapRoomId;
}

void mapSetRoomId(s32 room)
{
    mapRoomId = room;
}

s32 mapGetBgId(void)
{
    return mapBgId;
}

#ifdef NON_MATCHING
/* 12 of 19 words differ: 12 differ: retail keeps each load/store pair in order (stores alias the globals); header gives the globals distinct pointer types so gcc hoists the loads. Header type gap, see header_gaps */
void mapGetFiles(void **tex, void **model, void **ofs, void **atr, void **effect, void **emk)
{
    *tex = mapTexData;
    *model = mapModelData;
    *ofs = mapOfsData;
    *atr = mapAtrData;
    *effect = mapEffectData;
    *emk = mapEmkData;
}
#else
INCLUDE_ASM(mapGetFiles);
#endif

void mapGetFileSizes(s32 *tex, s32 *model, s32 *ofs, s32 *atr, s32 *effect, s32 *emk)
{
  *tex = mapTexSize;
  *model = mapModelSize;
  *ofs = mapOfsSize;
  *atr = mapAtrSize;
  *effect = mapEffectSize;
  *emk = mapEmkSize;
}

INCLUDE_ASM(mapLoadBgPack);
INCLUDE_ASM(mapFreeBgPack);
INCLUDE_ASM(mapCheckInArea);

INCLUDE_DATA(mapBgmKeepTable);
INCLUDE_DATA(mapRequestExitTable);
INCLUDE_DATA(mapBgSizeTable);
INCLUDE_DATA(mapBgGridSizeTable);
INCLUDE_DATA(mapGetBgGridSizeGetBuf);

#ifdef NON_MATCHING
/* Special-room dispatch and return layout, including redundant retail exit stores; 110 positional diffs (2 equivalent table relocations) */
void mapRequestExit(u8 dir, s32 exitNo)
{
    const mapBgmKeepStep_t *entry;
    s32 bg = mapBgmKeepTable.scan.firstBg;
    s32 room;
    s16 dest;

    if (bg != -1) {
        s32 currentBg = mapBgId;
        entry = mapBgmKeepTable.scan.step;
        do {
            if (currentBg == bg && exitNo == entry->exitNo) {
                sndPlayEventSe(0);
                goto checkRoom;
            }
            bg = entry++->nextBg;
        } while (bg != -1);
    }
    sndPlayEventSe(1);
checkRoom:
    room = mapRoomId;
    if (room == 0x30 && exitNo == 2) {
        fldSetReturnLocation(0x32, 0);
        mapRequestExitSet();
        cmbSetExitReturn(0);
        goto done;
    }
    if (room == 0x31) {
        goto secondExit;
    }
    if (room == 0x9C) {
        goto room9C;
    }
    if (room == 0x9D) {
        dest = 0x9D;
        goto firstExit;
    }
    if (room == 0xEC) {
        if ((u32)exitNo - 1 >= 2) {
            goto normalExit;
        }
        dest = 0xEE;
zeroExit:
        fldSetReturnLocation(dest, 0);
        mapRequestExitSet();
        cmbSetExitReturn(0);
        goto done;
    }
    if (room == 0xED) {
        dest = 0xED;
        goto firstExit;
    }
    if (room == 0x18C) {
        if ((u32)exitNo - 1 >= 2) {
            goto normalExit;
        }
        dest = 0x18E;
        goto zeroExit;
    }
    if (room == 0x18D) {
        dest = 0x18D;
firstExit:
        fldSetReturnLocation(dest, 1);
        mapRequestExitSet();
        cmbSetExitReturn(1);
        goto done;
    }
    goto normalExit;
room9C:
    if ((u32)exitNo - 1 < 2) {
        dest = 0x9E;
        goto zeroExit;
    }
normalExit:
    sysRequestField(mapRoomTable[room * 15 + 1] >> 8, 0, -1, (s16)room, dir & 7);
    mapExitNo = exitNo;
    return;
secondExit:
    fldSetReturnLocation(0x31, 2);
    mapRequestExitSet();
    cmbSetExitReturn(2);
done:
    mapExitNo = exitNo;
}
#else
INCLUDE_ASM(mapRequestExit);
#endif

INCLUDE_ASM(mapGetRoomLink);

u16 *mapGetRoomInfo(s32 room)
{
    return &mapRoomTable[15 * room];
}

INCLUDE_ASM(mapRequestRoom);
INCLUDE_ASM(mapSetCursorPos);

void mapSetCursorState(s32 state)
{
    mapCursorState = state;
}

INCLUDE_ASM(mapSetMarker);
INCLUDE_ASM(mapGetCursorPos);
INCLUDE_DATA(lit_F100_08c1280c);
INCLUDE_DATA(lit_Fm100_08c12810);
INCLUDE_DATA(lit_F50_08c12814);
INCLUDE_DATA(lit_F1_08c12818);

INCLUDE_ASM(mapDrawCursor);
INCLUDE_ASM(mapDrawCursors);
INCLUDE_DATA(D_08CECD10);
INCLUDE_DATA(mapModelBuf);
INCLUDE_DATA(mapEffectWork);
INCLUDE_DATA(mapAtrData);
INCLUDE_DATA(mapOfsData);
INCLUDE_DATA(mapTexData);
INCLUDE_DATA(mapEffectData);
INCLUDE_DATA(mapModelData);
INCLUDE_DATA(mapAreaData);
INCLUDE_DATA(mapPackBuf);
INCLUDE_DATA(mapEffectSize);
INCLUDE_DATA(mapAtrSize);
INCLUDE_DATA(mapOfsSize);
INCLUDE_DATA(mapModelSize);
INCLUDE_DATA(mapTexSize);
INCLUDE_DATA(mapEmkSize);
INCLUDE_DATA(mapEmkData);
INCLUDE_DATA(lit_F15_08c1281c);

INCLUDE_ASM(mapInitDraw);
INCLUDE_ASM(mapStartDraw);
INCLUDE_ASM(mapStopDraw);
INCLUDE_DATA(mapAreaSize);
INCLUDE_DATA(mapMarkerPos);
INCLUDE_DATA(mapMarkerState);
INCLUDE_DATA(mapCursorState);
INCLUDE_DATA(mapCursorBlink);
INCLUDE_DATA(mapCursorPos);
INCLUDE_DATA(mapCursorNextPos);
INCLUDE_DATA(mapCursorVisible);
INCLUDE_DATA(mapBgId);
INCLUDE_DATA(mapRoomId);

INCLUDE_ASM(mapSetBnpEntry);

INCLUDE_DATA(mapPrimCtx);
INCLUDE_DATA(mapPrimPoolReady);
INCLUDE_DATA(mapPrimPoolSize);
INCLUDE_DATA(mapPrimPoolNext);
INCLUDE_DATA(mapPrimTotal);
INCLUDE_DATA(mapViewQuadrant);
INCLUDE_DATA(mapModelWorkPtr);
INCLUDE_DATA(lit_F0p00024414062_08c12820);
INCLUDE_DATA(lit_InitDrawModel_08c19460);
INCLUDE_DATA(mapDrawModelValueC);
INCLUDE_DATA(lit_fldLoadMap_08c19468);

#ifdef NON_MATCHING
/* 973 words differ (1029 vs 1008 total): scheduling/register allocation and block layout; jump tables and float pools are split data */
void mapDrawModel(u8 *ofs, u16 *atr)
{
    ScePspFVector3 translation;
    ScePspFVector3 scale;
    s32 nodeScale[4] __attribute__((aligned(16)));
    f32 angles[4] __attribute__((aligned(16)));
    ScePspFMatrix4 local __attribute__((aligned(16)));
    ScePspFMatrix4 savedProj __attribute__((aligned(16)));
    ScePspFMatrix4 savedView __attribute__((aligned(16)));
    mapModel_t *work = mapModelWork;
    mapDrawModelWorkB_t *model;
    s32 i;

    if ((work->flags ^ 1) & 1)
        return;

    mapViewQuadrant = (s16)(dbgCameraMode.fldCameraRotY % 4096) / 1024;
    mapPrimTotal = 0;
    if (!mapPrimPoolReady) {
        mapPrimPoolSize = 0;
        model = work->modelValue;
        for (i = 0; i < work->modelCount; i++, model++)
            mapPrimPoolSize += model->primCount;
        mapPrimPoolSize += 8;
        mapPrimPool = (drawCmd_t *)sysMemZalloc(mapPrimPoolSize * sizeof(*mapPrimPool));
        mapPrimPoolNext = 1;
    }

    model = work->modelValue;
    for (i = 0; i < work->modelCount; i++, model++, atr += 2) {
        mapModelAnimSlot_t *move = model->moveSlot;
        mapModelStartRotWorkB_t *rot;
        s32 poolReady;
        s32 savedDepthScale;
        u32 *prim;
        s32 count;
        s32 j;

        if (move != NULL) {
            mapModelNode_t *node = model->node;

            move->x += move->speedX;
            move->remain -= move->step;
            model->x = node->m.t[0] = move->x / 4096;
            move->y += move->speedY;
            model->y = node->m.t[1] = move->y / 4096;
            move->z += move->speedZ;
            model->z = node->m.t[2] = move->z / 4096;
            node->dirty = 0;
            if (move->remain < 0) {
                model->x = node->m.t[0] = move->drawModelValueD6;
                model->y = node->m.t[1] = move->drawModelValueD7;
                model->z = node->m.t[2] = move->drawModelValueD8;
                *move->status = 3;
                move->flag = 0;
                model->moveSlot = NULL;
            }
        }

        rot = model->rotSlot;
        if (rot != NULL) {
            s32 x = rot->rotX + rot->speedX;
            s32 y = rot->rotY + rot->speedY;
            s32 z = rot->rotZ + rot->speedZ;

            rot->rotX = x;
            rot->rotY = y;
            rot->rotZ = z;
            rot->remain -= rot->step;
            model->rotX = x / 4096;
            model->rotY = y / 4096;
            model->rotZ = z / 4096;
            mapDrawModelUpdateNode(model, nodeScale);
            if (rot->remain < 0 && ((rot->flagB ^ 1) & 1)) {
                model->rotX = rot->targetRotX;
                model->rotY = rot->targetRotY;
                model->rotZ = rot->targetRotZ;
                mapDrawModelUpdateNode(model, nodeScale);
                *rot->status = 3;
                rot->inUse = 0;
                model->rotSlot = NULL;
            }
        }

        poolReady = mapPrimPoolReady;
        if (poolReady) {
            u16 layer = mapLayerMask;
            u16 attr = *atr;

            if ((layer & 1) && !((attr >> (layer & 31)) & 1)) {
                if ((attr >> ((layer + 1) & 15)) & 1)
                    attr |= 1u << (layer & 31);
                if ((attr >> ((layer - 1) & 15)) & 1)
                    attr |= 1u << (layer & 31);
            }
            if (!(model->flags & 1) || !((attr >> (layer & 31)) & 1)) {
                ofs += model->primCount * 4;
                continue;
            }
        }

        savedDepthScale = mapDepthOfsScale;
        if (fldLocation.eflwEventId == 0x128 || fldLocation.eflwEventId == 0x17B) {
            if (i == 42)
                mapDepthOfsScale = 600;
        }

        if (!poolReady) {
            mapPrimCtx_t *ctx = &mapPrimCtx;

            count = model->primCount;
            ctx->vertices = mapModelWork->vertices;
            ctx->unused = 0;
            ctx->primIndex = mapPrimTotal;
            ctx->verticesUnused = 0;
            prim = model->prims;
            for (j = 0; j < count; j++) {
                u32 header = *prim++;
                s32 words = (header >> 8) & 0xFF;

                ctx->flags = (header >> 16) & 0xFF;
                ctx->prim = (mapPrimCtxPrim_t *)prim;
                ctx->depthBias = (s8)ofs[mapViewQuadrant];
                switch (header & 0xFF) {
                case 2:
                    mapInitPolyFT3(ctx);
                    mapDrawPolyFT3(ctx);
                    break;
                case 3:
                    mapInitPolyGT3(ctx);
                    mapDrawPolyGT3(ctx);
                    break;
                case 5:
                    mapInitPolyG4(ctx);
                    mapDrawPolyG4(ctx);
                    break;
                case 6:
                    mapInitPolyFT4(ctx);
                    mapDrawPolyFT4(ctx);
                    break;
                case 7:
                    mapInitPolyGT4(ctx);
                    mapDrawPolyGT4(ctx);
                    break;
                }
                ctx->primIndex++;
                prim += words;
                ofs += 4;
            }
            mapPrimTotal = ctx->primIndex;
        } else {
            mapPrimCtx_t *ctx = &mapPrimCtx;
            mapDrawModelWorkB_t *parent = NULL;
            MATRIX *quake;
            s32 x, y, z;
            s32 rotY;

            if (model->parent != model->index)
                parent = &work->modelValue[model->parent];
            ctx->vertices = mapModelWork->vertices;
            count = model->primCount;
            prim = model->prims;
            ctx->verticesUnused = 0;
            ctx->unused = 0;
            ctx->primIndex = mapPrimTotal;
            savedView = sysGuViewMatrix;
            savedProj = sysGuProjMatrix;

            sceGumMatrixMode(GU_VIEW);
            sceGumPushMatrix();
            sceGumLoadMatrix(&savedView);
            if (parent != NULL) {
                if (parent->parent != parent->index) {
                    mapDrawModelWorkB_t *grandparent = &mapModelWork->modelValue[parent->parent];

                    mapDrawModelTranslate(&translation, grandparent->x, grandparent->y, grandparent->z);
                    sceGumStoreMatrix(&sysGuViewMatrix);
                    mapMakeRotMatrix(grandparent->rotX, grandparent->rotY, grandparent->rotZ, angles, &sysGuViewMatrix);
                    sceGumLoadMatrix(&sysGuViewMatrix);
                }
                mapDrawModelTranslate(&translation, parent->x, parent->y, parent->z);
                sceGumStoreMatrix(&sysGuViewMatrix);
                mapMakeRotMatrix(parent->rotX, parent->rotY, parent->rotZ, angles, &sysGuViewMatrix);
                sceGumLoadMatrix(&sysGuViewMatrix);
                mapDrawModelScale(parent, &scale);
                sceGumStoreMatrix(&sysGuViewMatrix);
            }
            sceGumStoreMatrix(&sysGuViewMatrix);
            sceVfpuMatrix4Unit(&local);
            sceGumLoadMatrix(&local);
            x = model->x;
            y = model->y;
            z = model->z;
            quake = evtQuakeGetCamera();
            if (quake != NULL) {
                x += quake->t[0];
                y += quake->t[1];
                z += quake->t[2];
            }
            mapDrawModelTranslate(&translation, x, y, z);
            sceGumStoreMatrix(&local);
            rotY = model->rotY;
            if (parent != NULL && fldLocation.eflwEventId == 0xAF && model->index == 3)
                rotY = (rotY + 2240) & 0xFFF;
            mapMakeRotMatrix(model->rotX, rotY, model->rotZ, angles, &local);
            sceVfpuMatrix4Mul3(&sysGuViewMatrix, &sysGuViewMatrix, &local);
            sceGumLoadMatrix(&sysGuViewMatrix);
            mapDrawModelScale(model, &scale);
            sceGumStoreMatrix(&sysGuViewMatrix);
            sceGumPopMatrix();
            mapSetProjection();

            for (j = 0; j < count; j++) {
                u32 header = *prim++;
                s32 words = (header >> 8) & 0xFF;
                s16 depth;

                ctx->flags = (header >> 16) & 0xFF;
                ctx->prim = (mapPrimCtxPrim_t *)prim;
                depth = (s8)ofs[mapViewQuadrant] * mapDepthOfsScale;
                ctx->depthBias = depth / 100;
                switch (header & 0xFF) {
                case 2:
                    mapDrawPolyFT3(ctx);
                    break;
                case 3:
                    mapDrawPolyGT3(ctx);
                    break;
                case 5:
                    mapDrawPolyG4(ctx);
                    break;
                case 6:
                    mapDrawPolyFT4(ctx);
                    break;
                case 7:
                    mapDrawPolyGT4(ctx);
                    break;
                }
                ctx->primIndex++;
                prim += words;
                ofs += 4;
            }
            sysGuViewMatrix = savedView;
            sysGuProjMatrix = savedProj;
            mapPrimTotal = ctx->primIndex;
        }
        mapDepthOfsScale = savedDepthScale;
    }
    mapPrimPoolReady = 1;
}
#else
INCLUDE_ASM(mapDrawModel);
#endif

INCLUDE_ASM(mapFreeAllBgPack);
INCLUDE_ASM(mapFreeAll);
INCLUDE_ASM(mapDrawFrame);

s32 mapDrawFrameRet0(void)
{
    return 0;
}

INCLUDE_ASM(mapGetPrimCmd);

u32 mapMakeRgba(u8 r, u8 g, u8 b, s32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

u32 mapMakeRgba_0(u8 r, u8 g, u8 b, s32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

INCLUDE_DATA(lit_F1_08c12824);
INCLUDE_DATA(lit_F100_08c12828);
INCLUDE_DATA(lit_F0p25_08c1282c);
INCLUDE_DATA(lit_F0p01_08c12830);
INCLUDE_DATA(lit_F25_08c12834);

#ifdef NON_MATCHING
/* 24 of 29 words differ: mostly literal pool relocs (.rodata.cst4 vs lit_ symbols, order); store order tried 2 ways */
void mapResetDrawParams(void)
{
    mapProjW = 100.0f;
    mapDepthScale = 0.25f;
    mapResetDrawParamsUnreadB = 0.01f;
    mapResetDrawParamsUnread = 1.0f;
    mapDepthOfsScale = 400;
    mapResetDrawParamsUnreadC = 25.0f;
    mapPolyAlpha = 0x80000000;
    mapVertexScale = 1.0f;
}
#else
INCLUDE_ASM(mapResetDrawParams);
#endif

INCLUDE_DATA(lit_F240_08c12838);
INCLUDE_DATA(lit_F2048_08c1283c);
INCLUDE_DATA(lit_F1808_08c12840);
INCLUDE_DATA(lit_F1912_08c12848);

#ifdef NON_MATCHING
/* 149 words, 78 off (56 register-only); FPR allocation, scheduling, and float literal pool relocations */
s32 mapTransPers(s16 *sxy, f32 x, f32 y, f32 z)
{
    f32 vx;
    f32 vy;
    f32 vz;
    f32 yContribution;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 ew;
    f32 px;
    f32 py;
    f32 pz;
    f32 pw;
    s32 otz;

    vx = mapVertexScale * x;
    vy = -mapVertexScale * y;
    vz = -mapVertexScale * z;
    yContribution = vy * sysGuViewMatrix.y.x;
    ex = vx * sysGuViewMatrix.x.x + yContribution + vz * sysGuViewMatrix.z.x + sysGuViewMatrix.w.x * mapProjW;
    ey = vx * sysGuViewMatrix.x.y + vy * sysGuViewMatrix.y.y + vz * sysGuViewMatrix.z.y + mapProjW * sysGuViewMatrix.w.y;
    ez = vx * sysGuViewMatrix.x.z + vy * sysGuViewMatrix.y.z + vz * sysGuViewMatrix.z.z + mapProjW * sysGuViewMatrix.w.z;
    ew = vx * sysGuViewMatrix.x.w + vy * sysGuViewMatrix.y.w + vz * sysGuViewMatrix.z.w + mapProjW * sysGuViewMatrix.w.w;
    pw = ex * sysGuProjMatrix.x.w + ey * sysGuProjMatrix.y.w + ez * sysGuProjMatrix.z.w + ew * sysGuProjMatrix.w.w;
    pz = ex * sysGuProjMatrix.x.z + ey * sysGuProjMatrix.y.z + ez * sysGuProjMatrix.z.z + ew * sysGuProjMatrix.w.z;
    px = ex * sysGuProjMatrix.x.x + ey * sysGuProjMatrix.y.x + ez * sysGuProjMatrix.z.x + ew * sysGuProjMatrix.w.x;
    py = ex * sysGuProjMatrix.x.y + ey * sysGuProjMatrix.y.y + ez * sysGuProjMatrix.z.y + ew * sysGuProjMatrix.w.y;
    if (pw > 0.0f && pz >= 0.0f) {
        otz = (s32)pz * mapDepthScale;
        sxy[1] = 272 - (s32)(py * 136.0f / pw + 2048.0f - 1912.0f);
        sxy[0] = px * 240.0f / pw + 2048.0f - 1808.0f;
    } else {
        gteFlag |= 0x80000000;
        otz = -1;
    }
    return otz;
}
#else
INCLUDE_ASM(mapTransPers);
#endif

INCLUDE_ASM(mapRotTransPers3);
INCLUDE_ASM(mapRotTransPers);

void mapInitPolyG4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    s32 id[4];

    prim = ctx->prim;
    if ((((prim->g4.poly[0].pad1 << 8) + prim->g4.poly[0].pad2) & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        if (cmd) {
            cmd->vertex_count = 4;
            drawCmdGetVertex(cmd, 0)->color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16);
            if (drawCmdGetVertex(cmd, 0)->color) {
                drawCmdGetVertex(cmd, 0)->color |= mapPolyAlpha;
            }
            drawCmdGetVertex(cmd, 1)->color = prim->g4.poly[0].r1 | (prim->g4.poly[0].g1 << 8) | (prim->g4.poly[0].b1 << 16);
            if (drawCmdGetVertex(cmd, 1)->color) {
                drawCmdGetVertex(cmd, 1)->color |= mapPolyAlpha;
            }
            drawCmdGetVertex(cmd, 2)->color = prim->g4.poly[0].r2 | (prim->g4.poly[0].g2 << 8) | (prim->g4.poly[0].b2 << 16);
            if (drawCmdGetVertex(cmd, 2)->color) {
                drawCmdGetVertex(cmd, 2)->color |= mapPolyAlpha;
            }
            drawCmdGetVertex(cmd, 3)->color = prim->g4.poly[0].r3 | (prim->g4.poly[0].g3 << 8) | (prim->g4.poly[0].b3 << 16);
            if (drawCmdGetVertex(cmd, 3)->color) {
                drawCmdGetVertex(cmd, 3)->color |= mapPolyAlpha;
            }
            cmd->blend_dst = 3;
            cmd->blend_src = 6;
            cmd->blend_op = 0;
            prim->g4.poly[0].pad1 = (u32)id[0] >> 8;
            prim->g4.poly[0].pad2 = id[0];
        } else {
            prim->g4.poly[0].pad1 = 0;
            prim->g4.poly[0].pad2 = 0;
        }
    }
}

void mapInitPolyFT3(mapPrimCtx_t *ctx)
{
    POLY_FT3 *prim;
    drawCmd_t *cmd;
    s32 blend;
    s32 id[4];
    s32 result;

    prim = &ctx->prim->ft3.poly[0];
    if ((prim->pad2 & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        if (cmd) {
            cmd->vertex_count = 3;
            cmd->tv[0].u = prim->u0;
            cmd->tv[0].v = prim->v0;
            cmd->tv[1].u = prim->u1;
            cmd->tv[1].v = prim->v1;
            cmd->tv[2].u = prim->u2;
            cmd->tv[2].v = prim->v2;
            cmd->type = fldApplyTexPageFT3(cmd, prim->tpage & 0x1F);
            blend = ctx->flags & 4;
            if (blend) {
                u32 color = prim->r0 | (prim->g0 << 8) | (prim->b0 << 16);
                u16 tpage = prim->tpage;
                cmd->color = color | 0xFF000000;
                gteSetPrimBlend((tpage >> 5) & 3, cmd, 0);
                result = id[0];
            } else {
                cmd->color = prim->r0 | (prim->g0 << 8) | (prim->b0 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                result = id[0];
                cmd->blend_dst = 3;
            }
            prim->pad2 = result;
        } else {
            prim->pad2 = 0;
        }
    }
}

void mapInitPolyGT3(mapPrimCtx_t *ctx)
{
    POLY_GT3 *prim;
    drawCmd_t *cmd;
    GuVertexTCV16 *tcv0;
    GuVertexTCV16 *tcv1;
    GuVertexTCV16 *tcv2;
    s32 blend;
    s32 id[4];

    prim = &ctx->prim->gt3.poly[0];
    if ((prim->pad2 & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        if (cmd) {
            tcv1 = &cmd->vtx.tcv[1];
            tcv2 = &cmd->vtx.tcv[2];
            tcv0 = &cmd->vtx.tcv[0];
            cmd->vertex_count = 3;
            cmd->flags = 1;
            cmd->vtx.tcv[0].u = prim->u0;
            cmd->vtx.tcv[0].v = prim->v0;
            cmd->vtx.tcv[1].u = prim->u1;
            tcv1->v = prim->v1;
            cmd->vtx.tcv[2].u = prim->u2;
            tcv2->v = prim->v2;
            cmd->type = fldApplyTexPageGT3(&tcv0->u, prim->tpage & 0x1F);
            blend = ctx->flags & 4;
            if (blend) {
                u32 color;
                u16 tpage;
                cmd->vtx.tcv[0].color = prim->r0 | (prim->g0 << 8) | (prim->b0 << 16) | 0xFF000000;
                tcv1->color = prim->r1 | (prim->g1 << 8) | (prim->b1 << 16) | 0xFF000000;
                color = prim->r2 | (prim->g2 << 8) | (prim->b2 << 16);
                tpage = prim->tpage;
                tcv2->color = color | 0xFF000000;
                gteSetPrimBlend((tpage >> 5) & 3, cmd, 3);
            } else {
                cmd->vtx.tcv[0].color = prim->r0 | (prim->g0 << 8) | (prim->b0 << 16) | 0xFF000000;
                tcv1->color = prim->r1 | (prim->g1 << 8) | (prim->b1 << 16) | 0xFF000000;
                tcv2->color = prim->r2 | (prim->g2 << 8) | (prim->b2 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                cmd->blend_dst = 3;
            }
            prim->pad2 = id[0];
        } else {
            prim->pad2 = 0;
        }
    }
}

void mapInitPolyFT4(mapPrimCtx_t *ctx)
{
    POLY_FT4 *prim;
    drawCmd_t *cmd;
    s32 blend;
    s32 id[4];
    s32 result;

    prim = &ctx->prim->ft4.poly[0];
    if ((prim->pad3 & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        if (cmd) {
            cmd->tv[0].u = prim->u0;
            cmd->tv[0].v = prim->v0;
            cmd->tv[1].u = prim->u1;
            cmd->tv[1].v = prim->v1;
            cmd->tv[2].u = prim->u2;
            cmd->tv[2].v = prim->v2;
            cmd->tv[3].u = prim->u3;
            cmd->tv[3].v = prim->v3;
            cmd->type = fldApplyTexPageFT4(cmd, prim->tpage & 0x1F);
            blend = ctx->flags & 4;
            if (blend) {
                u32 color = prim->r0 | (prim->g0 << 8) | (prim->b0 << 16);
                u16 tpage = prim->tpage;
                cmd->color = color | 0xFF000000;
                gteSetPrimBlend((tpage >> 5) & 3, cmd, 0);
                result = id[0];
            } else {
                cmd->color = prim->r0 | (prim->g0 << 8) | (prim->b0 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                result = id[0];
                cmd->blend_dst = 3;
            }
            prim->pad3 = result;
        } else {
            prim->pad3 = 0;
        }
    }
}

#ifdef NON_MATCHING
/* 147 of 152 words differ: tcv1..3 pointers hoisted above null check as GT3, still 147 off; frame/regs differ */
void mapInitPolyGT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    GuVertexTCV16 *tcv1;
    GuVertexTCV16 *tcv2;
    GuVertexTCV16 *tcv3;
    s32 blend;
    s32 id[4];

    prim = ctx->prim;
    if (prim->ft3.poly[1].y1 >= 0) {
        cmd = mapAllocPrim(id);
        tcv1 = &cmd->vtx.tcv[1];
        tcv2 = &cmd->vtx.tcv[2];
        tcv3 = &cmd->vtx.tcv[3];
        if (cmd) {
            cmd->flags = 1;
            cmd->vtx.tcv[0].u = prim->g4.poly[0].r1;
            cmd->vtx.tcv[0].v = prim->g4.poly[0].g1;
            cmd->vtx.tcv[1].u = prim->gt3.poly[0].u1;
            cmd->vtx.tcv[1].v = prim->gt3.poly[0].v1;
            cmd->vtx.tcv[2].u = prim->ft3.poly[1].r0;
            cmd->vtx.tcv[2].v = prim->ft3.poly[1].g0;
            cmd->vtx.tcv[3].u = prim->g4.poly[1].r1;
            cmd->vtx.tcv[3].v = prim->g4.poly[1].g1;
            cmd->type = fldApplyTexPageGT4(&cmd->vtx.tcv[0].u, prim->g4.poly[0].y2 & 0x1F);
            blend = ctx->flags & 4;
            cmd->vtx.tcv[0].color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
            tcv1->color = prim->gt3.poly[0].r1 | (prim->gt3.poly[0].g1 << 8) | (prim->gt3.poly[0].b1 << 16) | 0xFF000000;
            tcv2->color = prim->g4.poly[0].r3 | (prim->g4.poly[0].g3 << 8) | (prim->g4.poly[0].b3 << 16) | 0xFF000000;
            if (blend) {
                tcv3->color = prim->g4.poly[1].r0 | (prim->g4.poly[1].g0 << 8) | (prim->g4.poly[1].b0 << 16) | 0xFF000000;
                gteSetPrimBlend((prim->gt3.poly[0].tpage >> 5) & 3, cmd, 4);
            } else {
                tcv3->color = prim->g4.poly[1].r0 | (prim->g4.poly[1].g0 << 8) | (prim->g4.poly[1].b0 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                cmd->blend_dst = 3;
            }
            prim->ft3.poly[1].y1 = id[0];
        } else {
            prim->ft3.poly[1].y1 = 0;
        }
    }
}
#else
INCLUDE_ASM(mapInitPolyGT4);
#endif

void mapInitDrawParams(void)
{
    mapVertexScale = 1.0f;
    mapProjW = 100.0f;
    mapDepthScale = 0.25f;
    mapResetDrawParamsUnreadB = 0.01f;
    mapResetDrawParamsUnread = 1.0f;
    mapResetDrawParamsUnreadC = 25.0f;
    mapPolyAlpha = 0x80000000;
    mapDepthOfsScale = 400;
    if (fldLocation.eflwEventId == 30) {
        mapDepthOfsScale = 800;
        mapDepthScale = 0.5f;
        mapResetDrawParamsUnreadC = 50.0f;
    } else if ((u16)(fldLocation.eflwEventId - 80) < 2) {
        mapDepthOfsScale = 800;
        mapDepthScale = 0.5f;
        mapResetDrawParamsUnreadC = 50.0f;
    }
}

#ifdef NON_MATCHING
/* 14 aligned diffs: projection setup scheduling, multiply operands and depth max registers */
void mapDrawPolyFT3(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    mapPrimCtxVerticesRec_t *v0;
    mapPrimCtxVerticesRec_t *v1;
    mapPrimCtxVerticesRec_t *v2;
    POLY_FT3 *poly = &prim->ft3.poly[0];
    s16 *x1 = &poly->x1;
    s16 *x2 = &poly->x2;
    drawCmd_t *cmd;
    s32 sz[4];
    s32 layer;
    s32 depth;

    {
        u16 i0 = prim->ft3.verts[0];
        u16 i1 = prim->ft3.verts[1];
        u16 i2 = prim->ft3.verts[2];
        v0 = &vertices[i0];
        v1 = &vertices[i1];
        v2 = &vertices[i2];
    }
    sz[3] = 0;
    sz[2] = 0;
    sz[1] = 0;
    sz[0] = 0;
    gteFlag = 0;
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag) {
        return;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->y0 * poly->x2
        - poly->x0 * poly->y2 - poly->y0 * poly->x1 - poly->x2 * poly->y1 <= 0) {
        if (!(ctx->flags & 2)) {
            return;
        }
    }
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131)
        && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131)
        && !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)) {
        return;
    }
    depth = sz[0] > sz[1] ? sz[0] : sz[1];
    depth = depth > sz[2] ? depth : sz[2];
    depth += ctx->depthBias;
    if (poly->pad2 == 0) {
        return;
    }
    cmd = &mapPrimPool[poly->pad2 & 0x7FFF];
    layer = depth + 256;
    if (layer < 4096) {
        cmd->tv[0].x = poly->x0;
        cmd->tv[0].y = poly->y0;
        cmd->tv[1].x = poly->x1;
        cmd->tv[1].y = poly->y1;
        cmd->tv[2].x = poly->x2;
        cmd->tv[2].y = poly->y2;
        if (drawCmdLayerHead[layer]) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->next = 0;
    }
}
#else
INCLUDE_ASM(mapDrawPolyFT3);
#endif

#ifdef NON_MATCHING
/* 209 of 198 words differ: 207/198 off; correct C from current headers (u16 verts, z at +4); original keeps vertex ptrs in more saved regs, shares tail labels; not tuned */
s32 mapDrawPolyGT3(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    POLY_GT3 *poly = &prim->gt3.poly[0];
    mapPrimCtxVerticesRec_t *v0 = &vertices[prim->gt3.verts[0]];
    mapPrimCtxVerticesRec_t *v1 = &vertices[prim->gt3.verts[1]];
    mapPrimCtxVerticesRec_t *v2 = &vertices[prim->gt3.verts[2]];
    s32 sz0 = 0;
    s32 sz1 = 0;
    s32 sz2 = 0;
    s32 depth;
    drawCmd_t *cmd;
    s32 layer;

    gteFlag = 0;
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag != 0) {
        return gteFlag;
    }
    if (poly->x1 * poly->y2 + poly->x0 * poly->y1 + poly->y0 * poly->x2 - poly->x0 * poly->y2 - poly->y0 * poly->x1 - poly->y1 * poly->x2 <= 0) {
        if ((ctx->flags & 2) == 0) {
            return 0;
        }
    }
    gte_stsz3(&sz0, &sz1, &sz2);
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131) && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131) &&
        !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)) {
        return 0;
    }
    depth = sz0;
    if (sz1 > depth) {
        depth = sz1;
    }
    if (sz2 > depth) {
        depth = sz2;
    }
    depth += ctx->depthBias;
    if (poly->pad2 != 0) {
        cmd = &mapPrimPool[poly->pad2 & 0x7FFF];
        layer = depth + 256;
        if (layer < 4096) {
            cmd->vtx.tcv[0].x = poly->x0;
            cmd->vtx.tcv[0].y = poly->y0;
            cmd->vtx.tcv[1].x = poly->x1;
            cmd->vtx.tcv[1].y = poly->y1;
            cmd->vtx.tcv[2].x = poly->x2;
            cmd->vtx.tcv[2].y = poly->y2;
            if (drawCmdLayerHead[layer] != NULL) {
                drawCmdLayerTail[layer]->next = cmd;
            } else {
                drawCmdLayerHead[layer] = cmd;
            }
            drawCmdLayerTail[layer] = cmd;
            cmd->next = NULL;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyGT3);
#endif

#ifdef NON_MATCHING
/* 6 aligned diffs: depth clear and projection destinations scheduled late */
void mapDrawPolyG4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    POLY_G4 *poly = &prim->g4.poly[0];
    s16 *x1 = &poly->x1;
    s16 *x2 = &poly->x2;
    u16 i0 = prim->g4.verts[0];
    u16 i1 = prim->g4.verts[1];
    u16 i2 = prim->g4.verts[2];
    mapPrimCtxVerticesRec_t *v0 = &vertices[i0];
    mapPrimCtxVerticesRec_t *v1 = &vertices[i1];
    mapPrimCtxVerticesRec_t *v2 = &vertices[i2];
    mapPrimCtxVerticesRec_t *v3;
    struct {
        s32 first[3];
        u32 last;
    } sz;
    s32 nearDepth, farDepth;
    s32 depth;
    s32 index;
    s32 layer;
    drawCmd_t *cmd;

    sz.last = 0;
    sz.first[2] = 0;
    sz.first[1] = 0;
    sz.first[0] = 0;
    gteFlag = 0;
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag != 0) {
        return;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->y0 * poly->x2
        - poly->x0 * poly->y2 - (s32)((u32)poly->y0 * (u32)poly->x1) - poly->y1 * poly->x2 <= 0) {
        if ((ctx->flags & 2) == 0) {
            return;
        }
    }
    gte_stsz3(&sz.first[0], &sz.first[1], &sz.first[2]);
    v3 = &vertices[prim->g4.verts[3]];
    gteSz0 = mapTransPers(&poly->x3, v3->x, v3->y, v3->z);
    gte_stsz(&sz.last);
    if (gteFlag != 0) {
        return;
    }
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131) && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131) &&
        !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131) && !((u16)poly->x3 < 0x201 && (u16)poly->y3 < 0x131)) {
        return;
    }
    farDepth = sz.first[2] > (s32)sz.last ? sz.first[2] : (s32)sz.last;
    nearDepth = sz.first[0] > sz.first[1] ? sz.first[0] : sz.first[1];
    depth = farDepth > nearDepth ? farDepth : nearDepth;
    depth += ctx->depthBias;
    index = (poly->pad1 << 8) + poly->pad2;
    if (index != 0) {
        cmd = &mapPrimPool[index & 0x7FFF];
        layer = depth + 256;
        if (layer < 4096) {
            cmd->type = -128;
            drawCmdGetVertex(cmd, 0)->x = poly->x0;
            drawCmdGetVertex(cmd, 0)->y = poly->y0;
            drawCmdGetVertex(cmd, 1)->x = poly->x1;
            drawCmdGetVertex(cmd, 1)->y = poly->y1;
            drawCmdGetVertex(cmd, 2)->x = poly->x2;
            drawCmdGetVertex(cmd, 2)->y = poly->y2;
            drawCmdGetVertex(cmd, 3)->x = poly->x3;
            drawCmdGetVertex(cmd, 3)->y = poly->y3;
            if (drawCmdLayerHead[layer] == NULL) {
                drawCmdLayerHead[layer] = cmd;
            } else {
                drawCmdLayerTail[layer]->next = cmd;
            }
            drawCmdLayerTail[layer] = cmd;
            cmd->next = NULL;
        }
    }
}
#else
INCLUDE_ASM(mapDrawPolyG4);
#endif

#ifdef NON_MATCHING
/* 249 of 251 words differ: redraft vs current header: 243/251 off; reg alloc/schedule differs (size 239 vs 251), ternary max, sz3 as separate u32 */
s32 mapDrawPolyFT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    mapPrimCtxVerticesRec_t *v0;
    mapPrimCtxVerticesRec_t *v1;
    mapPrimCtxVerticesRec_t *v2;
    mapPrimCtxVerticesRec_t *v3;
    POLY_FT4 *poly;
    drawCmd_t *cmd;
    s32 sz[3];
    u32 sz3;
    s32 layer;
    s32 depth;
    s32 depthB;

    v0 = &vertices[prim->ft4.verts[0]];
    v1 = &vertices[prim->ft4.verts[1]];
    v2 = &vertices[prim->ft4.verts[2]];
    sz3 = 0;
    sz[2] = 0;
    sz[1] = 0;
    sz[0] = 0;
    gteFlag = 0;
    poly = &prim->ft4.poly[0];
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag) {
        return gteFlag;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->x2 * poly->y0
        - poly->x0 * poly->y2 - poly->x1 * poly->y0 - poly->x2 * poly->y1 <= 0) {
        if (!(ctx->flags & 2)) {
            return 0;
        }
    }
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    v3 = &vertices[prim->ft4.verts[3]];
    gteSz0 = mapTransPers(&poly->x3, v3->x, v3->y, v3->z);
    gte_stsz(&sz3);
    if (gteFlag) {
        return gteFlag;
    }
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131)
        && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131)
        && !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)
        && !((u16)poly->x3 < 0x201 && (u16)poly->y3 < 0x131)) {
        return 0;
    }
    depth = (s32)sz3 > sz[2] ? (s32)sz3 : sz[2];
    depthB = sz[1] > sz[0] ? sz[1] : sz[0];
    depth = depth > depthB ? depth : depthB;
    depth += ctx->depthBias;
    if (poly->pad3 == 0) {
        return 0;
    }
    cmd = &mapPrimPool[poly->pad3 & 0x7FFF];
    layer = depth + 256;
    if (layer < 4096) {
        cmd->tv[0].x = poly->x0;
        cmd->tv[0].y = poly->y0;
        cmd->tv[1].x = poly->x1;
        cmd->tv[1].y = poly->y1;
        cmd->tv[2].x = poly->x2;
        cmd->tv[2].y = poly->y2;
        cmd->tv[3].x = poly->x3;
        cmd->tv[3].y = poly->y3;
        if (drawCmdLayerHead[layer]) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->next = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyFT4);
#endif

#ifdef NON_MATCHING
/* 251 of 251 words differ: redraft vs current header: all words off from frame start; not tuned, same shape as FT4 with gt4 poly (x3 at 0x2C, pad3 0x32, tcv) */
s32 mapDrawPolyGT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    mapPrimCtxVerticesRec_t *v0;
    mapPrimCtxVerticesRec_t *v1;
    mapPrimCtxVerticesRec_t *v2;
    mapPrimCtxVerticesRec_t *v3;
    POLY_GT4 *poly;
    drawCmd_t *cmd;
    s32 sz[3];
    u32 sz3;
    s32 layer;
    s32 depth;
    s32 depthB;

    v0 = &vertices[prim->gt4.verts[0]];
    v1 = &vertices[prim->gt4.verts[1]];
    v2 = &vertices[prim->gt4.verts[2]];
    sz3 = 0;
    sz[2] = 0;
    sz[1] = 0;
    sz[0] = 0;
    gteFlag = 0;
    poly = &prim->gt4.poly[0];
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag) {
        return gteFlag;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->x2 * poly->y0
        - poly->x0 * poly->y2 - poly->x1 * poly->y0 - poly->x2 * poly->y1 <= 0) {
        if (!(ctx->flags & 2)) {
            return 0;
        }
    }
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    v3 = &vertices[prim->gt4.verts[3]];
    gteSz0 = mapTransPers(&poly->x3, v3->x, v3->y, v3->z);
    gte_stsz(&sz3);
    if (gteFlag) {
        return gteFlag;
    }
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131)
        && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131)
        && !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)
        && !((u16)poly->x3 < 0x201 && (u16)poly->y3 < 0x131)) {
        return 0;
    }
    depth = (s32)sz3 > sz[2] ? (s32)sz3 : sz[2];
    depthB = sz[1] > sz[0] ? sz[1] : sz[0];
    depth = depth > depthB ? depth : depthB;
    depth += ctx->depthBias;
    if (poly->pad3 == 0) {
        return 0;
    }
    cmd = &mapPrimPool[poly->pad3 & 0x7FFF];
    layer = depth + 256;
    if (layer < 4096) {
        cmd->vtx.tcv[0].x = poly->x0;
        cmd->vtx.tcv[0].y = poly->y0;
        cmd->vtx.tcv[1].x = poly->x1;
        cmd->vtx.tcv[1].y = poly->y1;
        cmd->vtx.tcv[2].x = poly->x2;
        cmd->vtx.tcv[2].y = poly->y2;
        cmd->vtx.tcv[3].x = poly->x3;
        cmd->vtx.tcv[3].y = poly->y3;
        if (drawCmdLayerHead[layer]) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->next = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyGT4);
#endif
