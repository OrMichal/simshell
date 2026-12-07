CC = g++
CFLAGS = -pedantic -Wall -fsanitize=address,undefined -g
TARGET = simshell
SRCS = main.c \
	types/string/impl.c \
	types/string-slice/impl.c \
	core/app/impl.c \
	core/cmd/command/impl.c \
	core/cmd/command-list/impl.c \
	core/cmd/args-list/impl.c \
	core/app/app-context/impl.c

TEST_SRCS = main.c \
	tests/types/string/impl.c \
	tests/impl.c \
	tests/types/string-slice/impl.c \
	tests/types/string-slice-list/impl.c \
	types/string/impl.c \
	types/string-slice/impl.c \

build:
	$(CC) $(SRCS) -O2 -o $(TARGET)

dev:
	$(CC) $(SRCS) $(CFLAGS) -o $(TARGET)

test:
	$(CC) $(TEST_SRCS) $(CFLAGS) -DSTART_TEST -o $(TARGET)
	./$(TARGET) --test

run:
	./$(TARGET)
