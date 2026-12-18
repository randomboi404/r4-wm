#include "../r4.h"
#include "keybinds.h"
#include <unistd.h>
#include <vector>

xcb_keycode_t *xcb_get_keycodes(xcb_connection_t* conn, xcb_keysym_t keysym) {
    xcb_key_symbols_t *keysyms = xcb_key_symbols_alloc(conn);
    xcb_keycode_t *keycode;
    keycode = (!(keysyms) ? nullptr : xcb_key_symbols_get_keycode(keysyms, keysym));
    xcb_key_symbols_free(keysyms);
    return keycode;
}

void spawn(WM& _, const CallbackFnArg args) {
    const auto cmd = *static_cast<std::vector<std::string>*>(args.v);
    if (cmd.empty()) return;

    std::vector<char*> argv;

    for (auto& arg : cmd) {
        argv.push_back(const_cast<char*>(arg.c_str()));
    }
    argv.push_back(nullptr);

    int id = fork();
    if (!id) {
        execvp(argv.front(), argv.data());
    }
}

void switch_workspace(WM& wm, const CallbackFnArg args) {
    int workspaceId = args.i;
    wm.switch_workspace(workspaceId);
}

void switch_to_previous_workspace(WM& wm, CallbackFnArg _) {
    wm.switch_to_previous_workspace();
}

void kill_focused_window(WM& wm, CallbackFnArg _) {
    const size_t current_workspace = wm.current_workspace;
    Workspace& workspace = wm.workspaces[current_workspace];
    workspace.kill_focused_window(wm.conn, wm.screen_w, wm.screen_h);
}

void switch_to_previous_window(WM& wm, CallbackFnArg _) {
    const size_t current_workspace = wm.current_workspace;
    Workspace& workspace = wm.workspaces[current_workspace];
    workspace.switch_to_previous_window(wm.conn);
}
