/*
 * User-mode-safe TempAR tab renderer.
 *
 * The heading, separators and line helpers are the same implementations used
 * by TempAR's menu.c. Tab ordering, labels, row emphasis and layout mirror the
 * real screens, but local fixture state replaces plugin/kernel/game memory.
 */
#include <pspdebug.h>
#include <stdio.h>
#include "config.h"
#include "language.h"
#include "cheat.h"
#include "menu.h"

extern Config cfg;
extern Colors colors;
extern Language lang;
MenuState menu;
char tab_selected = 0;
extern char *gameid_get(char force_refresh);

/* These three helpers and layout_heading are retained from TempAR menu.c. */
void line_clear(int line)
{
    if (line < 0) {
        int i = 68 - pspDebugScreenGetX();
        while (i-- > 0) puts(" ");
    } else {
        pspDebugScreenSetXY(0, line);
        printf("%-68s", "");
        pspDebugScreenSetXY(0, line);
    }
}

void line_print(int line)
{
    const char l[69] = {
        0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,
        0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,
        0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,
        0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,
        0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,
        0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0
    };
    if (pspDebugScreenGetX() > 0) line_clear(-1);
    if (line >= 0) pspDebugScreenSetXY(0, line);
    pspDebugScreenSetTextColor(colors.linecolor);
    puts(l);
}

void layout_heading(void)
{
    int i;
    line_print(0);
    puts("  ");
    for (i = 0; i < 5; ++i) {
        pspDebugScreenSetTextColor(i == tab_selected ? colors.color03 : colors.color04);
        switch (i) {
            case 0: puts(lang.tabs.cheater); break;
            case 1: puts(lang.tabs.searcher); break;
            case 2: puts(lang.tabs.prx); break;
            case 3:
                printf((menu.bd.view ? lang.tabs.browser : lang.tabs.decoder), menu.bd.no);
                break;
            case 4: puts(gameid_get(0)); break;
        }
        puts(" ");
    }
    if (cfg.cheat_status) {
        pspDebugScreenSetTextColor(0xFF00FF00);
        puts(lang.tabs.cheats_on);
    } else {
        pspDebugScreenSetTextColor(colors.color03);
        puts(lang.tabs.cheats_off);
    }
    line_print(-1);
}

#define ROWS 26
static Cheat fixture_cheats[] = {
    {"Example cheat folder", 0, 0, 0, FOLDER_EXPANDED | FOLDER_MULTI_SELECT},
    {"Infinite Health", 0, 0, 2, CHEAT_SELECTED},
    {"Infinite Ammo", 0, 2, 2, 0},
    {"Max Money", 0, 4, 2, CHEAT_CONSTANT},
    {"Comment: gameplay options", 0, 0, 0, FOLDER_COMMENT},
    {"Unlock All Levels", 0, 6, 2, 0},
    {"Example one-shot code", 0, 8, 1, CHEAT_SELECTED}
};
static const int option_count = 31;
static unsigned int searcher_runs;
static unsigned int searcher_last_action;
static unsigned int searcher_mode;
static const char *const searcher_action_names[7] = {"Find exact value", "Find unknown value", "Find unknown 16-bit value", "Find unknown 32-bit value", "Find text", "Search settings", "Reset search"};
static int option_values[31] = {0,0,0,1,10,0,0,0,30,0,0,0,0,0,0,0,0,0,0,500,1000,0,0,0,0,0,0,0,0,0,0};
static const unsigned char option_selectable[31] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,0,1,1,1,0,1,1,0,1,1,0,1,1};
static unsigned int preview_dump_count;
void ui_handle_adjust(unsigned int tab, unsigned int row, int direction)
{
    if (tab != 2 || row >= 31 || !direction) return;
    switch (row) {
        case 1:
            option_values[row] += direction;
            if (option_values[row] < 0) option_values[row] = 0;
            if (option_values[row] > 999) option_values[row] = 999;
            break;
        case 4:
            option_values[row] += direction * 5;
            if (option_values[row] < 0) option_values[row] = 0;
            if (option_values[row] > 200) option_values[row] = 200;
            break;
        case 7:
            option_values[row] += direction;
            if (option_values[row] < 0) option_values[row] = 0;
            if (option_values[row] > 99) option_values[row] = 99;
            break;
        case 8:
            option_values[row] += direction * 100;
            if (option_values[row] < 0) option_values[row] = 0;
            if (option_values[row] > 5000) option_values[row] = 5000;
            break;
        case 19:
        case 20:
            option_values[row] += direction * 8;
            if (option_values[row] < 8) option_values[row] = 8;
            if (option_values[row] > 4096) option_values[row] = 4096;
            break;
        case 24:
            option_values[row] += direction;
            if (option_values[row] < 0) option_values[row] = 0;
            if (option_values[row] > 9) option_values[row] = 9;
            break;
    }
}

