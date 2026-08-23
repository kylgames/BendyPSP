# Input System Notes

System: Player input

Observed behavior:
- The player input layer exposes action-style checks for attack, interact, jump, run, pause, movement, and looking.
- Mouse/gamepad-style actions should become PSP button and analog-stick actions.
- The input surface includes any-button, attack, attack-hold, seeing-tool, run, run-pressed, jump, pause, back, interact-pressed, interact-released, movement axes, look axes, and look inversion behavior.

PSP implementation idea:
- Use the PSP analog stick for movement.
- Use the D-pad as a simple look input until a camera system exists.
- Map Cross to attack, Circle to interact, Triangle to jump, Square to back, L to seeing-tool, R to run, Select to toggle look inversion in the prototype, and Start to pause/quit.
- Track held, pressed, and released button state each frame so gameplay systems do not read raw PSP buttons directly.

Open questions:
- Confirm final button layout after testing on real PSP hardware or PPSSPP.
- Decide whether camera look should use D-pad, shoulder-button modifiers, or an auto-centering scheme.
- Tune final look speed against real PSP hardware and PPSSPP.
