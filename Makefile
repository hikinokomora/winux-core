CC = cl
CFLAGS = /nologo /O2 /W3 /I$(COMMON_DIR)
LDFLAGS = /nologo

COMMON_DIR = common
CMDS_DIR = cmds
BUILD_DIR = build
BIN_DIR = bin

COMMON_SRCS = $(COMMON_DIR)\argparse.c $(COMMON_DIR)\common.c
COMMON_OBJS = $(BUILD_DIR)\argparse.obj $(BUILD_DIR)\common.obj

all: dirs $(BIN_DIR)\ls.exe

dirs:
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

$(BUILD_DIR)\argparse.obj: $(COMMON_DIR)\argparse.c $(COMMON_DIR)\argparse.h
	$(CC) $(CFLAGS) /c /Fo$@ $(COMMON_DIR)\argparse.c

$(BUILD_DIR)\common.obj: $(COMMON_DIR)\common.c $(COMMON_DIR)\common.h
	$(CC) $(CFLAGS) /c /Fo$@ $(COMMON_DIR)\common.c

$(BUILD_DIR)\ls.obj: $(CMDS_DIR)\ls\ls.c
	$(CC) $(CFLAGS) /c /Fo$@ $(CMDS_DIR)\ls\ls.c

$(BIN_DIR)\ls.exe: $(BUILD_DIR)\ls.obj $(COMMON_OBJS)
	$(CC) $(LDFLAGS) /Fe$@ $**

clean:
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	@if exist $(BIN_DIR) rmdir /s /q $(BIN_DIR)

.PHONY: all dirs clean
