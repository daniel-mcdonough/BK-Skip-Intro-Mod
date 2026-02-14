#include "modding.h"
#include "functions.h"
#include "prop.h"

#include "core2/abilityprogress.h"

/*
 * Skip Bottles' tutorial in Spiral Mountain.
 *
 * Hooks the actor spawn list to intercept tutorial Bottles (the intro molehill).
 * When he spawns, we set the "skipped tutorial" flag, unlock all SM abilities,
 * and despawn him so the player goes straight to gameplay.
 */

// Not declared in functions.h but present in the symbol file.
extern void ability_setHasUsed(enum ability_used ability);
extern void fileProgressFlag_set(enum file_progress_e index, s32 set);
extern void honeycombscore_set(enum honeycomb_e indx, s32 val);

#define ACTOR_12B_TUTORIAL_BOTTLES  0x12B

static void (*originalBottlesUpdate)(Actor *) = NULL;
static int abilitiesUnlocked = 0;

static void unlock_all_sm_abilities(void) {
    if (abilitiesUnlocked) return;

    // Unlock all Spiral Mountain abilities (mirrors __chSmBottles_skipIntroTutorial)
    ability_unlock(ABILITY_F_DIVE);
    ability_unlock(ABILITY_4_CLAW_SWIPE);
    ability_unlock(ABILITY_C_ROLL);
    ability_unlock(ABILITY_B_RATATAT_RAP);
    ability_unlock(ABILITY_0_BARGE);
    ability_unlock(ABILITY_A_HOLD_A_JUMP_HIGHER);
    ability_unlock(ABILITY_7_FEATHERY_FLAP);
    ability_unlock(ABILITY_8_FLAP_FLIP);
    ability_unlock(ABILITY_5_CLIMB);
    ability_unlock(ABILITY_3_CAMERA_CONTROL);

    // Mark abilities as used (suppresses first-use sound effects)
    ability_setHasUsed(ABILITY_USED_JUMP);
    ability_setHasUsed(ABILITY_USED_FLAP);
    ability_setHasUsed(ABILITY_USED_FLIP);
    ability_setHasUsed(ABILITY_USED_SWIM);
    ability_setHasUsed(ABILITY_USED_CLIMB);
    ability_setHasUsed(ABILITY_USED_BEAK_BARGE);
    ability_setHasUsed(ABILITY_USED_CLAW);
    ability_setHasUsed(ABILITY_USED_TWIRL);
    ability_setHasUsed(ABILITY_USED_PECK);

    // Set game flags
    fileProgressFlag_set(FILEPROG_DB_SKIPPED_TUTORIAL, 1);
    mapSpecificFlags_set(SM_SPECIFIC_FLAG_3_ALL_SM_ABILITIES_LEARNED, 1);
    mapSpecificFlags_set(SM_SPECIFIC_FLAG_1_TALKED_TO_BOTTLES, 1);
    mapSpecificFlags_set(SM_SPECIFIC_FLAG_C, 1);
    mapSpecificFlags_set(SM_SPECIFIC_FLAG_F, 1);

    // Skip first-time jigsaw puzzle dialogs in Grunty's Lair
    fileProgressFlag_set(FILEPROG_A7_NEAR_PUZZLE_PODIUM_TEXT, 1);
    fileProgressFlag_set(FILEPROG_16_STOOD_ON_JIGSAW_PODIUM, 1);
    fileProgressFlag_set(FILEPROG_17_HAS_HAD_ENOUGH_JIGSAW_PIECES, 1);

    // Pre-collect all 6 Spiral Mountain honeycombs (+1 health bar)
    honeycombscore_set(HONEYCOMB_13_SM_STUMP, 1);
    honeycombscore_set(HONEYCOMB_14_SM_WATERFALL, 1);
    honeycombscore_set(HONEYCOMB_15_SM_UNDERWATER, 1);
    honeycombscore_set(HONEYCOMB_16_SM_TREE, 1);
    honeycombscore_set(HONEYCOMB_17_SM_COLLIWOBBLE, 1);
    honeycombscore_set(HONEYCOMB_18_SM_QUARRIES, 1);

    abilitiesUnlocked = 1;
}

static void bottlesUpdateWrapper(Actor *actor) {
    // Intro Bottles (type 1): skip tutorial dialogue and despawn
    if (actor->actorTypeSpecificField == 1) {
        unlock_all_sm_abilities();

        // Despawn the molehill partner if it exists
        if (actor->partnerActor) {
            marker_despawn(actor->partnerActor);
        }
        marker_despawn(actor->marker);
        return;
    }

    // All other Bottles molehills: run normally
    // (they'll see FILEPROG_DB_SKIPPED_TUTORIAL is set and give snarky dialogue)
    if (originalBottlesUpdate) {
        originalBottlesUpdate(actor);
    }
}

RECOMP_HOOK("spawnableActorList_add") void on_spawnable_actor_list_add(ActorInfo *arg0, Actor *(*arg1)(s32[3], s32, ActorInfo *, u32), u32 arg2) {
    if (arg0->actorId == ACTOR_12B_TUTORIAL_BOTTLES) {
        if (arg0->update_func != bottlesUpdateWrapper) {
            originalBottlesUpdate = arg0->update_func;
            arg0->update_func = bottlesUpdateWrapper;
        }
    }
}
