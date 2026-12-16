CC = clang
CFLAGS = -Wall -Wextra -MMD -MP -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib -lSDL3 -lSDL3_image

BUILD_DIR = build
ASAN_DIR = build-asan

ASSET_SRC_DIR = assets
ASSET_OUT_DIR = $(BUILD_DIR)/assets
ASAN_ASSET_OUT_DIR = $(ASAN_DIR)/assets

ASSETS = $(wildcard $(ASSET_SRC_DIR)/*)
COPIED_ASSETS = $(patsubst $(ASSET_SRC_DIR)/%,$(ASSET_OUT_DIR)/%,$(ASSETS))
ASAN_COPIED_ASSETS = $(patsubst $(ASSET_SRC_DIR)/%,$(ASAN_ASSET_OUT_DIR)/%,$(ASSETS))

SRCS = main.c $(wildcard src/*.c)
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(patsubst src/%.c,%.c,$(SRCS)))
DEPS = $(OBJS:.o=.d)
TARGET = $(BUILD_DIR)/app

ASAN_OBJS = $(patsubst %.c,$(ASAN_DIR)/%.o,$(patsubst src/%.c,%.c,$(SRCS)))
ASAN_DEPS = $(ASAN_OBJS:.o=.d)
ASAN_TARGET = $(ASAN_DIR)/app

SAN_FLAGS = -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS) $(COPIED_ASSETS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(ASAN_TARGET): $(ASAN_OBJS) $(ASAN_COPIED_ASSETS)
	$(CC) $(SAN_FLAGS) $(ASAN_OBJS) $(SAN_FLAGS) $(LDFLAGS) -o $@

asan: $(ASAN_TARGET)
	leaks --atExit -- ./$(ASAN_TARGET)

$(ASSET_OUT_DIR) $(ASAN_ASSET_OUT_DIR):
	mkdir -p $@

$(ASSET_OUT_DIR)/%: $(ASSET_SRC_DIR)/% | $(ASSET_OUT_DIR)
	cp -R $< $@

$(ASAN_ASSET_OUT_DIR)/%: $(ASSET_SRC_DIR)/% | $(ASAN_ASSET_OUT_DIR)
	cp -R $< $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(ASAN_DIR)/%.o: %.c | $(ASAN_DIR)
	$(CC) $(CFLAGS) $(SAN_FLAGS) -c $< -o $@

$(ASAN_DIR)/%.o: src/%.c | $(ASAN_DIR)
	$(CC) $(CFLAGS) $(SAN_FLAGS) -c $< -o $@

$(BUILD_DIR) $(ASAN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(ASAN_DIR)

-include $(DEPS) $(ASAN_DEPS)

.PHONY: run asan clean