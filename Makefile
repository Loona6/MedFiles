CC      ?= gcc
CFLAGS  ?= -std=gnu11 -Wall -Wextra -O2
CPPFLAGS += -Ithird_party

APP_SRC := $(wildcard src/*.c)
LIB_SRC := $(wildcard third_party/*.c)
HEADERS := $(wildcard src/*.h third_party/*.h)
TARGET  := medfiles

# pdfgen uses libm
$(TARGET): $(APP_SRC) $(LIB_SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(APP_SRC) $(LIB_SRC) -o $@ -lm

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: run clean
