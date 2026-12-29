/*
 * TempAR UI renderer subset for the standalone PPSSPP test EBOOT.
 * These functions are copied verbatim from objects/menu.c so the test uses
 * TempAR's real debug-screen line and tab-heading renderer without compiling
 * the kernel-only plugin entry points and actions.
 */
#include <pspdebug.h>
#include <stdio.h>
#include "config.h"
#include "language.h"
#include "menu.h"
#include "cheat.h"

extern Config cfg;
extern Colors colors;
extern Language lang;
MenuState menu;
char tab_selected = 0;
extern char *gameid_get(char force_refresh);

void line_clear(int line) {
	if(line < 0) {
		int i = 68 - pspDebugScreenGetX();
		while(i-- > 0) {
			puts(" ");
		}
	} else {
		pspDebugScreenSetXY(0, line);
		printf("%-68s", "");
		pspDebugScreenSetXY(0, line);
	}
}
void line_print(int  line) {
	const char l[69] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
		0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
		0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
		0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
		0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0};

	if(pspDebugScreenGetX() > 0) {
		line_clear(-1);
	}

	if(line >= 0) {
		pspDebugScreenSetXY(0, line);
	}

	pspDebugScreenSetTextColor(colors.linecolor);
	puts(l);
}
void layout_heading() {
	int i;

	line_print(0);

	puts("  ");

	for(i = 0; i < 5; i++) {
		pspDebugScreenSetTextColor(i == tab_selected ? colors.color03 : colors.color04); // highlight selected tab

		switch(i) {
			case 0:
				puts(lang.tabs.cheater);
				break;
			case 1:
				puts(lang.tabs.searcher);
				break;
			case 2:
				puts(lang.tabs.prx);
				break;
			case 3:
				printf((menu.bd.view ? lang.tabs.browser : lang.tabs.decoder), menu.bd.no);
				break;
			case 4:
				puts(gameid_get(0));
				break;
		}

		puts(" ");
	}

	if(cfg.cheat_status) {
		pspDebugScreenSetTextColor(0xFF00FF00);
		puts(lang.tabs.cheats_on);
	} else {
		pspDebugScreenSetTextColor(colors.color03);
		puts(lang.tabs.cheats_off);
	}

	line_print(-1);
}
