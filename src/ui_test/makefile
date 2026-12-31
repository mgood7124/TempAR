TARGET = tempar-ui-test
OBJS = main.o menu_ui_renderer.o

INCDIR = ../include
UI_TEST_INITIAL_TAB ?= 2
CFLAGS = -DUI_TEST_INITIAL_TAB=$(UI_TEST_INITIAL_TAB) -O2 -G0 -Wall -I../include -D_TEMPAR_EBOOT_UI_TEST_ -D_FONT_acorn
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LDFLAGS =
LIBS = -lpspdebug

BUILD_PRX = 0
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = TempAR UI Test

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