void ui_handle_action(unsigned int tab, unsigned int row)
{
    unsigned int i;
    if (tab == 0 && row > 0 && row < 7) {
        if (fixture_cheats[row].length && !(fixture_cheats[row].flags & CHEAT_CONSTANT))
            fixture_cheats[row].flags ^= CHEAT_SELECTED;
        cfg.cheat_status = 0;
        for (i = 1; i < 7; ++i)
            if (fixture_cheats[i].flags & CHEAT_SELECTED) cfg.cheat_status = 1;
    } else if (tab == 1 && row < 7) {
        searcher_last_action = row + 1;
        if (row == 0) { searcher_mode = 0; searcher_runs++; }
        else if (row >= 1 && row <= 3) { searcher_mode = 1; searcher_runs++; }
        else if (row == 4) { searcher_mode = 2; searcher_runs++; }
        else if (row == 5) searcher_mode = (searcher_mode + 1) % 3;
        else if (row == 6) { searcher_runs = 0; searcher_last_action = 0; }
    } else if (tab == 2 && row < 31) {
        switch (row) {
            case 0: case 3: case 5: case 6: case 9: case 21:
                option_values[row] = !option_values[row];
                break;
            case 1:
                preview_dump_count++;
                option_values[row]++;
                break;
            case 7:
                option_values[row] = (option_values[row] + 1) % 5;
                break;
            default:
                /* Other operations are intentionally inert in the EBOOT. */
                break;
        }
    } else if (tab == 3) {
        menu.bd.view = !menu.bd.view;
    }
}

static void row_prefix(int selected, int row)
{
    pspDebugScreenSetTextColor(selected == row ? colors.color01 : colors.color02);
    pspDebugScreenPrintf(selected == row ? " > " : "   ");
}

void ui_render_cheats(unsigned int selected)
{
    int i;
    pspDebugScreenSetXY(0, 3);
    for (i = 0; i < 25; ++i) {
        const Cheat *c = (i < (int)(sizeof(fixture_cheats)/sizeof(fixture_cheats[0])))
                         ? &fixture_cheats[i] : NULL;
        row_prefix((int)selected, i);
        if (c) {
            if (c->length == 0) {
                pspDebugScreenSetTextColor(colors.color10);
            } else if (c->flags & CHEAT_CONSTANT) {
                pspDebugScreenSetTextColor(colors.color06);
                pspDebugScreenPrintf("[%s] ", lang.misc.y);
            } else if (c->flags & CHEAT_SELECTED) {
                pspDebugScreenSetTextColor(colors.color07);
                pspDebugScreenPrintf("[%s] ", lang.misc.y);
            } else {
                pspDebugScreenSetTextColor(colors.color05);
                pspDebugScreenPrintf("[%s] ", lang.misc.n);
            }
            pspDebugScreenPrintf("%s", c->name);
        }
        line_clear(-1);
    }
    line_print(29);
    pspDebugScreenSetTextColor(colors.color01);
    pspDebugScreenPrintf("  %s: %i   %s", lang.cheater.cheats, 7,
                         "Preview fixture - no cheat is applied");
}

