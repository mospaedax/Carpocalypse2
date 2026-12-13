#include "sdl3_input.h"

#include "sdl3.h"

#include "globvars.h"
#include "joystick.h"
#include "opponent.h"

#include <SDL3/SDL.h>

int gASCII_table[151];
int gASCII_shift_table[151];
int gScan_code[SDL_SCANCODE_COUNT];
int gJoystick_deadzone = 8000;

void Win32InitInputDevice(void) {
}

void KeyBegin(void) {
    memset(gASCII_table, 0, sizeof(gASCII_table));
    memset(gASCII_shift_table, 0, sizeof(gASCII_shift_table));

    gASCII_table[11] = '0';
    gASCII_table[12] = '1';
    gASCII_table[13] = '2';
    gASCII_table[14] = '3';
    gASCII_table[15] = '4';
    gASCII_table[16] = '5';
    gASCII_table[17] = '6';
    gASCII_table[18] = '7';
    gASCII_table[19] = '8';
    gASCII_table[20] = '9';
    gASCII_table[21] = 'a';
    gASCII_table[22] = 'b';
    gASCII_table[23] = 'c';
    gASCII_table[24] = 'd';
    gASCII_table[25] = 'e';
    gASCII_table[26] = 'f';
    gASCII_table[27] = 'g';
    gASCII_table[28] = 'h';
    gASCII_table[29] = 'i';
    gASCII_table[30] = 'j';
    gASCII_table[31] = 'k';
    gASCII_table[32] = 'l';
    gASCII_table[33] = 'm';
    gASCII_table[34] = 'n';
    gASCII_table[35] = 'o';
    gASCII_table[36] = 'p';
    gASCII_table[37] = 'q';
    gASCII_table[38] = 'r';
    gASCII_table[39] = 's';
    gASCII_table[40] = 't';
    gASCII_table[41] = 'u';
    gASCII_table[42] = 'v';
    gASCII_table[43] = 'w';
    gASCII_table[44] = 'x';
    gASCII_table[45] = 'y';
    gASCII_table[46] = 'z';
    gASCII_table[48] = '-';
    gASCII_table[49] = '=';
    gASCII_table[50] = 0x7f;
    gASCII_table[51] = '\r';
    gASCII_table[52] = '\r';
    gASCII_table[53] = '\t';
    gASCII_table[58] = '.';
    gASCII_table[59] = ',';
    gASCII_table[63] = 0x1b;
    gASCII_table[106] = ' ';

    memcpy(gASCII_shift_table, gASCII_table, sizeof(gASCII_table));

    gASCII_shift_table[21] = 'A';
    gASCII_shift_table[22] = 'B';
    gASCII_shift_table[23] = 'C';
    gASCII_shift_table[24] = 'D';
    gASCII_shift_table[25] = 'E';
    gASCII_shift_table[26] = 'F';
    gASCII_shift_table[27] = 'G';
    gASCII_shift_table[28] = 'H';
    gASCII_shift_table[29] = 'I';
#if defined(CARPOCALYPSE2_FIX_BUGS)
    gASCII_shift_table[30] = 'J';
#endif
    gASCII_shift_table[31] = 'K';
    gASCII_shift_table[32] = 'L';
    gASCII_shift_table[33] = 'M';
    gASCII_shift_table[34] = 'N';
    gASCII_shift_table[35] = 'O';
    gASCII_shift_table[36] = 'P';
    gASCII_shift_table[37] = 'Q';
    gASCII_shift_table[38] = 'R';
    gASCII_shift_table[39] = 'S';
    gASCII_shift_table[40] = 'T';
    gASCII_shift_table[41] = 'U';
    gASCII_shift_table[42] = 'V';
    gASCII_shift_table[43] = 'W';
    gASCII_shift_table[44] = 'X';
    gASCII_shift_table[45] = 'Y';
    gASCII_shift_table[46] = 'Z';

    memset(gScan_code, 0, sizeof(gScan_code));

    gScan_code[12] = 0xff;
    gScan_code[13] = 0xff;
    gScan_code[14] = 0xff;
    gScan_code[15] = 0xff;
    gScan_code[16] = SDL_SCANCODE_CAPSLOCK;
    gScan_code[17] = SDL_SCANCODE_RSHIFT;
    gScan_code[18] = SDL_SCANCODE_RALT;
    gScan_code[19] = SDL_SCANCODE_RCTRL;
    gScan_code[20] = SDL_SCANCODE_LSHIFT;
    gScan_code[21] = SDL_SCANCODE_LALT;
    gScan_code[22] = SDL_SCANCODE_LCTRL;
    gScan_code[23] = SDL_SCANCODE_0;
    gScan_code[24] = SDL_SCANCODE_1;
    gScan_code[25] = SDL_SCANCODE_2;
    gScan_code[26] = SDL_SCANCODE_3;
    gScan_code[27] = SDL_SCANCODE_4;
    gScan_code[28] = SDL_SCANCODE_5;
    gScan_code[29] = SDL_SCANCODE_6;
    gScan_code[30] = SDL_SCANCODE_7;
    gScan_code[31] = SDL_SCANCODE_8;
    gScan_code[32] = SDL_SCANCODE_9;
    gScan_code[33] = SDL_SCANCODE_A;
    gScan_code[34] = SDL_SCANCODE_B;
    gScan_code[35] = SDL_SCANCODE_C;
    gScan_code[36] = SDL_SCANCODE_D;
    gScan_code[37] = SDL_SCANCODE_E;
    gScan_code[38] = SDL_SCANCODE_F;
    gScan_code[39] = SDL_SCANCODE_G;
    gScan_code[40] = SDL_SCANCODE_H;
    gScan_code[41] = SDL_SCANCODE_I;
    gScan_code[42] = SDL_SCANCODE_J;
    gScan_code[43] = SDL_SCANCODE_K;
    gScan_code[44] = SDL_SCANCODE_L;
    gScan_code[45] = SDL_SCANCODE_M;
    gScan_code[46] = SDL_SCANCODE_N;
    gScan_code[47] = SDL_SCANCODE_O;
    gScan_code[48] = SDL_SCANCODE_P;
    gScan_code[49] = SDL_SCANCODE_Q;
    gScan_code[50] = SDL_SCANCODE_R;
    gScan_code[51] = SDL_SCANCODE_S;
    gScan_code[52] = SDL_SCANCODE_T;
    gScan_code[53] = SDL_SCANCODE_U;
    gScan_code[54] = SDL_SCANCODE_V;
    gScan_code[55] = SDL_SCANCODE_W;
    gScan_code[56] = SDL_SCANCODE_X;
    gScan_code[57] = SDL_SCANCODE_Y;
    gScan_code[58] = SDL_SCANCODE_Z;
    gScan_code[59] = SDL_SCANCODE_GRAVE;
    gScan_code[60] = SDL_SCANCODE_MINUS;
    gScan_code[61] = SDL_SCANCODE_EQUALS;
    gScan_code[62] = SDL_SCANCODE_BACKSPACE;
    gScan_code[63] = SDL_SCANCODE_RETURN;
    gScan_code[64] = SDL_SCANCODE_KP_ENTER;
    gScan_code[65] = SDL_SCANCODE_TAB;
    gScan_code[66] = SDL_SCANCODE_SLASH;
    gScan_code[67] = SDL_SCANCODE_BACKSLASH;
    gScan_code[68] = SDL_SCANCODE_SEMICOLON;
    gScan_code[69] = SDL_SCANCODE_APOSTROPHE;
    gScan_code[70] = SDL_SCANCODE_PERIOD;
    gScan_code[71] = SDL_SCANCODE_COMMA;
    gScan_code[72] = SDL_SCANCODE_LEFTBRACKET;
    gScan_code[73] = SDL_SCANCODE_RIGHTBRACKET;
    gScan_code[74] = 0;
    gScan_code[75] = SDL_SCANCODE_ESCAPE;
    gScan_code[76] = SDL_SCANCODE_INSERT;
    gScan_code[77] = SDL_SCANCODE_DELETE;
    gScan_code[78] = SDL_SCANCODE_HOME;
    gScan_code[79] = SDL_SCANCODE_END;
    gScan_code[80] = SDL_SCANCODE_PAGEUP;
    gScan_code[81] = SDL_SCANCODE_PAGEDOWN;
    gScan_code[82] = SDL_SCANCODE_LEFT;
    gScan_code[83] = SDL_SCANCODE_RIGHT;
    gScan_code[84] = SDL_SCANCODE_UP;
    gScan_code[85] = SDL_SCANCODE_DOWN;
    gScan_code[86] = SDL_SCANCODE_NUMLOCKCLEAR;
    gScan_code[87] = SDL_SCANCODE_KP_DIVIDE;
    gScan_code[88] = SDL_SCANCODE_KP_MULTIPLY;
    gScan_code[89] = SDL_SCANCODE_KP_MINUS;
    gScan_code[90] = SDL_SCANCODE_KP_PLUS;
    gScan_code[91] = SDL_SCANCODE_KP_DECIMAL;
    gScan_code[92] = 0;
    gScan_code[93] = SDL_SCANCODE_KP_0;
    gScan_code[94] = SDL_SCANCODE_KP_1;
    gScan_code[95] = SDL_SCANCODE_KP_2;
    gScan_code[96] = SDL_SCANCODE_KP_3;
    gScan_code[97] = SDL_SCANCODE_KP_4;
    gScan_code[98] = SDL_SCANCODE_KP_5;
    gScan_code[99] = SDL_SCANCODE_KP_6;
    gScan_code[100] = SDL_SCANCODE_KP_7;
    gScan_code[101] = SDL_SCANCODE_KP_8;
    gScan_code[102] = SDL_SCANCODE_KP_9;
    gScan_code[103] = SDL_SCANCODE_F1;
    gScan_code[104] = SDL_SCANCODE_F2;
    gScan_code[105] = SDL_SCANCODE_F3;
    gScan_code[106] = SDL_SCANCODE_F4;
    gScan_code[107] = SDL_SCANCODE_F5;
    gScan_code[108] = SDL_SCANCODE_F6;
    gScan_code[109] = SDL_SCANCODE_F7;
    gScan_code[110] = SDL_SCANCODE_F8;
    gScan_code[111] = SDL_SCANCODE_F9;
    gScan_code[112] = SDL_SCANCODE_F10;
    gScan_code[113] = SDL_SCANCODE_F11;
    gScan_code[114] = SDL_SCANCODE_F12;
    gScan_code[115] = SDL_SCANCODE_SYSREQ;
    gScan_code[116] = SDL_SCANCODE_SCROLLLOCK;
    gScan_code[117] = 0xff;
    gScan_code[118] = SDL_SCANCODE_SPACE;
}

