CC = clang
CFLAGS = -Wall -Wextra -MMD -MP -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib -lSDL3 -lSDL3_image

BUILD_DIR = build
ASSET_SRC_DIR = assets
ASSET_OUT_DIR = $(BUILD_DIR)/assets
ASSETS = $(wildcard $(ASSET_SRC_DIR)/*)
COPIED_ASSETS = $(patsubst $(ASSET_SRC_DIR)/%,$(ASSET_OUT_DIR)/%,$(ASSETS))

SRCS = main.c $(wildcard src/*.c)
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(patsubst src/%.c,%.c,$(SRCS)))
DEPS = $(OBJS:.o=.d)
TARGET = $(BUILD_DIR)/app

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS) $(COPIED_ASSETS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(ASSET_OUT_DIR):
	mkdir -p $(ASSET_OUT_DIR)

$(ASSET_OUT_DIR)/%: $(ASSET_SRC_DIR)/% | $(ASSET_OUT_DIR)
	cp -R $< $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)

.PHONY: run clean