# Makefile for Oregon Trail C64
# Uses oscar64 cross-compiler
#
# Prerequisites:
#   - oscar64 installed and in PATH
#     (https://github.com/drmortalwombat/oscar64)
#   - VICE emulator for testing (optional)
#
# Usage:
#   make          - Build the .prg file
#   make run      - Build and run in VICE
#   make clean    - Remove build artifacts

# oscar64 compiler
CC = oscar64

# Compiler flags
# -O2 = optimization level 2
# -i=include  = include path
# -tm=c64     = target platform
# -o=         = output file
CFLAGS = -O2 -i=include -tm=c64

# Source files
SOURCES = src/main.c \
          src/screen.c \
          src/title.c \
          src/shop.c \
          src/travel.c \
          src/events.c \
          src/hunting.c \
          src/death.c \
          src/win.c \
          src/util.c \
          src/gfx.c

# Output
TARGET = oregon-trail.prg

# VICE emulator (adjust path as needed)
VICE = x64sc

# ============================================================
# Build rules
# ============================================================

# oscar64 compiles all sources in one invocation
all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o=$(TARGET) $(SOURCES)

# Run in VICE emulator
run: $(TARGET)
	$(VICE) $(TARGET)

# Clean build artifacts
clean:
	rm -f $(TARGET)
	rm -f *.asm *.map *.lbl

# ============================================================
# Development helpers
# ============================================================

# Build with maximum optimization
release:
	$(CC) -O3 -i=include -tm=c64 -o=$(TARGET) $(SOURCES)

# Build with debug info
debug:
	$(CC) -O0 -i=include -tm=c64 -o=$(TARGET) $(SOURCES)

.PHONY: all clean run release debug