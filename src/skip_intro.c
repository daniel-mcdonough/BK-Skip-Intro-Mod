#include "modding.h"

/*
 * Skip cutscenes by patching transitionToMap.
 * - New game intro cutscenes -> Spiral Mountain gameplay
 * - First lair entrance cutscene -> Grunty's Lair MM lobby
 */

// Internal functions called by the original transitionToMap.
// See bk-decomp/src/core2/code_5C870.c
extern void func_802E40D0(int map, int exit);
extern void func_802E40E8(int transition);
extern void func_802E40C4(int arg0);

RECOMP_PATCH void transitionToMap(int map, int exit, int transition) {
    switch (map) {
        // New game intro cutscene chain -> Spiral Mountain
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
            map = 0x01; // MAP_1_SM_SPIRAL_MOUNTAIN
            exit = 0;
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
