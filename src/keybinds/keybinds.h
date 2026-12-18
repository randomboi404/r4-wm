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

using CallbackFn = void(*)(WM&, std::vector<std::string>&);

struct Key {
    unsigned int mod;
    xcb_keysym_t keysym;
    CallbackFn callback_fn = nullptr;
    std::vector<std::string>& cmd;
};

// Some static commands
inline std::vector<std::string> termcmd = {"kitty"};
inline std::vector<std::string> browsercmd = {"librewolf"};

xcb_keycode_t *xcb_get_keycodes(xcb_connection_t* conn, xcb_keysym_t keysym);
void spawn(WM&, std::vector<std::string>& cmd);

inline std::vector<Key> keys = {
    { MODA, XK_Return, spawn, termcmd },
    { MODA, XK_b, spawn, browsercmd }
};