void ui_render_searcher(unsigned int selected)
{
    const char *items[7];
    int i;
    items[0]=lang.searcher.find_exact_value;
    items[1]=lang.searcher.find_unknown_value;
    items[2]="Find unknown 16-bit value";
    items[3]="Find unknown 32-bit value";
    items[4]=lang.searcher.find_text;
    items[5]=lang.searcher.search_settings;
    items[6]=lang.searcher.reset_search;
    pspDebugScreenSetXY(0,3);
    for(i=0;i<7;i++) {
        row_prefix((int)selected,i);
        pspDebugScreenPrintf("%s",items[i]);
        line_clear(-1);
    }
    line_print(12);
    pspDebugScreenSetTextColor(colors.color01);
    pspDebugScreenPrintf("  %s",lang.searcher.search_history);
    line_print(14);
    pspDebugScreenSetTextColor(colors.color02);
    if(searcher_runs) pspDebugScreenPrintf("  Preview searches: %u  Last: %s",searcher_runs,searcher_action_names[searcher_last_action-1]);
    else pspDebugScreenPrintf("  %s",lang.searcher.no_search_history);
    line_print(16);
    pspDebugScreenSetTextColor(colors.color02);
    pspDebugScreenPrintf("  Search mode: %s",searcher_mode==0?"Exact value":(searcher_mode==1?"Unknown value":"Text"));
    line_print(29);
    pspDebugScreenSetTextColor(colors.color06);
    pspDebugScreenPrintf("  Preview only - no game memory is scanned");
}

void ui_render_options(unsigned int selected)
{
    int i, start=(selected>14 ? (int)selected-14 : 0);
    for(i=0;i<ROWS;i++) {
        int n=start+i;
        if(n>=option_count) break;
        pspDebugScreenSetXY(0,3+i);
        row_prefix((int)selected,n);
        switch(n) {
            case 0: pspDebugScreenPrintf(lang.options.pause_game,option_values[n]?lang.misc._true:lang.misc._false); break;
            case 1: pspDebugScreenPrintf("Dump RAM preview #%i (no file written)",option_values[n]); break;
            case 2: pspDebugScreenPrintf("%s",lang.options.dump_kmem); break;
            case 3: pspDebugScreenPrintf(lang.options.real_addressing,option_values[n]?lang.misc._true:lang.misc._false); break;
            case 4: pspDebugScreenPrintf(lang.options.cheat_hz,option_values[n]); break;
            case 5: pspDebugScreenPrintf(lang.options.hijack_pspar_buttons,option_values[n]?lang.misc._true:lang.misc._false); break;
            case 6: pspDebugScreenPrintf(lang.options.hb_all_pbps,option_values[n]?lang.misc._true:lang.misc._false); break;
            case 7: pspDebugScreenPrintf(lang.options.load_color_file,option_values[n]); break;
            case 8: pspDebugScreenPrintf(lang.options.max_text_viewer_lines,option_values[n]); break;
            case 9: pspDebugScreenPrintf(lang.options.swap_xo,option_values[n]?lang.misc._true:lang.misc._false); break;
            case 10: pspDebugScreenPrintf("%s - %s",lang.options.usb,lang.misc.not_supported); break;
            case 11: pspDebugScreenPrintf("%s",lang.options.corrupt_psid); break;
            case 12: pspDebugScreenPrintf("%s",lang.options.load_memory_patch); break;
            case 13: pspDebugScreenPrintf(lang.options.change_language,lang.info.name,lang.info.author); break;
            case 15: pspDebugScreenPrintf("%s",lang.options.change_menu_key); break;
            case 16: pspDebugScreenPrintf("%s",lang.options.change_trigger_key); break;
            case 17: pspDebugScreenPrintf("%s",lang.options.change_screenshot_key); break;
            case 19: pspDebugScreenPrintf(lang.options.max_cheats,option_values[n]); break;
            case 20: pspDebugScreenPrintf(lang.options.max_blocks,option_values[n]); break;
            case 21: pspDebugScreenPrintf(lang.options.enable_autooff,option_values[n]?lang.misc._true:lang.misc._false); break;
            case 23: pspDebugScreenPrintf("%s (disabled)",lang.options.save_cheats); break;
            case 24: pspDebugScreenPrintf("%s (file %i, preview only)",lang.options.load_cheats,option_values[n]); break;
            case 26: pspDebugScreenPrintf("%s",lang.options.reset_settings); break;
            case 27: pspDebugScreenPrintf("%s",lang.options.save_settings); break;
            case 28: pspDebugScreenPrintf("%s",lang.options.system_tools); break;
            case 29: pspDebugScreenPrintf("%s",lang.options.kill_tempar); break;
            default: pspDebugScreenPrintf(" "); break;
        }
        line_clear(-1);
    }
    line_print(29);
    pspDebugScreenSetTextColor(colors.color06);
    pspDebugScreenPrintf("  Settings are read-only in standalone EBOOT");
}

