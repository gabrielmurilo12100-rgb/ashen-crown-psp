#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("AshenCrown", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

static int exit_callback(int arg1, int arg2, void *common) {
    sceKernelExitGame();
    return 0;
}

static int callback_thread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

static int setup_callbacks(void) {
    int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

int main(void) {
    pspDebugScreenInit();
    setup_callbacks();

    SceCtrlData pad;
    int x = 18;

    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);
        if (pad.Buttons & PSP_CTRL_RIGHT && x < 55) x++;
        if (pad.Buttons & PSP_CTRL_LEFT  && x > 2)  x--;

        pspDebugScreenSetXY(0, 0);
        pspDebugScreenClear();
        pspDebugScreenPrintf("ASHEN CROWN - PSP TEST\n\n");
        pspDebugScreenSetXY(x, 12);
        pspDebugScreenPrintf("[@]");
        pspDebugScreenSetXY(0, 26);
        pspDebugScreenPrintf("Esquerda/Direita: mover | X: acao");

        sceDisplayWaitVblankStart();
    }
    return 0;
}
