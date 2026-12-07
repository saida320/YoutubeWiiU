#include <whb/proc.h>
#include <whb/log.h>
#include <whb/log_console.h>
#include <coreinit/time.h>
#include <coreinit/thread.h>

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    WHBProcInit();
    WHBLogConsoleInit();

    WHBLogPrintf("YouTube Wii U");
    WHBLogPrintf("------------------------------");
    WHBLogPrintf("Aroma native app scaffold");
    WHBLogPrintf("");
    WHBLogPrintf("Build test: OK");
    WHBLogPrintf("");
    WHBLogPrintf("Next milestones:");
    WHBLogPrintf("1. TV + GamePad GX2 interface");
    WHBLogPrintf("2. Search and metadata");
    WHBLogPrintf("3. Playback feasibility");

    while (WHBProcIsRunning()) {
        WHBLogConsoleDraw();
        OSSleepTicks(OSMillisecondsToTicks(16));
    }

    WHBLogConsoleFree();
    WHBProcShutdown();
    return 0;
}
