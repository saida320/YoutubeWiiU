
#include <malloc.h>
#include <stdbool.h>
#include <stdlib.h>
#include <coreinit/screen.h>
#include <whb/proc.h>

int main(void)
{
    WHBProcInit();
    OSScreenInit();

    size_t tvSize = OSScreenGetBufferSizeEx(SCREEN_TV);
    size_t drcSize = OSScreenGetBufferSizeEx(SCREEN_DRC);

    void *tvBuffer = memalign(0x100, tvSize);
    void *drcBuffer = memalign(0x100, drcSize);

    if (!tvBuffer || !drcBuffer) {
        free(tvBuffer);
        free(drcBuffer);
        OSScreenShutdown();
        WHBProcShutdown();
        return 1;
    }

    OSScreenSetBufferEx(SCREEN_TV, tvBuffer);
    OSScreenSetBufferEx(SCREEN_DRC, drcBuffer);

    OSScreenEnableEx(SCREEN_TV, TRUE);
    OSScreenEnableEx(SCREEN_DRC, TRUE);

    while (WHBProcIsRunning()) {
        OSScreenClearBufferEx(SCREEN_TV, 0x000000FF);
        OSScreenClearBufferEx(SCREEN_DRC, 0x000000FF);

        OSScreenPutFontEx(SCREEN_TV, 2, 2, "YouTube Wii U");
        OSScreenPutFontEx(SCREEN_TV, 2, 5, "Home");
        OSScreenPutFontEx(SCREEN_TV, 2, 7, "Search");
        OSScreenPutFontEx(SCREEN_TV, 2, 9, "Subscriptions");
        OSScreenPutFontEx(SCREEN_TV, 2, 11, "Library");

        OSScreenPutFontEx(SCREEN_DRC, 2, 2, "YouTube Wii U");
        OSScreenPutFontEx(SCREEN_DRC, 2, 5, "GamePad");
        OSScreenPutFontEx(SCREEN_DRC, 2, 7, "Basic display test");

        OSScreenFlipBuffersEx(SCREEN_TV);
        OSScreenFlipBuffersEx(SCREEN_DRC);
    }

    OSScreenEnableEx(SCREEN_TV, FALSE);
    OSScreenEnableEx(SCREEN_DRC, FALSE);
    OSScreenShutdown();

    free(tvBuffer);
    free(drcBuffer);

    WHBProcShutdown();
    return 0;
}
