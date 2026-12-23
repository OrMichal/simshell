CC ?= gcc
CFLAGS ?= -std=c23 -pedantic -Wall -Wextra
SANFLAGS ?= -fsanitize=address -g
LDFLAGS_SAN ?= -fsanitize=address

TARGET ?= simshell
TEST_TARGET ?= $(TARGET)_test
BUILD_DIR ?= build

SRCS := $(shell find . -name '*.c' -not -path './build/*' -not -path './tests/*')

# Najde všechny testy + společné moduly (pokud testy nepoužívají vlastní kopie všeho)
TEST_SRCS := \
	$(shell find tests -name '*.c' 2>/dev/null) \
	$(shell find types -name '*.c' 2>/dev/null) \
	$(shell find parsers -name '*.c' 2>/dev/null) \
	$(shell find lexer -name '*.c' 2>/dev/null) \
	$(shell find core -name '*.c' 2>/dev/null) \
	$(shell find dict -name '*.c' 2>/dev/null) \
	$(shell find interpretor -name '*.c' 2>/dev/null) \
	main.c

# Objektové a dependency soubory
OBJS := $(patsubst %.c,$(BUILD_DIR)/release/%.o,$(SRCS))
DEV_OBJS := $(patsubst %.c,$(BUILD_DIR)/dev/%.o,$(SRCS))
TEST_OBJS := $(patsubst %.c,$(BUILD_DIR)/test/%.o,$(TEST_SRCS))

DEPS := $(OBJS:.o=.d) $(DEV_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all build dev test run clean

all: dev

# Produkční release build
build: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ -O2 -o $@

$(BUILD_DIR)/release/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -O2 -MMD -MP -c $< -o $@

# Vývojový build se sanitizery a debug symboly
dev: $(TARGET)-dev

$(TARGET)-dev: $(DEV_OBJS)
	$(CC) $^ $(SANFLAGS) $(LDFLAGS_SAN) -o $@

$(BUILD_DIR)/dev/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SANFLAGS) -MMD -MP -c $< -o $@

# Testovací build (oddělená binárka)
test: $(TEST_TARGET)
	./$(TEST_TARGET) --test

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $^ $(SANFLAGS)  $(LDFLAGS_SAN) -o $@

$(BUILD_DIR)/test/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SANFLAGS) -DSTART_TEST -MMD -MP -c $< -o $@

# Spuštění aktuální vývojové verze
run: dev
	./$(TARGET)-dev

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TARGET)-dev $(TEST_TARGET)

-include $(DEPS)
