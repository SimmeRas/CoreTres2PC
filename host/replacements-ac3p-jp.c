/* Native replacements for ULJM05492 1.02 (Japanese AC3P). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "psprecomp/cpu.h"
#include "psprecomp/mem.h"
#include "psprecomp/state.h"
#include "psprecomp/host/present.h"
#include "psprecomp/host/title.h"
#include "ac3p_jp_funcs.h"

enum { AC3P_JP_UNIT_LIST = 0x00490D90u };
static int unit_list_live(void) {
    return psp_read32(AC3P_JP_UNIT_LIST) != 0;
}

/* ULJM05492 address map, verified against its emitted call sites and field
 * accesses. The US build uses its own independent definitions in
 * host/replacements-ac3p.c. */
#define AC3_STICK_CONVERTER 001ECF18
#define AC3_YAW_INTEGRATOR  00106BEC
/* 00100500 computes 0x00470000 - 3888 = 0x0046F0D0 for AC slot 0. */
#define AC3_PLAYER_AC       0x0046F0D0u
static int yaw_gate(uint32_t ac, int *held) {
    *held = (int16_t)psp_read16(ac + 7108) != 0;
    return 0;
}

#define AC3_PITCH_CONTROLLER 00105074
#define AC3_LOOK_PARAMS      0x0025E0E0u
static int pitch_gate(uint32_t ac) { (void)ac; return 0; }
static int look_keys(uint32_t ac) {
    const uint32_t keys = psp_read16(ac + 180) | psp_read16(ac + 184);
    const uint32_t masks = psp_read16(ac + 1876) | psp_read16(ac + 1878);
    return (keys & masks) != 0;
}

#define AC3_WALK_PUSH_A 0010D654
#define AC3_WALK_PUSH_B 0010E048
#define AC3_ANIM_TRAVEL 000DC6D8
#define AC3_YAW_MATRIX  0021A824
#define AC3_PUSH        00106FA8
#define AC3_ROT_TABLE   0x00268A00u
enum { AC3_AC_ANIM = 3164, AC3_AC_PARTS = 1924, AC3_AC_RAMP = 3060 };

#define AC3_PAD_MAPPER 001ECED8
#define AC3_PAD_COPY   00100944
static int player_pad_is(uint32_t pad) { return pad == AC3_PLAYER_AC; }
static uint32_t action_mask(uint32_t ac, uint32_t action) {
    return action < 16 ? psp_read16(ac + 1856 + 2 * action) : 0;
}

#define AC3_ANIM_UPDATE 000DD34C
#define AC3_CAMERA_UPDATE 0011B4F0
#define AC3_CAMERA_TABLE  0x00497A00u
#define AC3_PERSPECTIVE 001CC580

#include "ac3_controls.h"

#ifdef PSP_AC3P_JP_FPS_LOOP
#define FPS_MISSION_LOOP 000E0FC0
#define FPS_PACER        001CD268
#define FPS_BUILD_JOINTS 00104F9C
#define FPS_REBUILD_AC   001089F0
#define FPS_UPDATE_VIEWS 000E08A0
#define FPS_PUBLISH_VIEW 0000D5DC
#define FPS_STOP_QUERY   0017BCF8
#define FPS_VIEW_CONTEXT 0x0024D3C0u
#define FPS_CAMERA_MODE  0x0046A440u
#define FPS_PAUSE_BYTE   0x0046A42Fu
#define FPS_AC_COUNT     0x0048A3D0u
#define FPS_AC_STRIDE    11968u
#define FPS_AC_MAX       9u
#define FPS_TICK         0x00268980u
#define FPS_TIMER        0x0048BC54u

#include "fps_ac3.h"
#endif

void lr_replacements_keep(void);

const psp_title psp_title_info = {
    .name = "Armored Core 3 Portable (Japanese 1.02)",
#ifdef PSP_AC3P_JP_FPS_LOOP
    .capabilities = PSP_TITLE_MODERN_CONTROLS | PSP_TITLE_ADAPTIVE_ASPECT | PSP_TITLE_HIGH_FPS,
#else
    .capabilities = PSP_TITLE_MODERN_CONTROLS | PSP_TITLE_ADAPTIVE_ASPECT,
#endif
    .keys_wasd_help = AC_KEYS_WASD_HELP,
    .gamepad_modern_help = AC_GAMEPAD_MODERN_HELP,
    .input = ac3_input,
    .keep = lr_replacements_keep,
};

void lr_replacements_keep(void) {
    PSP_STATE_KEEP(g_ac_update_poll);
    PSP_STATE_KEEP(g_walk);
    PSP_STATE_KEEP(g_move_gate);
    PSP_STATE_KEEP(g_turn_gate);
    PSP_STATE_KEEP(g_mouse_hold);
    PSP_STATE_KEEP(g_extra_pad);
#ifdef PSP_AC3P_JP_FPS_LOOP
    fps_ac3_keep();
#endif
}
