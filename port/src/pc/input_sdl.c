// PC controllers: SDL game controllers (any pad SDL knows), plus the keyboard on channel 0.
//
// GameCube buttons by position on a modern pad: A = south (Cross), B = east (Circle),
// X = west (Square), Y = north (Triangle), Z = right shoulder (R1), L/R = the analog triggers,
// START = start, the d-pad as is. The C-stick is the right stick.
#include "port/platform.h"
#include "../host/host.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_PADS 4
static SDL_GameController* s_pads[MAX_PADS];

static void OpenControllers(void) {
    for (int i = 0; i < SDL_NumJoysticks(); i++) {
        if (!SDL_IsGameController(i)) {
            continue;
        }
        SDL_JoystickID id = SDL_JoystickGetDeviceInstanceID(i);
        int known = 0;
        for (int c = 0; c < MAX_PADS; c++) {
            if (s_pads[c] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(s_pads[c])) == id) {
                known = 1;
            }
        }
        for (int c = 0; c < MAX_PADS && !known; c++) {
            if (!s_pads[c]) {
                s_pads[c] = SDL_GameControllerOpen(i);
                known = 1;
            }
        }
    }
}

static void PumpEvents(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_QUIT:
            // Straight out, as powering off: the game's static destructors never ran on the
            // GameCube and some would touch the renderer after it is gone.
            fflush(NULL);
            _Exit(0);
        case SDL_CONTROLLERDEVICEADDED:
            OpenControllers();
            break;
        case SDL_CONTROLLERDEVICEREMOVED:
            for (int c = 0; c < MAX_PADS; c++) {
                if (s_pads[c] && !SDL_GameControllerGetAttached(s_pads[c])) {
                    SDL_GameControllerClose(s_pads[c]);
                    s_pads[c] = 0;
                }
            }
            break;
        }
    }
}

static int8_t Axis(SDL_GameController* pad, SDL_GameControllerAxis axis, int invert) {
    int v = SDL_GameControllerGetAxis(pad, axis);
    if (invert) {
        v = -v - 1;
    }
    v /= 256;
    // A small dead zone; the game's PADClamp applies the console one on top.
    if (v > -12 && v < 12) {
        v = 0;
    }
    return (int8_t)v;
}

static uint8_t Trigger(SDL_GameController* pad, SDL_GameControllerAxis axis) {
    return (uint8_t)(SDL_GameControllerGetAxis(pad, axis) / 128);
}

static void ReadKeyboard(PortPad* pad) {
    const Uint8* k = SDL_GetKeyboardState(0);
    if (k[SDL_SCANCODE_LEFT]) pad->stick_x = -127;
    if (k[SDL_SCANCODE_RIGHT]) pad->stick_x = 127;
    if (k[SDL_SCANCODE_UP]) pad->stick_y = 127;
    if (k[SDL_SCANCODE_DOWN]) pad->stick_y = -127;
    if (k[SDL_SCANCODE_RETURN]) pad->buttons |= PAD_BUTTON_START;
    if (k[SDL_SCANCODE_Z] || k[SDL_SCANCODE_SPACE]) pad->buttons |= PAD_BUTTON_A;
    if (k[SDL_SCANCODE_X] || k[SDL_SCANCODE_ESCAPE]) pad->buttons |= PAD_BUTTON_B;
    if (k[SDL_SCANCODE_A]) pad->buttons |= PAD_BUTTON_X;
    if (k[SDL_SCANCODE_S]) pad->buttons |= PAD_BUTTON_Y;
    if (k[SDL_SCANCODE_E]) pad->buttons |= PAD_TRIGGER_Z;
    if (k[SDL_SCANCODE_Q]) pad->trigger_l = 255;
    if (k[SDL_SCANCODE_W]) pad->trigger_r = 255;
    if (k[SDL_SCANCODE_I]) pad->buttons |= PAD_BUTTON_UP;
    if (k[SDL_SCANCODE_K]) pad->buttons |= PAD_BUTTON_DOWN;
    if (k[SDL_SCANCODE_J]) pad->buttons |= PAD_BUTTON_LEFT;
    if (k[SDL_SCANCODE_L]) pad->buttons |= PAD_BUTTON_RIGHT;
}

int port_pad_read(int chan, PortPad* out) {
    static int init;
    if (!init) {
        init = 1;
        OpenControllers();
    }
    if (chan == 0) {
        PumpEvents();
    }
    memset(out, 0, sizeof(*out));
    SDL_GameController* pad = (chan >= 0 && chan < MAX_PADS) ? s_pads[chan] : 0;
    if (pad) {
        static const struct { SDL_GameControllerButton b; uint16_t gc; } map[] = {
            {SDL_CONTROLLER_BUTTON_A, PAD_BUTTON_A},
            {SDL_CONTROLLER_BUTTON_B, PAD_BUTTON_B},
            {SDL_CONTROLLER_BUTTON_X, PAD_BUTTON_X},
            {SDL_CONTROLLER_BUTTON_Y, PAD_BUTTON_Y},
            {SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, PAD_TRIGGER_Z},
            {SDL_CONTROLLER_BUTTON_START, PAD_BUTTON_START},
            {SDL_CONTROLLER_BUTTON_DPAD_UP, PAD_BUTTON_UP},
            {SDL_CONTROLLER_BUTTON_DPAD_DOWN, PAD_BUTTON_DOWN},
            {SDL_CONTROLLER_BUTTON_DPAD_LEFT, PAD_BUTTON_LEFT},
            {SDL_CONTROLLER_BUTTON_DPAD_RIGHT, PAD_BUTTON_RIGHT},
        };
        for (size_t i = 0; i < sizeof(map) / sizeof(map[0]); i++) {
            if (SDL_GameControllerGetButton(pad, map[i].b)) {
                out->buttons |= map[i].gc;
            }
        }
        out->stick_x = Axis(pad, SDL_CONTROLLER_AXIS_LEFTX, 0);
        out->stick_y = Axis(pad, SDL_CONTROLLER_AXIS_LEFTY, 1);
        out->substick_x = Axis(pad, SDL_CONTROLLER_AXIS_RIGHTX, 0);
        out->substick_y = Axis(pad, SDL_CONTROLLER_AXIS_RIGHTY, 1);
        out->trigger_l = Trigger(pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT);
        out->trigger_r = Trigger(pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT);
    }
    if (chan == 0) {
        ReadKeyboard(out);
        port_input_script(out);
    }
    if (out->trigger_l > 230) out->buttons |= PAD_TRIGGER_L; // the triggers click at the end
    if (out->trigger_r > 230) out->buttons |= PAD_TRIGGER_R;
    return pad != 0 || chan == 0;
}

void port_pad_rumble(int chan, int on) {
    if (chan >= 0 && chan < MAX_PADS && s_pads[chan]) {
        SDL_GameControllerRumble(s_pads[chan], on ? 0x8000 : 0, on ? 0x8000 : 0, on ? 1000 : 0);
    }
}
