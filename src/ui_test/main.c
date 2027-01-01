/*
 * TempAR EBOOT UI preview for PPSSPP.
 *
 * The EBOOT uses TempAR's heading/line renderer and tab-specific user-mode
 * renderers. Cheat and memory data are synthetic fixtures; kernel-only actions
 * are deliberately unavailable.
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
#include "font.h"

PSP_MODULE_INFO("TempAR UI Test", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

Config cfg;
Colors colors;
Language lang;
extern MenuState menu;

static const char *const tab_names[] = {
    "Cheater", "Searcher", "PRX", "Decoder", "UI TEST"
};

extern void ui_render_cheats(unsigned int selected);
extern unsigned int ui_cheat_row_count(void);
extern void ui_render_searcher(unsigned int selected);
extern void ui_render_options(unsigned int selected);
extern void ui_render_browser(unsigned int selected);
extern void ui_render_credits(unsigned int selected);
extern void ui_handle_action(unsigned int tab, unsigned int row);
extern void ui_handle_adjust(unsigned int tab, unsigned int row, int direction);

#ifndef UI_TEST_INITIAL_TAB
#define UI_TEST_INITIAL_TAB 2
#endif
static unsigned int selected_tab = UI_TEST_INITIAL_TAB;
static unsigned int selected_row;
static unsigned int previous_buttons;

static int option_row_selectable(unsigned int row)
{
    static const unsigned char selectable[31] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,0,1,1,1,0,1,1,0,1,1,0,1,1};
    return row < 31 && selectable[row];
}

static unsigned int row_count(void)
{
    switch (selected_tab) {
        case 0: return ui_cheat_row_count();
        case 1: return 7;
        case 2: return 31;
        case 3: return 26;
        default: return 1;
    }
}

char *gameid_get(char force_refresh)
{
    (void)force_refresh;
    return "SLES-02444";
}

static void init_preview_state(void)
{
    memset(&cfg, 0, sizeof(cfg));
    memset(&colors, 0, sizeof(colors));
    memset(&lang, 0, sizeof(lang));

    /* Match config_reset() in src/objects/config.c exactly. */
    colors.bgcolor = 0xFF442F18;
    colors.linecolor = 0xFFFFFFFF;
    colors.color01 = 0xFF0072FF;
    colors.color01_to = 0x00000202;
    colors.color02 = 0xFFFFFFFF;
    colors.color02_to = 0x00020202;
    colors.color03 = 0xFF0072FF;
    colors.color04 = 0xFFFFFFFF;
    colors.color05 = 0xFF0072FF;
    colors.color06 = 0xFFFF0000;
    colors.color07 = 0xFF00FF00;
    colors.color08 = 0xFF21FF00;
    colors.color09 = 0xFF21FF00;
    colors.color10 = 0xFFFFFF00;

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
    cfg.cheat_hz = 10;
    cfg.address_start = 0x08800000;
    cfg.address_end = 0x09FFFFFF;
    cfg.max_cheats = 500;
    cfg.max_blocks = 1000;
    cfg.max_text_rows = 30;
    lang.misc._true = "Yes"; lang.misc._false = "No";
    lang.misc.on = "On"; lang.misc.off = "Off";
    lang.misc.y = "Y"; lang.misc.n = "N";
    lang.misc.start = "Start"; lang.misc.stop = "Stop";
    lang.misc.address = "Address"; lang.misc.value = "Value";
    lang.misc.hex = "Hex"; lang.misc.dec = "Decimal";
    lang.misc.ascii = "ASCII"; lang.misc._float = "Float";
    lang.misc.text = "Text"; lang.misc.opcode = "Opcode";
    lang.misc.args = "Arguments"; lang.misc.mode = "Mode";
    lang.misc.not_supported = "(not supported in EBOOT)";
    lang.cheater.help = "Cross: toggle fixture  Circle: back";
    lang.cheater.bat = "Battery"; lang.cheater.temp = "Temp";
    lang.cheater.cheats = "Cheats";
    lang.searcher.find_exact_value = "Find exact value";
    lang.searcher.find_unknown_value = "Find unknown value";
    lang.searcher.find_text = "Find text";
    lang.searcher.search_settings = "Search settings";
    lang.searcher.reset_search = "Reset search";
    lang.searcher.search_history = "Search history";
    lang.searcher.no_search_history = "No search history";
    lang.options.pause_game = "Pause game: %s";
    lang.options.dump_ram = "Dump RAM (disabled)";
    lang.options.dump_kmem = "Dump kernel memory (disabled)";
    lang.options.real_addressing = "Real addressing: %s";
    lang.options.cheat_hz = "Cheat frequency: %i Hz";
    lang.options.hijack_pspar_buttons = "Hijack PSPAR buttons: %s";
    lang.options.hb_all_pbps = "Homebrew PBP IDs: %s";
    lang.options.load_color_file = "Color file: %i";
    lang.options.max_text_viewer_lines = "Max text rows: %i";
    lang.options.swap_xo = "Swap X/O: %s";
    lang.options.usb = "USB storage";
    lang.options.corrupt_psid = "Corrupt PSID (disabled)";
    lang.options.load_memory_patch = "Load memory patch (disabled)";
    lang.options.change_language = "Language: %s by %s";
    lang.options.change_menu_key = "Change menu key";
    lang.options.change_trigger_key = "Change trigger key";
    lang.options.change_screenshot_key = "Change screenshot key";
    lang.options.max_cheats = "Maximum cheats: %i";
    lang.options.max_blocks = "Maximum code blocks: %i";
    lang.options.enable_autooff = "Auto-off: %s";
    lang.options.save_cheats = "Save cheats (disabled)";
    lang.options.load_cheats = "Load cheats (disabled)";
    lang.options.reset_settings = "Reset settings (disabled)";
    lang.options.save_settings = "Save settings (disabled)";
    lang.options.system_tools = "System tools (disabled)";
    lang.options.kill_tempar = "Exit TempAR";
    lang.info.name = "English"; lang.info.author = "TempAR UI test";
    lang.browser_disassembler.help = "Memory view is synthetic fixture data only";
    lang.cheat_edit.help = "Editing is disabled in this user-mode preview";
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
    tab_selected = (char)selected_tab;
    menu.bd.no = 0;
    pspDebugScreenSetBackColor(colors.bgcolor);
    pspDebugScreenClear();
    layout_heading();
    switch (selected_tab) {
        case 0: ui_render_cheats(selected_row); break;
        case 1: ui_render_searcher(selected_row); break;
        case 2: ui_render_options(selected_row); break;
        case 3: ui_render_browser(selected_row); break;
        default: ui_render_credits(selected_row); break;
    }
    line_print(32);
    pspDebugScreenSetTextColor(colors.color01);
    pspDebugScreenSetXY(0, 33);
    pspDebugScreenPrintf("X = Select; O = Cancel/Return to Game");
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
            unsigned int n = 0;
            do { selected_row = selected_row ? selected_row - 1 : row_count() - 1; }
            while (selected_tab == 2 && !option_row_selectable(selected_row) && ++n < 31);
        } else if (buttons & PSP_CTRL_DOWN) {
            unsigned int n = 0;
            do { selected_row = (selected_row + 1) % row_count(); }
            while (selected_tab == 2 && !option_row_selectable(selected_row) && ++n < 31);
        } else if (buttons & PSP_CTRL_LEFT) {
            if (selected_tab == 2) ui_handle_adjust(selected_tab, selected_row, -1);
        } else if (buttons & PSP_CTRL_RIGHT) {
            if (selected_tab == 2) ui_handle_adjust(selected_tab, selected_row, 1);
        } else if (buttons & PSP_CTRL_LTRIGGER) {
            selected_tab = selected_tab ? selected_tab - 1 : 4;
            selected_row = 0;
        } else if (buttons & PSP_CTRL_RTRIGGER) {
            selected_tab = (selected_tab + 1) % 5;
            selected_row = 0;
        } else if (buttons & PSP_CTRL_CROSS) {
            if (selected_tab == 2 && selected_row == 30) done = 1;
            else ui_handle_action(selected_tab, selected_row);
        } else if (buttons & PSP_CTRL_CIRCLE) {
            done = 1;
        }

        sceKernelDelayThread(50000);
    }

    sceKernelExitDeleteThread(0);
    return 0;
}