void CloseDirectInput(void) {
}

/* Gamepad as keyboard.
 *
 * The retail joystick path (SetJoystickArrays) only knows four buttons and
 * needs every action rebound by hand, so the first SDL gamepad is also fed
 * into the key array as if the matching keys were held:
 *
 *  - in the front end (and anywhere outside a race) it drives the menus:
 *    D-pad / left stick = cursor keys, A = Return, B and Start = Escape;
 *  - in a race it presses the key currently bound to each driving action
 *    (gKey_mapping), so it follows whatever the player configured in
 *    Options > Controls: stick / D-pad steer, A / R2 / up accelerate,
 *    B / L2 / down brake, X handbrake, Y recover, L1 repair, R1 horn,
 *    Start = Escape (pause menu).
 *
 * Key indices are the game's key array indices (KEYNAMES.TXT line - 2). */
extern int gKey_mapping[77];
extern int gCarpocalypse2_frontend_active;

#define C2_KEY_ESCAPE 63
#define C2_KEY_RETURN 51
#define C2_KEY_LEFT 70
#define C2_KEY_RIGHT 71
#define C2_KEY_UP 72
#define C2_KEY_DOWN 73

#define C2_ACTION_LEFT 47
#define C2_ACTION_RIGHT 48
#define C2_ACTION_ACCELERATE 49
#define C2_ACTION_BRAKE 50
#define C2_ACTION_REPAIR 45
#define C2_ACTION_HORN 58
#define C2_ACTION_HANDBRAKE 54
#define C2_ACTION_RECOVER 60

