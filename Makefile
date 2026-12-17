CC = clang
WARN_FLAGS = -Wall -Wextra
INC_FLAGS = -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib -lSDL3 -lSDL3_image

DEBUG_FLAGS = -g -O0
SAN_FLAGS = -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined

BUILD_DIR = build
ASAN_DIR = build-asan
LEAKS_DIR = build-leaks

ASSET_SRC_DIR = assets
ASSETS = $(wildcard $(ASSET_SRC_DIR)/*)

SRCS = main.c $(wildcard src/*.c)
BASE_OBJS = $(patsubst %.c,%.o,$(patsubst src/%.c,%.o,$(SRCS)))

OBJS = $(addprefix $(BUILD_DIR)/,$(BASE_OBJS))
ASAN_OBJS = $(addprefix $(ASAN_DIR)/,$(BASE_OBJS))
LEAKS_OBJS = $(addprefix $(LEAKS_DIR)/,$(BASE_OBJS))

DEPS = $(OBJS:.o=.d)
ASAN_DEPS = $(ASAN_OBJS:.o=.d)
LEAKS_DEPS = $(LEAKS_OBJS:.o=.d)

TARGET = $(BUILD_DIR)/app
ASAN_TARGET = $(ASAN_DIR)/app
LEAKS_TARGET = $(LEAKS_DIR)/app

COPIED_ASSETS = $(patsubst $(ASSET_SRC_DIR)/%,$(BUILD_DIR)/assets/%,$(ASSETS))
ASAN_COPIED_ASSETS = $(patsubst $(ASSET_SRC_DIR)/%,$(ASAN_DIR)/assets/%,$(ASSETS))
LEAKS_COPIED_ASSETS = $(patsubst $(ASSET_SRC_DIR)/%,$(LEAKS_DIR)/assets/%,$(ASSETS))

run: $(TARGET)
	./$(TARGET)

asan: $(ASAN_TARGET)
	./$(ASAN_TARGET)

leaks: $(LEAKS_TARGET)
	leaks --atExit -- ./$(LEAKS_TARGET)

$(TARGET): $(OBJS) $(COPIED_ASSETS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(ASAN_TARGET): $(ASAN_OBJS) $(ASAN_COPIED_ASSETS)
	$(CC) $(SAN_FLAGS) $(ASAN_OBJS) $(LDFLAGS) -o $@

$(LEAKS_TARGET): $(LEAKS_OBJS) $(LEAKS_COPIED_ASSETS)
	$(CC) $(DEBUG_FLAGS) $(LEAKS_OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/assets/% $(ASAN_DIR)/assets/% $(LEAKS_DIR)/assets/%: $(ASSET_SRC_DIR)/%
	@mkdir -p $(dir $@)
	cp -R $< $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(WARN_FLAGS) -MMD -MP $(INC_FLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(WARN_FLAGS) -MMD -MP $(INC_FLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(ASAN_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(WARN_FLAGS) -MMD -MP $(INC_FLAGS) $(SAN_FLAGS) -c $< -o $@

$(ASAN_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(WARN_FLAGS) -MMD -MP $(INC_FLAGS) $(SAN_FLAGS) -c $< -o $@

$(LEAKS_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(WARN_FLAGS) -MMD -MP $(INC_FLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(LEAKS_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(WARN_FLAGS) -MMD -MP $(INC_FLAGS) $(DEBUG_FLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(ASAN_DIR) $(LEAKS_DIR)

-include $(DEPS) $(ASAN_DEPS) $(LEAKS_DEPS)

.PHONY: run asan leaks clean