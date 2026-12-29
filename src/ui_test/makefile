TARGET = tempar-ui-test
OBJS = main.o menu.o

INCDIR = ../include
CFLAGS = -O2 -G0 -Wall -I../include -D_TEMPAR_EBOOT_UI_TEST_ -ffunction-sections -fdata-sections
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LDFLAGS = -Wl,--gc-sections
LIBS = -lpspdebug

BUILD_PRX = 0
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = TempAR UI Test

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

menu.o: ../objects/menu.c
	$(CC) $(CFLAGS) -c -o $@ $<