#define C2_GAMEPAD_STICK_DEADZONE 12000
#define C2_GAMEPAD_TRIGGER_THRESHOLD 8000

static void GamepadPressKey(int* pKeys, int pMark, int pKey) {
    if (pKey < 0 || pKey >= 151) {
        return;
    }
    pKeys[pKey] = pMark;
    gKeys_pressed = gKeys_pressed << 8 | (pKey + 1);
}

static void GamepadPressAction(int* pKeys, int pMark, int pAction) {
    GamepadPressKey(pKeys, pMark, gKey_mapping[pAction]);
}

static void SetKeysFromGamepad(int* pKeys, int pMark) {
    SDL_Gamepad* pad;
    Sint16 x;
    Sint16 y;
    int left;
    int right;
    int up;
    int down;

    if (g_Count_Joystick_infos < 1 || g_Joystick_infos[0].gamepad == NULL) {
        return;
    }
    pad = g_Joystick_infos[0].gamepad;
    x = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX);
    y = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY);
    left = SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || x < -C2_GAMEPAD_STICK_DEADZONE;
    right = SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || x > C2_GAMEPAD_STICK_DEADZONE;
    up = SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_UP) || y < -C2_GAMEPAD_STICK_DEADZONE;
    down = SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || y > C2_GAMEPAD_STICK_DEADZONE;

    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_START)) {
        GamepadPressKey(pKeys, pMark, C2_KEY_ESCAPE);
    }

    if (gCarpocalypse2_frontend_active || !gProgram_state.racing) {
        if (left) {
            GamepadPressKey(pKeys, pMark, C2_KEY_LEFT);
        }
        if (right) {
            GamepadPressKey(pKeys, pMark, C2_KEY_RIGHT);
        }
        if (up) {
            GamepadPressKey(pKeys, pMark, C2_KEY_UP);
        }
        if (down) {
            GamepadPressKey(pKeys, pMark, C2_KEY_DOWN);
        }
        if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH)) {
            GamepadPressKey(pKeys, pMark, C2_KEY_RETURN);
        }
        if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_EAST)) {
            GamepadPressKey(pKeys, pMark, C2_KEY_ESCAPE);
        }
        return;
    }

    if (left) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_LEFT);
    }
    if (right) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_RIGHT);
    }
    if (up
            || SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH)
            || SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > C2_GAMEPAD_TRIGGER_THRESHOLD) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_ACCELERATE);
    }
    if (down
            || SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_EAST)
            || SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > C2_GAMEPAD_TRIGGER_THRESHOLD) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_BRAKE);
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_WEST)) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_HANDBRAKE);
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_NORTH)) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_RECOVER);
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_REPAIR);
    }
    if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) {
        GamepadPressAction(pKeys, pMark, C2_ACTION_HORN);
    }
}

/* Test automation: if "autokeys.txt" exists in the working directory (the
 * game data folder), each line "<start_ms> <hold_ms> <KEY>" holds KEY down
 * from start_ms (since the first key poll) for hold_ms. KEY is RETURN,
 * ESCAPE, UP, DOWN, LEFT, RIGHT, or an in-race action: ACCEL, BRAKE, STEERL,
 * STEERR, HANDBRAKE, RECOVER, REPAIR. '#' starts a comment. Lets a race be
 * started and driven unattended (adb key events are too short for the
 * game's key-state polling). */
