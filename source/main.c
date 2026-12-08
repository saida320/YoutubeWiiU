
#include <malloc.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <coreinit/screen.h>
#include <coreinit/time.h>
#include <coreinit/thread.h>
#include <vpad/input.h>
#include <whb/proc.h>

#define MENU_COUNT 5

static const char *menuItems[MENU_COUNT] = {
    "Home",
    "Search",
    "Subscriptions",
    "Library",
    "Settings"
};

static void drawMenu(int screen, int selected, const char *message)
{
    char line[96];

    OSScreenClearBufferEx(screen, 0x101010FF);

    OSScreenPutFontEx(screen, 2, 1, "YouTube Wii U");
    OSScreenPutFontEx(screen, 2, 3, "--------------------------------");

    for (int i = 0; i < MENU_COUNT; i++) {
        snprintf(line, sizeof(line), "%s %s",
                 (i == selected) ? ">" : " ",
                 menuItems[i]);

        OSScreenPutFontEx(screen, 3, 6 + (i * 2), line);
    }

    OSScreenPutFontEx(screen, 2, 18, "A: Open   B: Back");
    OSScreenPutFontEx(screen, 2, 20, "UP/DOWN: Select");

    if (message && message[0] != '\0') {
        OSScreenPutFontEx(screen, 2, 23, message);
    }
}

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

    int selected = 0;
    char message[96] = "Welcome! Use the GamePad to navigate.";

    VPADStatus status;
    VPADReadError error;

    while (WHBProcIsRunning()) {
        VPADRead(VPAD_CHAN_0, &status, 1, &error);

        if (error == VPAD_READ_SUCCESS) {
            if (status.trigger & VPAD_BUTTON_UP) {
                if (selected > 0) selected--;
                message[0] = '\0';
            }

            if (status.trigger & VPAD_BUTTON_DOWN) {
                if (selected < MENU_COUNT - 1) selected++;
                message[0] = '\0';
            }

            if (status.trigger & VPAD_BUTTON_A) {
                snprintf(message, sizeof(message),
                         "%s: coming soon", menuItems[selected]);
            }

            if (status.trigger & VPAD_BUTTON_B) {
                message[0] = '\0';
            }
        }

        drawMenu(SCREEN_TV, selected, message);
        drawMenu(SCREEN_DRC, selected, message);

        OSScreenFlipBuffersEx(SCREEN_TV);
        OSScreenFlipBuffersEx(SCREEN_DRC);

        // 約60FPSの間隔で待機
        OSSleepTicks(OSMicrosecondsToTicks(16667));
    }

    OSScreenEnableEx(SCREEN_TV, FALSE);
    OSScreenEnableEx(SCREEN_DRC, FALSE);

    OSScreenShutdown();

    free(tvBuffer);
    free(drcBuffer);

    WHBProcShutdown();

    return 0;
}
