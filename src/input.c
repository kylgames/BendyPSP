#include "input.h"

#include <stddef.h>

#define ANALOG_CENTER 128.0f
#define ANALOG_DEADZONE 0.18f
#define DEFAULT_LOOK_SPEED 1.0f

static float clamp_unit(float value)
{
    if (value > 1.0f) {
        return 1.0f;
    }

    if (value < -1.0f) {
        return -1.0f;
    }

    return value;
}

static float normalize_axis(unsigned char raw)
{
    float value = ((float)raw - ANALOG_CENTER) / ANALOG_CENTER;

    if (value > -ANALOG_DEADZONE && value < ANALOG_DEADZONE) {
        return 0.0f;
    }

    return clamp_unit(value);
}

void input_init(GameInput *input)
{
    if (input == NULL) {
        return;
    }

    input->buttons = 0;
    input->pressed = 0;
    input->released = 0;
    input->move_x = 0.0f;
    input->move_y = 0.0f;
    input->look_x = 0.0f;
    input->look_y = 0.0f;
    input->look_speed = DEFAULT_LOOK_SPEED;
    input->invert_look_y = 0;
}

void input_update(GameInput *input, const SceCtrlData *pad)
{
    if (input == NULL || pad == NULL) {
        return;
    }

    unsigned int previous = input->buttons;
    unsigned int current = pad->Buttons;

    input->buttons = current;
    input->pressed = current & ~previous;
    input->released = previous & ~current;

    input->move_x = normalize_axis(pad->Lx);
    input->move_y = -normalize_axis(pad->Ly);

    input->look_x = 0.0f;
    input->look_y = 0.0f;

    if ((current & PSP_CTRL_LEFT) != 0) {
        input->look_x -= 1.0f;
    }
    if ((current & PSP_CTRL_RIGHT) != 0) {
        input->look_x += 1.0f;
    }
    if ((current & PSP_CTRL_UP) != 0) {
        input->look_y += 1.0f;
    }
    if ((current & PSP_CTRL_DOWN) != 0) {
        input->look_y -= 1.0f;
    }

    input->look_x *= input->look_speed;
    input->look_y *= input->invert_look_y != 0 ? -input->look_speed : input->look_speed;
}

void input_set_look_options(GameInput *input, float speed, int invert_y)
{
    if (input == NULL) {
        return;
    }

    input->look_speed = speed > 0.0f ? speed : DEFAULT_LOOK_SPEED;
    input->invert_look_y = invert_y != 0;
}

int input_any_pressed(const GameInput *input)
{
    return input != NULL && input->pressed != 0;
}

int input_attack_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_CROSS) != 0;
}

int input_attack_held(const GameInput *input)
{
    return input != NULL && (input->buttons & PSP_CTRL_CROSS) != 0;
}

int input_seeing_tool_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_LTRIGGER) != 0;
}

int input_interact_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_CIRCLE) != 0;
}

int input_interact_released(const GameInput *input)
{
    return input != NULL && (input->released & PSP_CTRL_CIRCLE) != 0;
}

int input_back_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_SQUARE) != 0;
}

int input_jump_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_TRIANGLE) != 0;
}

int input_run_held(const GameInput *input)
{
    return input != NULL && (input->buttons & PSP_CTRL_RTRIGGER) != 0;
}

int input_run_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_RTRIGGER) != 0;
}

int input_expo_invert_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_SELECT) != 0;
}

int input_pause_pressed(const GameInput *input)
{
    return input != NULL && (input->pressed & PSP_CTRL_START) != 0;
}