#define C2_AUTOKEYS_MAX 256
static struct {
    Uint64 start;
    Uint64 end;
    int key;
    int is_action;
} gAutokeys[C2_AUTOKEYS_MAX];
static int gAutokeys_count = -1;
static Uint64 gAutokeys_t0;
/* Test-only per-impact log (car.c FUN_0041deb0), open while autokeys are active. */
FILE* gC2_test_impact_log;

static void LoadAutokeys(void) {
    static const struct { const char* name; int key; int is_action; } names[] = {
        { "RETURN", C2_KEY_RETURN, 0 }, { "ESCAPE", C2_KEY_ESCAPE, 0 },
        { "UP", C2_KEY_UP, 0 }, { "DOWN", C2_KEY_DOWN, 0 },
        { "LEFT", C2_KEY_LEFT, 0 }, { "RIGHT", C2_KEY_RIGHT, 0 },
        { "ACCEL", C2_ACTION_ACCELERATE, 1 }, { "BRAKE", C2_ACTION_BRAKE, 1 },
        { "STEERL", C2_ACTION_LEFT, 1 }, { "STEERR", C2_ACTION_RIGHT, 1 },
        { "HANDBRAKE", C2_ACTION_HANDBRAKE, 1 }, { "RECOVER", C2_ACTION_RECOVER, 1 },
        { "REPAIR", C2_ACTION_REPAIR, 1 },
        { "WATER", -1, 2 }, /* test: teleport the player car over the nearest water face */
        { "RAM", -1, 3 }, /* test: park opponent 0 stationary 12 units ahead of the player */
        { "PUP", -1, 4 }, /* test: teleport the player car 6 units in front of the nearest power-up pickup */
    };
    char line[128];
    char name[32];
    unsigned long start;
    unsigned long hold;
    size_t i;
    FILE* f;

    gAutokeys_count = 0;
    gAutokeys_t0 = SDL_GetTicks();
    f = fopen("autokeys.txt", "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && gAutokeys_count < C2_AUTOKEYS_MAX) {
        if (line[0] == '#' || sscanf(line, "%lu %lu %31s", &start, &hold, name) != 3) {
            continue;
        }
        for (i = 0; i < SDL_arraysize(names); i++) {
            if (SDL_strcasecmp(name, names[i].name) == 0) {
                gAutokeys[gAutokeys_count].start = start;
                gAutokeys[gAutokeys_count].end = start + hold;
                gAutokeys[gAutokeys_count].key = names[i].key;
                gAutokeys[gAutokeys_count].is_action = names[i].is_action;
                gAutokeys_count++;
                break;
            }
        }
    }
    fclose(f);
    SDL_Log("autokeys: %d scripted key presses loaded", gAutokeys_count);
}

extern br_actor* gTrack_actor;
extern br_actor* gCamera;
extern br_actor* gUniverse_actor;
extern int gPling_materials;
br_uint_16 C2_HOOK_CDECL BrActorToActorMatrix34(br_matrix34* m, br_actor* a, br_actor* b);

static void FindNearestWaterFace(br_actor* pActor, const br_vector3* pFrom, br_vector3* pBest, br_scalar* pBest_d2) {
    br_actor* child;
    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL) {
        br_model* m = pActor->model;
        br_matrix34 mat;
        int f;
        BrActorToActorMatrix34(&mat, pActor, gTrack_actor);
        for (f = 0; f < m->nfaces; f++) {
            br_material* mt = m->faces[f].material != NULL ? m->faces[f].material : pActor->material;
            br_vector3 c, w;
            br_scalar dx, dz, d2;
            int k;
            if (mt == NULL || mt->identifier == NULL || mt->identifier[0] != '!') continue;
            c.v[0] = c.v[1] = c.v[2] = 0.f;
            for (k = 0; k < 3; k++) {
                c.v[0] += m->vertices[m->faces[f].vertices[k]].p.v[0] / 3.f;
                c.v[1] += m->vertices[m->faces[f].vertices[k]].p.v[1] / 3.f;
                c.v[2] += m->vertices[m->faces[f].vertices[k]].p.v[2] / 3.f;
            }
            w.v[0] = c.v[0] * mat.m[0][0] + c.v[1] * mat.m[1][0] + c.v[2] * mat.m[2][0] + mat.m[3][0];
            w.v[1] = c.v[0] * mat.m[0][1] + c.v[1] * mat.m[1][1] + c.v[2] * mat.m[2][1] + mat.m[3][1];
            w.v[2] = c.v[0] * mat.m[0][2] + c.v[1] * mat.m[1][2] + c.v[2] * mat.m[2][2] + mat.m[3][2];
            dx = w.v[0] - pFrom->v[0]; dz = w.v[2] - pFrom->v[2];
            d2 = dx * dx + dz * dz;
            if (d2 < *pBest_d2) { *pBest_d2 = d2; *pBest = w; }
        }
    }
    for (child = pActor->children; child != NULL; child = child->next) {
        FindNearestWaterFace(child, pFrom, pBest, pBest_d2);
    }
}