void ui_render_browser(unsigned int selected)
{
    int i, j;
    pspDebugScreenSetXY(0, 3);
    pspDebugScreenSetTextColor(colors.color02);

    if (menu.bd.view) {
        /* Browser view: deterministic bytes, never dereference PSP memory. */
        pspDebugScreenPrintf("  %-10s %-48s %s", lang.misc.address, "Hexadecimal bytes", lang.misc.ascii);
        line_clear(-1);
        for (i = 0; i < 26; ++i) {
            unsigned int addr = 0x08800000u + (unsigned int)i * 16u;
            pspDebugScreenSetTextColor(i == (int)selected ? colors.color01 : colors.color02);
            pspDebugScreenPrintf("  %08X   ", addr);
            for (j = 0; j < 16; ++j) {
                unsigned int byte = ((unsigned int)i * 17u + (unsigned int)j * 29u + 0x41u) & 0xffu;
                pspDebugScreenPrintf("%02X ", byte);
            }
            pspDebugScreenPrintf(" |");
            for (j = 0; j < 16; ++j) {
                unsigned int byte = ((unsigned int)i * 17u + (unsigned int)j * 29u + 0x41u) & 0xffu;
                pspDebugScreenPrintf("%c", (byte >= 0x20 && byte <= 0x7e) ? (char)byte : '.');
            }
            pspDebugScreenPrintf("|");
            line_clear(-1);
        }
        line_print(29);
        pspDebugScreenSetTextColor(colors.color06);
        pspDebugScreenPrintf("  Synthetic memory browser - Cross switches to decoder");
    } else {
        /* Decoder view: synthetic MIPS words and readable mnemonic fixtures. */
        static const char *const mnemonics[8] = {
            "addu  v0, v0, v1", "lw    v0, 0x10(sp)",
            "sw    v0, 0x14(sp)", "addiu a0, zero, 1",
            "beq   v0, zero, +0x10", "nop",
            "lui   v1, 0x0880", "jr    ra"
        };
        pspDebugScreenPrintf("  %-11s %-11s %-9s %s", lang.misc.address,
                             lang.misc.hex, lang.misc.opcode, lang.misc.args);
        line_clear(-1);
        for (i = 0; i < 26; ++i) {
            unsigned int addr = 0x08800000u + (unsigned int)i * 4u;
            unsigned int op = (unsigned int[]){0x00431021u,0x8fa20010u,0xafa20014u,
                0x24040001u,0x10400003u,0x00000000u,0x3c030880u,0x03e00008u}[i % 8];
            pspDebugScreenSetTextColor(i == (int)selected ? colors.color01 : colors.color02);
            pspDebugScreenPrintf("  0x%08X  0x%08X  %s", addr, op, mnemonics[i % 8]);
            line_clear(-1);
        }
        line_print(29);
        pspDebugScreenSetTextColor(colors.color06);
        pspDebugScreenPrintf("  Synthetic MIPS decoder - Cross switches to browser");
    }
}

void ui_render_credits(unsigned int selected)
{
    (void)selected;
    pspDebugScreenSetXY(0,8);
    pspDebugScreenSetTextColor(colors.color02);
    pspDebugScreenPrintf("             TempAR - PSP cheat utility\n\n");
    pspDebugScreenPrintf("       PPSSPP standalone UI verification build\n\n\n");
    pspDebugScreenPrintf("       Real TempAR heading and line rendering\n\n");
    pspDebugScreenPrintf("       Fixture data only; no kernel plugin APIs\n\n\n");
    pspDebugScreenSetTextColor(colors.color06);
    pspDebugScreenPrintf("       Project: github.com/mgood7124/TempAR");
    line_print(29);
}
