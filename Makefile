# Makefile for Oregon Trail C64
# Uses oscar64 cross-compiler
#
# Usage:
#   make          - Build the .prg file
#   make run      - Build and run in VICE
#   make clean    - Remove build artifacts

CC = oscar64
OSCAR_INC = $(OSCAR)/include
CFLAGS = -O0 -i=include -tm=c64 -ii="$(OSCAR_INC)"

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
          src/gfx.c \
          src/map.c \
          src/weather.c

TARGET = oregon-trail.prg
VICE = x64sc

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

run: $(TARGET)
	$(VICE) $(TARGET)

clean:
	rm -f $(TARGET)
	rm -f *.asm *.map *.lbl

.PHONY: all clean run