static void TeleportPlayerOverWater(void) {
    tCar_spec* car = &gProgram_state.current_car;
    br_vector3 best;
    br_scalar d2 = 1e30f;
    if (gTrack_actor == NULL || car->car_master_actor == NULL) return;
    FindNearestWaterFace(gTrack_actor, &car->car_master_actor->t.t.translate.t, &best, &d2);
    if (d2 >= 1e30f) { SDL_Log("autokeys WATER: no water face found"); return; }
    SDL_Log("autokeys WATER: teleport to (%.2f, %.2f, %.2f), %.1f away", best.v[0], best.v[1], best.v[2], SDL_sqrtf(d2));
    car->car_master_actor->t.t.translate.t = best;
    car->car_master_actor->t.t.translate.t.v[1] += 0.5f;
    BrMatrix34Copy(&car->collision_info->transform_matrix, &car->car_master_actor->t.t.mat);
    BrVector3Set(&car->collision_info->v, 0.f, 0.f, 0.f);
    BrVector3Set(&car->collision_info->omega, 0.f, 0.f, 0.f);
}

static void FindNearestPowerup(br_actor* pActor, const br_vector3* pFrom, br_actor** pBest, br_scalar* pBest_d2) {
    br_actor* child;
    if (pActor->identifier != NULL && (unsigned char)pActor->identifier[1] == 0xa3
            && pActor->render_style != BR_RSTYLE_NONE) {
        br_matrix34 mat;
        br_scalar dx, dz, d2;
        BrActorToActorMatrix34(&mat, pActor, gTrack_actor);
        dx = mat.m[3][0] - pFrom->v[0];
        dz = mat.m[3][2] - pFrom->v[2];
        d2 = dx * dx + dz * dz;
        if (d2 > 4.f && d2 < *pBest_d2) { *pBest_d2 = d2; *pBest = pActor; }
    }
    for (child = pActor->children; child != NULL; child = child->next) {
        FindNearestPowerup(child, pFrom, pBest, pBest_d2);
    }
}

static void TeleportPlayerToPowerup(void) {
    tCar_spec* car = &gProgram_state.current_car;
    br_actor* best = NULL;
    br_scalar d2 = 1e30f;
    br_matrix34 mat;
    br_matrix34* m;
    if (gTrack_actor == NULL || car->car_master_actor == NULL) return;
    FindNearestPowerup(gTrack_actor, &car->car_master_actor->t.t.translate.t, &best, &d2);
    if (best == NULL) { SDL_Log("autokeys PUP: no power-up found"); return; }
    BrActorToActorMatrix34(&mat, best, gTrack_actor);
    m = &car->car_master_actor->t.t.mat;
    SDL_Log("autokeys PUP: '%s' at (%.2f, %.2f, %.2f), %.1f away", best->identifier, mat.m[3][0], mat.m[3][1], mat.m[3][2], SDL_sqrtf(d2));
    /* keep heading; put the pickup 6 units ahead (forward is -z) */
    m->m[3][0] = mat.m[3][0] + 6.f * m->m[2][0];
    m->m[3][1] = mat.m[3][1] + 0.3f;
    m->m[3][2] = mat.m[3][2] + 6.f * m->m[2][2];
    BrMatrix34Copy(&car->collision_info->transform_matrix, m);
    BrVector3Set(&car->collision_info->v, 0.f, 0.f, 0.f);
    BrVector3Set(&car->collision_info->omega, 0.f, 0.f, 0.f);
}

tCar_spec* gC2_test_ram_car;
static Uint64 gC2_test_ram_until;

/* debugger hook: lldb sets a write watchpoint on *pWatch */
__attribute__((noinline)) void C2TestRamArmed(volatile float* pWatch) {
    SDL_Log("autokeys RAM: watch %p", (void*)pWatch);
}

static void ParkOpponentAhead(void) {
    tCar_spec* car = &gProgram_state.current_car;
    tCar_spec* opp;
    br_matrix34* m;
    br_matrix34* om;

    if (car->car_master_actor == NULL || GetCarCount(eVehicle_opponent) <= 0) return;
    opp = GetCarSpec(eVehicle_opponent, 0);
    if (opp == NULL || opp->car_master_actor == NULL || opp->collision_info == NULL) return;
    m = &car->car_master_actor->t.t.mat;
    om = &opp->car_master_actor->t.t.mat;
    BrMatrix34Copy(om, m);
    /* forward is -z in car space */
    om->m[3][0] = m->m[3][0] - 12.f * m->m[2][0];
    om->m[3][1] = m->m[3][1] - 12.f * m->m[2][1] + 0.1f;
    om->m[3][2] = m->m[3][2] - 12.f * m->m[2][2];
    BrMatrix34Copy(&opp->collision_info->transform_matrix, om);
    BrVector3Set(&opp->collision_info->v, 0.f, 0.f, 0.f);
    BrVector3Set(&opp->collision_info->omega, 0.f, 0.f, 0.f);
    gC2_test_ram_car = opp;
    gC2_test_ram_until = SDL_GetTicks() + 8000;
    C2TestRamArmed(&opp->collision_info->v.v[1]);
    SDL_Log("autokeys RAM: opponent parked, M player=%.3f opp=%.3f", (double)car->collision_info->M, (double)opp->collision_info->M);
}

