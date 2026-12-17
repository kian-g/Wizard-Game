CC = clang
WARN_FLAGS = -Wall -Wextra
INC_FLAGS = -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib -lSDL3 -lSDL3_image

DEBUG_FLAGS = -g -O0
SAN_FLAGS = -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined

BUILD_DIR = build
ASAN_DIR = build-asan
LEAKS_DIR = build-leaks
ALL_DIRS = $(BUILD_DIR) $(ASAN_DIR) $(LEAKS_DIR)
LEAKS_REPORT = $(LEAKS_DIR)/leaks.txt

ASSET_SRC_DIR = assets
ASSETS = $(wildcard $(ASSET_SRC_DIR)/*)

SRCS = main.c $(wildcard src/*.c)
BASE_OBJS = $(patsubst %.c,%.o,$(patsubst src/%.c,%.o,$(SRCS)))

OBJS = $(addprefix $(BUILD_DIR)/,$(BASE_OBJS))
ASAN_OBJS = $(addprefix $(ASAN_DIR)/,$(BASE_OBJS))
LEAKS_OBJS = $(addprefix $(LEAKS_DIR)/,$(BASE_OBJS))

DEPS = $(OBJS:.o=.d) $(ASAN_OBJS:.o=.d) $(LEAKS_OBJS:.o=.d)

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
	@MallocStackLogging=1 leaks --atExit -- ./$(LEAKS_TARGET) 2>&1 | awk '\
		/^leaks\(/{next}\
		/not debuggable/{next}\
		/^Process.*leaks for/{print;next}\
		/^STACK OF/{h=$$0;b="";own=0;t=0;next}\
		!t&&h&&/\.[ch]:[0-9]/{own=1}\
		!t&&h&&/^====/{if(own){print"";print h;print b"===="}t=1;next}\
		!t&&h{b=b$$0 ORS;next}\
		t&&/^ +[0-9].*ROOT LEAK:/{if(own)print;next}\
		t&&/TOTAL/{if(own)print;next}\
		t&&/^$$/{h="";t=0;next}\
		t{next}\
	' > $(LEAKS_REPORT) || true
	@echo "Saved leaks report to $(LEAKS_REPORT)"

$(TARGET): $(OBJS) $(COPIED_ASSETS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(ASAN_TARGET): $(ASAN_OBJS) $(ASAN_COPIED_ASSETS)
	$(CC) $(SAN_FLAGS) $(ASAN_OBJS) $(LDFLAGS) -o $@

$(LEAKS_TARGET): $(LEAKS_OBJS) $(LEAKS_COPIED_ASSETS)
	$(CC) $(DEBUG_FLAGS) $(LEAKS_OBJS) $(LDFLAGS) -o $@

define copy_assets
$(1)/assets/%: $(ASSET_SRC_DIR)/%
	@mkdir -p $$(dir $$@)
	cp -R $$< $$@
endef

$(foreach d,$(ALL_DIRS),$(eval $(call copy_assets,$(d))))

define compile_rule
$(1)/%.o: %.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(WARN_FLAGS) -MMD -MP $$(INC_FLAGS) $(2) -c $$< -o $$@

$(1)/%.o: src/%.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(WARN_FLAGS) -MMD -MP $$(INC_FLAGS) $(2) -c $$< -o $$@
endef

$(eval $(call compile_rule,$(BUILD_DIR),$(DEBUG_FLAGS)))
$(eval $(call compile_rule,$(ASAN_DIR),$(SAN_FLAGS)))
$(eval $(call compile_rule,$(LEAKS_DIR),$(DEBUG_FLAGS)))

clean:
	rm -rf $(ALL_DIRS)

-include $(DEPS)

.PHONY: run asan leaks clean