#include <pspkernel.h>
#include <pspctrl.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <stddef.h>

#include "input.h"

PSP_MODULE_INFO("BendyPSP", PSP_MODULE_USER, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

static int running = 1;
static GameInput game_input;

static int exit_callback(int arg1, int arg2, void *common)
{
    (void)arg1;
    (void)arg2;
    (void)common;
    running = 0;
    return 0;
}

static int callback_thread(SceSize args, void *argp)
{
    (void)args;
    (void)argp;

    int callback_id = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(callback_id);
    sceKernelSleepThreadCB();
    return 0;
}

static void setup_callbacks(void)
{
    SceUID thread_id = sceKernelCreateThread(
        "update_thread",
        callback_thread,
        0x11,
        0xFA0,
        0,
        NULL);

    if (thread_id >= 0) {
        sceKernelStartThread(thread_id, 0, NULL);
    }
}

static void initialize_game(void)
{
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    input_init(&game_input);
}

static void update_game(const SceCtrlData *pad)
{
    input_update(&game_input, pad);

    if (input_expo_invert_pressed(&game_input)) {
        input_set_look_options(&game_input, game_input.look_speed, !game_input.invert_look_y);
    }

    if (input_pause_pressed(&game_input)) {
        running = 0;
    }
}

static void render_game(void)
{
    pspDebugScreenSetXY(0, 0);
    pspDebugScreenPrintf("BendyPSP clean-room prototype\n");
    pspDebugScreenPrintf("START: quit\n");
    pspDebugScreenPrintf("Analog move: %.2f %.2f\n", game_input.move_x, game_input.move_y);
    pspDebugScreenPrintf("D-pad look: %.2f %.2f\n", game_input.look_x, game_input.look_y);
    pspDebugScreenPrintf("Cross attack: %s\n", input_attack_pressed(&game_input) ? "pressed" : "idle");
    pspDebugScreenPrintf("Circle interact: %s\n", input_interact_pressed(&game_input) ? "pressed" : "idle");
    pspDebugScreenPrintf("L seeing tool: %s\n", input_seeing_tool_pressed(&game_input) ? "pressed" : "idle");
    pspDebugScreenPrintf("Square back: %s\n", input_back_pressed(&game_input) ? "pressed" : "idle");
    pspDebugScreenPrintf("R run: %s\n", input_run_held(&game_input) ? "held" : "idle");
    pspDebugScreenPrintf("Select invert look Y: %s\n", game_input.invert_look_y ? "on" : "off");
}

int main(void)
{
    setup_callbacks();
    initialize_game();

    while (running) {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);

        update_game(&pad);
        render_game();
        sceDisplayWaitVblankStart();
    }

    sceKernelExitGame();
    return 0;
}