/* test: report the first place where the parked RAM opponent's v.y exceeds 20 */
void C2TestCheckRamV(const char* pWhere) {
    static int reported;
    static float last;
    tPhysics_object* b;
    if (reported || gC2_test_ram_car == NULL || gC2_test_ram_car->collision_info == NULL) return;
    b = gC2_test_ram_car->collision_info;
    if (b->v.v[1] > 20.f) {
        reported = 1;
        SDL_Log("RAMV: B.v.y %.3f -> %.3f at %s", (double)last, (double)b->v.v[1], pWhere);
    }
    last = b->v.v[1];
}

static void LogRamPair(void) {
    static FILE* f;
    tPhysics_object* a;
    tPhysics_object* b;

    if (gC2_test_ram_car == NULL || SDL_GetTicks() > gC2_test_ram_until || gProgram_state.current_car.collision_info == NULL) return;
    if (f == NULL) f = fopen("ram.txt", "w");
    if (f == NULL) return;
    a = gProgram_state.current_car.collision_info;
    b = gC2_test_ram_car->collision_info;
    fprintf(f, "%llu A v=(%.3f %.3f %.3f) w=%.3f M=%.3f dmg=%d | B v=(%.3f %.3f %.3f) w=%.3f M=%.3f dmg=%d | P=(%.3f %.3f %.3f) KE=%.3f\n",
        (unsigned long long)(SDL_GetTicks() - gAutokeys_t0),
        (double)a->v.v[0], (double)a->v.v[1], (double)a->v.v[2], (double)BrVector3Length(&a->omega), (double)a->M,
        gProgram_state.current_car.damage_units[0].damage_level,
        (double)b->v.v[0], (double)b->v.v[1], (double)b->v.v[2], (double)BrVector3Length(&b->omega), (double)b->M,
        gC2_test_ram_car->damage_units[0].damage_level,
        (double)(a->M * a->v.v[0] + b->M * b->v.v[0]), (double)(a->M * a->v.v[1] + b->M * b->v.v[1]), (double)(a->M * a->v.v[2] + b->M * b->v.v[2]),
        (double)(0.5f * a->M * BrVector3LengthSquared(&a->v) + 0.5f * b->M * BrVector3LengthSquared(&b->v)));
    fflush(f);
}

static void SetKeysFromAutokeys(int* pKeys, int pMark) {
    Uint64 now;
    int i;

    if (gAutokeys_count < 0) {
        LoadAutokeys();
    }
    if (gAutokeys_count == 0) {
        return;
    }
    now = SDL_GetTicks() - gAutokeys_t0;
    for (i = 0; i < gAutokeys_count; i++) {
        if (now >= gAutokeys[i].start && now < gAutokeys[i].end) {
            if (gAutokeys[i].is_action == 2) {
                gAutokeys[i].end = 0; /* one-shot */
                TeleportPlayerOverWater();
                continue;
            }
            if (gAutokeys[i].is_action == 4) {
                gAutokeys[i].end = 0; /* one-shot */
                TeleportPlayerToPowerup();
                continue;
            }
            if (gAutokeys[i].is_action == 3) {
                gAutokeys[i].end = 0; /* one-shot */
                ParkOpponentAhead();
                continue;
            }
            if (gAutokeys[i].is_action) {
                GamepadPressAction(pKeys, pMark, gAutokeys[i].key);
            } else {
                GamepadPressKey(pKeys, pMark, gAutokeys[i].key);
            }
        }
    }
}

#if defined(_WIN32) && defined(__i386__)
/* Test-only hang watchdog (started with autokeys): if the key polling stops
 * for 5 s, sample the main thread's EIP and the code addresses found on its
 * stack into hang.txt (symbolise with llvm-addr2line). */
#include <windows.h>
static volatile LONG gHang_heartbeat;
static HANDLE gHang_main_thread;
static DWORD WINAPI HangWatchdog(LPVOID pArg) {
    LONG last = -1;
    int still = 0;
    (void)pArg;
    for (;;) {
        Sleep(1000);
        if (gHang_heartbeat != last) {
            last = gHang_heartbeat;
            still = 0;
            continue;
        }
        if (++still >= 5 && still <= 9) {
            /* 5 samples, one per second, each: EIP + EBP frame chain (needs
             * -fno-omit-frame-pointer) + raw code addresses near ESP. */
            CONTEXT ctx;
            FILE* f = fopen("hang.txt", still == 5 ? "w" : "a");
            ctx.ContextFlags = CONTEXT_FULL;
            SuspendThread(gHang_main_thread);
            if (f != NULL && GetThreadContext(gHang_main_thread, &ctx)) {
                DWORD* sp = (DWORD*)ctx.Esp;
                DWORD* fp = (DWORD*)ctx.Ebp;
                int k;
                DWORD base = (DWORD)(uintptr_t)GetModuleHandleA(NULL);
                /* addresses rebased to the link base 0x400000 (ASLR) */
                fprintf(f, "sample %d base 0x%08lx eip 0x%08lx\n", still - 4, (unsigned long)base, (unsigned long)(ctx.Eip - base + 0x400000));
                for (k = 0; k < 64 && fp != NULL && !IsBadReadPtr(fp, 8); k++) {
                    DWORD ret = fp[1];
                    if (ret < base + 0x1000 || ret >= base + 0x1000000) break;
                    fprintf(f, "frame 0x%08lx\n", (unsigned long)(ret - base + 0x400000));
                    if ((DWORD*)fp[0] <= fp) break;
                    fp = (DWORD*)fp[0];
                }
                for (k = 0; k < 512; k++) {
                    DWORD v;
                    if (IsBadReadPtr(sp + k, 4)) break;
                    v = sp[k];
                    if (v >= base + 0x1000 && v < base + 0x1000000) {
                        fprintf(f, "ret? 0x%08lx\n", (unsigned long)(v - base + 0x400000));
                    }
                }
            }
            if (f != NULL) fclose(f);
            ResumeThread(gHang_main_thread);
        }
    }
    return 0;
}
#endif

