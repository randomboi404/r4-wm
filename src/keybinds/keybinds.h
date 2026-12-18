#pragma once

#define XK_LATIN1
#define XK_MISCELLANY

#include <X11/keysymdef.h>
#include <string>
#include <array>
#include <vector>

/* DEFAULT KEYS
 * The following are the possible mask definitions.  Note
 * that these definitions may vary between X implementations
 * and keyboard models.
 *     XCB_MOD_MASK_1       -> Alt_L Alt_R Meta_L
 *     XCB_MOD_MASK_2       -> Num_Lock
 *     XCB_MOD_MASK_3       -> ISO_Level3_Shift
 *     XCB_MOD_MASK_4       -> Super_L Super_R SuperL Hyper_L
 *     XCB_MOD_MASK_5       -> ISO_Level5_Shifta
 *     XCB_MOD_MASK_SHIFT
 *     XCB_MOD_MASK_CONTROL
 *     XCB_MOD_MASK_LOCK
 *     XCB_MOD_MASK_ANY
 */

#define MOD1 XCB_MOD_MASK_4
#define MOD2 XCB_MOD_MASK_1

// Active primary MOD
#define MODA MOD2

// All combinations of locks to be ignored
inline std::array<uint16_t, 4> LOCK_MASKS = {
    0,
    XCB_MOD_MASK_LOCK,
    XCB_MOD_MASK_2,
    XCB_MOD_MASK_LOCK | XCB_MOD_MASK_2
};

union CallbackFnArg {
    size_t i;
    void* v;
};

using CallbackFn = void(*)(WM&, CallbackFnArg);

struct Key {
    unsigned int mod;
    xcb_keysym_t keysym;
    CallbackFn callback_fn = nullptr;
    CallbackFnArg args;
};

// Some static commands
inline std::vector<std::string> termcmd = {"kitty"};
inline std::vector<std::string> browsercmd = {"librewolf"};

xcb_keycode_t *xcb_get_keycodes(xcb_connection_t* conn, xcb_keysym_t keysym);
void spawn(WM&, CallbackFnArg);
void switch_workspace(WM&, CallbackFnArg);
void switch_to_previous_workspace(WM&, CallbackFnArg);
void kill_focused_window(WM&, CallbackFnArg);
void switch_to_previous_window(WM&, CallbackFnArg);

inline std::vector<Key> keys = {
    { MODA, XK_Return, spawn, { .v = &termcmd } },
    { MODA, XK_b, spawn, { .v = &browsercmd } },

    {MODA, XK_1, switch_workspace, { .i = 0 }},
    {MODA, XK_2, switch_workspace, { .i = 1 }},
    {MODA, XK_3, switch_workspace, { .i = 2 }},
    {MODA, XK_4, switch_workspace, { .i = 3 }},
    {MODA, XK_5, switch_workspace, { .i = 4 }},
    {MODA, XK_6, switch_workspace, { .i = 5 }},
    {MODA, XK_7, switch_workspace, { .i = 6 }},
    {MODA, XK_8, switch_workspace, { .i = 6 }},
    {MODA, XK_9, switch_workspace, { .i = 8 }},
    {MODA, XK_0, switch_workspace, { .i = 9 }},

    {MOD1, XK_Tab, switch_to_previous_workspace, {}},

    {MODA, XK_q, kill_focused_window, {}},
    {MOD2, XK_Tab, switch_to_previous_window, {}}
};
