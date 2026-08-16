#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

#include "app.h"
#include "renderer.h"

PSP_MODULE_INFO("BendyPSP", PSP_MODULE_USER, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static int g_running = 1;

static int exit_callback(int arg1, int arg2, void *common)
{
    (void)arg1;
    (void)arg2;
    (void)common;
    g_running = 0;
    return 0;
}

static int callback_thread(SceSize args, void *argp)
{
    (void)args;
    (void)argp;

    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

static void setup_callbacks(void)
{
    int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) {
        sceKernelStartThread(thid, 0, 0);
    }
}

int main(void)
{
    pspDebugScreenInit();
    setup_callbacks();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    bendy_renderer_init();
    bendy_app_init();

    u32 previous_tick = sceKernelGetSystemTimeLow();

    while (g_running) {
        u32 current_tick = sceKernelGetSystemTimeLow();
        float dt = (float)(current_tick - previous_tick) / 1000000.0f;
        previous_tick = current_tick;

        if (dt > 0.05f) {
            dt = 0.05f;
        }

        bendy_app_update(dt);
        bendy_renderer_begin_frame();
        bendy_app_render();
        bendy_renderer_end_frame();
    }

    bendy_renderer_shutdown();
    sceKernelExitGame();
    return 0;
}