void C2_HOOK_FASTCALL PDSetKeyArray(int *pKeys, int pMark) {
    const bool *keyboard_state;
    int num_keys;
    int i;

#if defined(_WIN32) && defined(__i386__)
    gHang_heartbeat++;
    if (gHang_main_thread == NULL) { /* always on (debug hunt 2026-12-13) */
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &gHang_main_thread, 0, FALSE, DUPLICATE_SAME_ACCESS);
        CreateThread(NULL, 0, HangWatchdog, NULL, 0, NULL);
    }
#endif
    gKeys_pressed = 0;
    SDL3ServiceMessages();
    keyboard_state = SDL_GetKeyboardState(&num_keys);
    for (i = 0; i < 151; i++) {
        int scan_code;

        scan_code = gScan_code[12 + i];
        if (scan_code == 0) {
            continue;
        }
        if (scan_code == 0xff) {
            switch (i) {
            case 0:
                if (keyboard_state[gScan_code[20]] || keyboard_state[gScan_code[17]]) {
                    pKeys[0] = pMark;
                } else if (pKeys[0] == pMark) {
                    pKeys[0] = 0;
                }
                break;
            case 1:
                if (keyboard_state[gScan_code[21]] || keyboard_state[gScan_code[18]]) {
                    pKeys[1] = pMark;
                } else if (pKeys[1] == pMark) {
                    pKeys[1] = 0;
                }
                break;
            case 2:
            case 3:
                if (keyboard_state[gScan_code[22]] || keyboard_state[gScan_code[19]]) {
                    pKeys[2] = pMark;
                    pKeys[3] = pMark;
                } else if (pKeys[2] == pMark || pKeys[3] == pMark) {
                    pKeys[2] = 0;
                    pKeys[3] = 0;
                }
                break;
            }
        } else {
            if (keyboard_state[scan_code] ) {
                pKeys[i] = pMark;
                gKeys_pressed = gKeys_pressed << 8 | (i + 1);
            } else if (pKeys[i] == pMark) {
                pKeys[i] = 0;
            }
        }
    }
    SetKeysFromGamepad(pKeys, pMark);
    SetKeysFromAutokeys(pKeys, pMark);
    LogRamPair();
    if (gAutokeys_count > 0 && gProgram_state.racing && gCamera != NULL
            && gProgram_state.current_car.car_master_actor != NULL) {
        /* test: per-frame camera vs car (shake hunt) */
        static FILE* cam;
        br_matrix34 cm;
        br_matrix34* am = &gProgram_state.current_car.car_master_actor->t.t.mat;
        if (cam == NULL) cam = fopen("cam.txt", "w");
        if (cam != NULL) {
            BrActorToActorMatrix34(&cm, gCamera, gUniverse_actor);
            fprintf(cam, "%llu car=%.4f %.4f %.4f cam=%.4f %.4f %.4f%c", (unsigned long long)SDL_GetTicks(),
                (double)am->m[3][0], (double)am->m[3][1], (double)am->m[3][2],
                (double)cm.m[3][0], (double)cm.m[3][1], (double)cm.m[3][2], 10);
        }
    }
    if (gAutokeys_count > 0) {
        /* Test telemetry alongside scripted input: player car every 250ms. */
        static FILE* telemetry;
        static Uint64 next_sample;
        Uint64 now = SDL_GetTicks();

        if (telemetry == NULL) {
            telemetry = fopen("telemetry.txt", "w");
            gC2_test_impact_log = fopen("impacts.txt", "w");
        }
        if (telemetry != NULL && now >= next_sample && gProgram_state.racing
                && gProgram_state.current_car.car_master_actor != NULL
                && gProgram_state.current_car.collision_info != NULL) {
            tCar_spec* car = &gProgram_state.current_car;
            br_vector3* p = &car->car_master_actor->t.t.translate.t;
            br_vector3* v = &car->collision_info->v;
            int damage = 0;
            int u;

            for (u = 0; u < 12; u++) {
                damage += car->damage_units[u].damage_level;
            }
            next_sample = now + 250;
            fprintf(telemetry, "%llu %.2f %.2f %.2f %.3f %d %d %.2f %d %.2f\n", (unsigned long long)(now - gAutokeys_t0),
                (double)p->v[0], (double)p->v[1], (double)p->v[2],
                (double)SDL_sqrtf(v->v[0] * v->v[0] + v->v[1] * v->v[1] + v->v[2] * v->v[2]),
                damage, car->knackered,
                car->collision_info->last_special_volume != NULL ? (double)car->collision_info->last_special_volume->gravity_multiplier : -1.0,
                gPling_materials, (double)car->collision_info->water_d);
            fflush(telemetry);
        }
    }
}

