/*
 * TempAR EBOOT UI preview for PPSSPP.
 *
 * This target deliberately links the real layout_heading(), line_print() and
 * line_clear() implementations from objects/menu.c. The content rows below
 * are inert fixtures: no game memory, cheat engine, kernel plugin services,
 * or system tools are invoked by this EBOOT.
 */
#include <pspmoduleinfo.h>
#include <pspthreadman.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <string.h>
#include "config.h"
#include "language.h"
#include "cheat.h"
#include "menu.h"

PSP_MODULE_INFO("TempAR UI Test", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

Config cfg;
Colors colors;
Language lang;

static const char *const tab_names[] = {
    "Cheater", "Searcher", "PRX", "Decoder", "UI TEST"
};

static const char *const rows[][6] = {
    { "Example cheat folder", "[N] Infinite Health", "[N] Infinite Ammo",
      "[Y] Max Money", "Example comment", "UI navigation fixture" },
    { "Find exact value", "Find unknown 8-bit value", "Find unknown 16-bit value",
      "Find unknown 32-bit value", "Find text", "Search settings" },
    { "Pause game (unavailable)", "Dump RAM (unavailable)", "USB (unavailable)",
      "Load color file (preview)", "Change language (preview)", "Save settings (preview)" },
    { "Address: 0x08800000", "Opcode: 0x00000000", "Decoder view (fixture)",
      "Browser view (fixture)", "Previous address (fixture)", "Next address (fixture)" },
    { "TempAR EBOOT UI preview", "Real menu heading renderer linked",
      "Debug-screen text output", "Controller navigation enabled",
      "Actions intentionally disabled", "Circle: exit" }
};

static unsigned int selected_tab;
static unsigned int selected_row;
static unsigned int previous_buttons;

char *gameid_get(char force_refresh)
{
    (void)force_refresh;
    return "UI TEST";
}

static void init_preview_state(void)
{
    memset(&cfg, 0, sizeof(cfg));
    memset(&colors, 0, sizeof(colors));
    memset(&lang, 0, sizeof(lang));

    colors.bgcolor = 0xFF101010;
    colors.linecolor = 0xFF808080;
    colors.color01 = 0xFFFF6060;
    colors.color02 = 0xFFE0E0E0;
    colors.color03 = 0xFFFF6060;
    colors.color04 = 0xFFB0B0B0;
    colors.color05 = 0xFFFF6060;
    colors.color06 = 0xFF6090FF;
    colors.color07 = 0xFF60FF60;
    colors.color08 = 0xFF60FF60;
    colors.color09 = 0xFF60FF60;
    colors.color10 = 0xFF60D0D0;

    lang.tabs.cheater = (char *)tab_names[0];
    lang.tabs.searcher = (char *)tab_names[1];
    lang.tabs.prx = (char *)tab_names[2];
    lang.tabs.decoder = (char *)tab_names[3];
    lang.tabs.browser = (char *)"Browser %i";
    lang.tabs.decoder = (char *)"Decoder %i";
    lang.tabs.cheats_on = (char *)"CHEATS ON";
    lang.tabs.cheats_off = (char *)"CHEATS OFF";
    lang.misc.bit = (char *)" bit";
    cfg.cheat_status = 0;
}

static unsigned int read_pressed(void)
{
    SceCtrlData pad;
    unsigned int buttons;
    sceCtrlPeekBufferPositive(&pad, 1);
    buttons = pad.Buttons & ~previous_buttons;
    previous_buttons = pad.Buttons;
    return buttons;
}

static void draw_preview(void)
{
    int i;
    tab_selected = (char)selected_tab;
    menu.bd.no = 0;
    pspDebugScreenSetBackColor(colors.bgcolor);
    pspDebugScreenClear();

    /* This is TempAR's existing renderer, not a re-created tab bar. */
    layout_heading();

    pspDebugScreenSetTextColor(colors.color02);
    pspDebugScreenSetXY(0, 3);
    pspDebugScreenPrintf("  TEMPAr UI PREVIEW  |  fixture data only\n");
    pspDebugScreenPrintf("  D-pad: move    L/R: change tab    Circle: exit\n");
    line_print(-1);

    for (i = 0; i < 6; ++i) {
        pspDebugScreenSetTextColor(i == (int)selected_row ?
                                   colors.color01 : colors.color02);
        pspDebugScreenPrintf("  %s", rows[selected_tab][i]);
        line_clear(-1);
    }

    line_print(30);
    pspDebugScreenSetTextColor(colors.color01);
    pspDebugScreenPrintf("  Preview only: cheat/search/system actions are disabled");
    pspDebugScreenSetXY(0, 32);
    pspDebugScreenSetTextColor(colors.color06);
    pspDebugScreenPrintf("  TempAR EBOOT test build");
}

int main(void)
{
    int done = 0;
    init_preview_state();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    pspDebugScreenInit();
    pspDebugScreenSetTextColor(colors.color02);

    while (!done) {
        unsigned int buttons;
        draw_preview();
        buttons = read_pressed();

        if (buttons & PSP_CTRL_UP) {
            selected_row = selected_row ? selected_row - 1 : 5;
        } else if (buttons & PSP_CTRL_DOWN) {
            selected_row = (selected_row + 1) % 6;
        } else if (buttons & PSP_CTRL_LEFT) {
            selected_tab = selected_tab ? selected_tab - 1 : 4;
            selected_row = 0;
        } else if (buttons & PSP_CTRL_RIGHT) {
            selected_tab = (selected_tab + 1) % 5;
            selected_row = 0;
        } else if (buttons & PSP_CTRL_CIRCLE) {
            done = 1;
        }

        sceKernelDelayThread(50000);
    }

    sceKernelExitDeleteThread(0);
    return 0;
}
