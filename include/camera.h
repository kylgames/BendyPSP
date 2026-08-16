#ifndef BENDYPSP_CAMERA_H
#define BENDYPSP_CAMERA_H

#include <psptypes.h>

typedef struct BendyCamera {
    float x;
    float y;
    float z;
    float yaw;
    float pitch;
} BendyCamera;

void bendy_camera_init(BendyCamera *camera);
void bendy_camera_update(BendyCamera *camera, float dt, const SceCtrlData *pad);
void bendy_camera_apply_view(const BendyCamera *camera);

#endif