void C2_HOOK_FASTCALL PDReadJoysticks(void) {
}

int C2_HOOK_FASTCALL GetDirectInputJoy1X(void) {
    if (g_Count_Joystick_infos < 1) {
        return -1;
    }
    return (Sint32)g_Joystick_infos[0].axis_motions[SDL_GAMEPAD_AXIS_LEFTX] + 0x8000;
}

int C2_HOOK_FASTCALL GetDirectInputJoy1Y(void) {
    if (g_Count_Joystick_infos < 1) {
        return -1;
    }
    return (Sint32)g_Joystick_infos[0].axis_motions[SDL_GAMEPAD_AXIS_LEFTY] + 0x8000;
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button1(void) {
    if (g_Count_Joystick_infos < 1) {
        return 0;
    }
    return !!(g_Joystick_infos[0].buttons & (0x1 << 0));
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button2(void) {
    if (g_Count_Joystick_infos < 1) {
        return 0;
    }
    return !!(g_Joystick_infos[0].buttons & (0x1 << 1));
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button3(void) {
    if (g_Count_Joystick_infos < 1) {
        return 0;
    }
    return !!(g_Joystick_infos[0].buttons & (0x1 << 2));
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button4(void) {
    if (g_Count_Joystick_infos < 1) {
        return 0;
    }
    return !!(g_Joystick_infos[0].buttons & (0x1 << 3));
}

int PDGetJoy1X(void) {
    return GetDirectInputJoy1X();
}

int C2_HOOK_FASTCALL PDGetJoy1Y(void) {
    return GetDirectInputJoy1Y();
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button1(void) {
    if (g_Count_Joystick_infos < 2) {
        return 0;
    }
    return !!(g_Joystick_infos[1].buttons & (0x1 << 0));
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button2(void) {
    if (g_Count_Joystick_infos < 2) {
        return 0;
    }
    return !!(g_Joystick_infos[1].buttons & (0x1 << 1));
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button3(void) {
    if (g_Count_Joystick_infos < 2) {
        return 0;
    }
    return !!(g_Joystick_infos[1].buttons & (0x1 << 2));
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button4(void) {
    if (g_Count_Joystick_infos < 2) {
        return 0;
    }
    return !!(g_Joystick_infos[1].buttons & (0x1 << 3));
}

int C2_HOOK_FASTCALL PDGetJoy2X(void) {
    if (g_Count_Joystick_infos < 2) {
        return -1;
    }
    return (Sint32)g_Joystick_infos[1].axis_motions[SDL_GAMEPAD_AXIS_LEFTX] + 0x8000;
}

int C2_HOOK_FASTCALL PDGetJoy2Y(void) {
    if (g_Count_Joystick_infos < 2) {
        return -1;
    }
    return (Sint32)g_Joystick_infos[1].axis_motions[SDL_GAMEPAD_AXIS_LEFTY] + 0x8000;
}

void C2_HOOK_FASTCALL PDInitJoysticks(void) {
}

void C2_HOOK_FASTCALL FUN_0045a0c0(void) {
}

void C2_HOOK_FASTCALL PDPlayFFBEffect(const char* effectName) {
}

int C2_HOOK_FASTCALL SetJoystickFFBCollisionForce(long pMagnitude, long pDirection) {
    (void)pMagnitude;
    (void)pDirection;
    return 0;
}

int C2_HOOK_FASTCALL PDIsJoystickAvailable(int pIndex) {
    return pIndex >= 0 && pIndex < g_Count_Joystick_infos;
}

int C2_HOOK_FASTCALL PDIsJoystickDPadEnabled(void) {
    return 0;
}

int C2_HOOK_FASTCALL ToggleJoystickYInvert(void) {
    return 0;
}

void C2_HOOK_FASTCALL SetAllFFBEffectsGain(int pGain) {
}

int C2_HOOK_FASTCALL SetJoystickFFBForce(int pMagnitude) {
    return 0;
}

int C2_HOOK_FASTCALL SetJoystickFFBSteeringForce(int pMagnitude) {
    return 0;
}

int C2_HOOK_FASTCALL IncreaseJoystickFFBGain(void) {
    return 0;
}

int C2_HOOK_FASTCALL PDEnableJoysticks(void) {
    return 0;
}

tButtonJoystickInfo* C2_HOOK_FASTCALL PDGetCurrentJoystickData(void) {
    return NULL;
}

const char* C2_HOOK_FASTCALL GetCurrentJoystickName(void) {
    return "";
}

tU32 C2_HOOK_FASTCALL PDGetJoystickButtonStates(void) {
    if (gJoystick_index < 0 || gJoystick_index >= g_Count_Joystick_infos) {
        return 0;
    }
    return (tU32)g_Joystick_infos[gJoystick_index].buttons;
}

void C2_HOOK_FASTCALL PDSetKeysFromJoystick(int* keys) {
    if (gJoystick_index != 1) {
        tU32 button_mask;

        button_mask = PDGetJoystickButtonStates();
        if (PDGetCurrentJoystickData() != NULL) {
            int i;

            for (i = 0; i < 32; i++) {
                keys[107 + i] = !!(button_mask & (i << i));
            }
        }
    }
}
