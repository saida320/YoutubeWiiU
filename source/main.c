
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <whb/proc.h>
#include <whb/gfx.h>
#include <whb/log.h>
#include <whb/log_console.h>
#include <coreinit/screen.h>
#include <coreinit/cache.h>

int main(int argc, char **argv)
{
    WHBProcInit();
    WHBGfxInit();
    WHBLogConsoleInit();

    OSScreenInit();
    OSScreenEnableEx(SCREEN_TV, TRUE);
    OSScreenEnableEx(SCREEN_DRC, TRUE);

    while (WHBProcIsRunning())
    {
        OSScreenClearBufferEx(SCREEN_TV, 0x000000FF);
        OSScreenClearBufferEx(SCREEN_DRC, 0x000000FF);

        OSScreenPutFontEx(SCREEN_TV, 2, 2, "YouTube Wii U");
        OSScreenPutFontEx(SCREEN_TV, 2, 5, "Home");
        OSScreenPutFontEx(SCREEN_TV, 2, 7, "Search");
        OSScreenPutFontEx(SCREEN_TV, 2, 9, "Subscriptions");
        OSScreenPutFontEx(SCREEN_TV, 2, 11, "Library");

        OSScreenPutFontEx(SCREEN_DRC, 2, 2, "YouTube Wii U");
        OSScreenPutFontEx(SCREEN_DRC, 2, 5, "GamePad");
        OSScreenPutFontEx(SCREEN_DRC, 2, 7, "Touch UI coming soon!");

        OSScreenFlipBuffersEx(SCREEN_TV);
        OSScreenFlipBuffersEx(SCREEN_DRC);
    }

    WHBLogConsoleFree();
    WHBGfxShutdown();
    WHBProcShutdown();

    return 0;
}
