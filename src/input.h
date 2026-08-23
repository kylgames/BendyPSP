#ifndef BENDYPSP_INPUT_H
#define BENDYPSP_INPUT_H

#include <pspctrl.h>

typedef struct GameInput {
    unsigned int buttons;
    unsigned int pressed;
    unsigned int released;
    float move_x;
    float move_y;
    float look_x;
    float look_y;
    float look_speed;
    int invert_look_y;
} GameInput;

void input_init(GameInput *input);
void input_update(GameInput *input, const SceCtrlData *pad);
void input_set_look_options(GameInput *input, float speed, int invert_y);
int input_any_pressed(const GameInput *input);
int input_attack_pressed(const GameInput *input);
int input_attack_held(const GameInput *input);
int input_seeing_tool_pressed(const GameInput *input);
int input_interact_pressed(const GameInput *input);
int input_interact_released(const GameInput *input);
int input_back_pressed(const GameInput *input);
int input_jump_pressed(const GameInput *input);
int input_run_held(const GameInput *input);
int input_run_pressed(const GameInput *input);
int input_expo_invert_pressed(const GameInput *input);
int input_pause_pressed(const GameInput *input);

#endif
