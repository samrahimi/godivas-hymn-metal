// The scene and its headers are the only C++ code compiled on each save.
// Keep an existing offline or game entry point out of the preview.
#define main stageKitUnusedMain
#include STAGEKIT_LIVE_SOURCE
#undef main
#include <StageKit/Window.h>

#ifdef STAGEKIT_LIVE_GAME
StageKit::Application *stageKitGame() {
    static STAGEKIT_LIVE_GAME instance;
    return &instance;
}
void stageKitLiveDraw(float) {}
#else
StageKit::Application *stageKitGame() { return nullptr; }
void stageKitLiveDraw(float seconds) {
    STAGEKIT_LIVE_DRAW(seconds);
}
#endif
