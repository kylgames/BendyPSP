#include <pspctrl.h>

#include "app.h"
#include "camera.h"
#include "room.h"

static BendyCamera g_camera;

void bendy_app_init(void)
{
    bendy_camera_init(&g_camera);
}

void bendy_app_update(float dt)
{
    SceCtrlData pad;
    sceCtrlReadBufferPositive(&pad, 1);
    bendy_camera_update(&g_camera, dt, &pad);
}

void bendy_app_render(void)
{
    bendy_camera_apply_view(&g_camera);
    bendy_room_draw();
}
