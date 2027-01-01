CC      := gcc
CFLAGS  := -Wall -O2
SRCS    := main.c contact.c validation.c duplicate.c
HEADERS := contact.h

ifeq ($(OS),Windows_NT)
	TARGET := addressbook.exe
	RM     := del /Q /F
	RUN    := .\$(TARGET)
else
	TARGET := addressbook
	RM     := rm -f
	RUN    := ./$(TARGET)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	$(RUN)

clean:
ifeq ($(OS),Windows_NT)
	@if exist $(TARGET) $(RM) $(TARGET)
else
	$(RM) $(TARGET)
endif
