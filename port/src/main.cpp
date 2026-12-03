// Port entry point: brings up the platform layer, then runs the game's own main()
// (game/GameLoopInfo.cpp, renamed RoadRageMain by port/compat.h).
#include <SDL.h>

int RoadRageMain(int argc, char** argv);

int main(int argc, char** argv) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_TIMER) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }
    int result = RoadRageMain(argc, argv);
    SDL_Quit();
    return result;
}
