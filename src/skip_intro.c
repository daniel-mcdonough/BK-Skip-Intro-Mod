#include "modding.h"
#include "functions.h"
#include "prop.h"
#include "core2/abilityprogress.h"

/*
 * Skip cutscenes and start new games directly in Grunty's Lair.
 *
 * Patches transitionToMap to intercept:
 * - New game intro cutscenes -> GL MM lobby (with all SM abilities/items)
 * - First lair entrance cutscene -> GL MM lobby
 *
 * Compatible with ProxyBK's SkipIt mod (no overlapping patches).
 * Ability unlocks are done here since we skip SM entirely and
 * SkipIt's Bottles hooks won't fire without visiting SM.
 *
 * clearScoreStates() runs during file selection (before transitionToMap),
 * so flags/abilities set here survive the map load.
 */

// Internal functions called by the original transitionToMap.
// See bk-decomp/src/core2/code_5C870.c
extern void func_802E40D0(s32 map, s32 exit);
extern void func_802E40E8(s32 transition);
extern void func_802E40C4(s32 arg0);

// Not declared in functions.h but present in the symbol file.
extern void ability_setHasUsed(enum ability_used ability);
extern void fileProgressFlag_set(enum file_progress_e index, s32 set);
extern void honeycombscore_set(enum honeycomb_e indx, s32 val);

static void init_new_game_state(void) {
    // Unlock all Spiral Mountain abilities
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
    fileProgressFlag_set(FILEPROG_BD_ENTER_LAIR_CUTSCENE, 1);

    // Skip first-time jigsaw puzzle dialogs in Grunty's Lair
    fileProgressFlag_set(FILEPROG_A7_NEAR_PUZZLE_PODIUM_TEXT, 1);
    fileProgressFlag_set(FILEPROG_16_STOOD_ON_JIGSAW_PODIUM, 1);
    fileProgressFlag_set(FILEPROG_17_HAS_HAD_ENOUGH_JIGSAW_PIECES, 1);

    // Skip Bottles' note door tutorial near the 50-note door
    ability_unlock(ABILITY_13_1ST_NOTEDOOR);
    fileProgressFlag_set(FILEPROG_99_PAST_50_NOTE_DOOR_TEXT, 1);

    // Pre-collect all 6 Spiral Mountain honeycombs (+1 health bar)
    honeycombscore_set(HONEYCOMB_13_SM_STUMP, 1);
    honeycombscore_set(HONEYCOMB_14_SM_WATERFALL, 1);
    honeycombscore_set(HONEYCOMB_15_SM_UNDERWATER, 1);
    honeycombscore_set(HONEYCOMB_16_SM_TREE, 1);
    honeycombscore_set(HONEYCOMB_17_SM_COLLIWOBBLE, 1);
    honeycombscore_set(HONEYCOMB_18_SM_QUARRIES, 1);
}

RECOMP_PATCH void transitionToMap(enum map_e map, s32 exit, s32 transition) {
    switch (map) {
        // New game intro cutscene chain -> Grunty's Lair
        case 0x7B: // MAP_7B_CS_INTRO_GL_DINGPOT_1
        case 0x7C: // MAP_7C_CS_INTRO_BANJOS_HOUSE_1
        case 0x7D: // MAP_7D_CS_SPIRAL_MOUNTAIN_1
        case 0x7E: // MAP_7E_CS_SPIRAL_MOUNTAIN_2
        case 0x81: // MAP_81_CS_INTRO_GL_DINGPOT_2
        case 0x85: // MAP_85_CS_SPIRAL_MOUNTAIN_3 (new game starts here)
        case 0x86: // MAP_86_CS_SPIRAL_MOUNTAIN_4
        case 0x87: // MAP_87_CS_SPIRAL_MOUNTAIN_5
        case 0x88: // MAP_88_CS_SPIRAL_MOUNTAIN_6
        case 0x89: // MAP_89_CS_INTRO_BANJOS_HOUSE_2
        case 0x8A: // MAP_8A_CS_INTRO_BANJOS_HOUSE_3
        case 0x94: // MAP_94_CS_INTRO_SPIRAL_7
            init_new_game_state();
            map = 0x69; // MAP_69_GL_MM_LOBBY
            exit = 0x12;
            transition = 1;
            break;

        // First lair entrance cutscene -> GL Mumbo's Mountain lobby
        case 0x82: // MAP_82_CS_ENTERING_GL_MACHINE_ROOM
            map = 0x69; // MAP_69_GL_MM_LOBBY
            exit = 0x12;
            transition = 1;
            break;
    }

    func_802E40D0(map, exit);
    func_802E40E8(transition);
    func_802E40C4(1);
}
