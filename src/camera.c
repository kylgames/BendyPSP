#include <math.h>
#include <pspctrl.h>
#include <pspgum.h>

#include "camera.h"
#include "room.h"

#define BENDY_PI 3.14159265358979323846f
#define ANALOG_CENTER 128.0f
#define ANALOG_DEADZONE 18.0f
#define MOVE_SPEED 90.0f
#define TURN_SPEED 1.9f
#define PITCH_SPEED 1.4f
#define PITCH_LIMIT 1.05f

static float clampf(float value, float min_value, float max_value)
{
    if (value < min_value) {
        return min_value;
    }
    if (value > max_value) {
        return max_value;
    }
    return value;
}

static float normalize_axis(unsigned char value)
{
    float axis = ((float)value - ANALOG_CENTER) / ANALOG_CENTER;
    if (fabsf(axis) < (ANALOG_DEADZONE / ANALOG_CENTER)) {
        return 0.0f;
    }
    return clampf(axis, -1.0f, 1.0f);
}

void bendy_camera_init(BendyCamera *camera)
{
    camera->x = 0.0f;
    camera->y = BENDY_CAMERA_EYE_Y;
    camera->z = 24.0f;
    camera->yaw = 0.0f;
    camera->pitch = 0.0f;
}

void bendy_camera_update(BendyCamera *camera, float dt, const SceCtrlData *pad)
{
    float analog_x = normalize_axis(pad->Lx);
    float analog_y = normalize_axis(pad->Ly);

    if (pad->Buttons & PSP_CTRL_LEFT) {
        camera->yaw += TURN_SPEED * dt;
    }
    if (pad->Buttons & PSP_CTRL_RIGHT) {
        camera->yaw -= TURN_SPEED * dt;
    }
    if (pad->Buttons & PSP_CTRL_UP) {
        camera->pitch += PITCH_SPEED * dt;
    }
    if (pad->Buttons & PSP_CTRL_DOWN) {
        camera->pitch -= PITCH_SPEED * dt;
    }

    camera->pitch = clampf(camera->pitch, -PITCH_LIMIT, PITCH_LIMIT);

    if (camera->yaw > BENDY_PI) {
        camera->yaw -= BENDY_PI * 2.0f;
    } else if (camera->yaw < -BENDY_PI) {
        camera->yaw += BENDY_PI * 2.0f;
    }

    float forward_x = sinf(camera->yaw);
    float forward_z = -cosf(camera->yaw);
    float right_x = cosf(camera->yaw);
    float right_z = sinf(camera->yaw);

    camera->x += (right_x * analog_x - forward_x * analog_y) * MOVE_SPEED * dt;
    camera->z += (right_z * analog_x - forward_z * analog_y) * MOVE_SPEED * dt;

    float limit = BENDY_ROOM_HALF_SIZE - BENDY_CAMERA_WALL_MARGIN;
    camera->x = clampf(camera->x, -limit, limit);
    camera->z = clampf(camera->z, -limit, limit);
    camera->y = BENDY_CAMERA_EYE_Y;
}

void bendy_camera_apply_view(const BendyCamera *camera)
{
    ScePspFVector3 eye = { camera->x, camera->y, camera->z };
    ScePspFVector3 center = {
        camera->x + sinf(camera->yaw) * cosf(camera->pitch),
        camera->y + sinf(camera->pitch),
        camera->z - cosf(camera->yaw) * cosf(camera->pitch)
    };
    ScePspFVector3 up = { 0.0f, 1.0f, 0.0f };

    sceGumMatrixMode(GU_VIEW);
    sceGumLoadIdentity();
    sceGumLookAt(&eye, &center, &up);
}
