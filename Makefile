CC := clang
CFLAGS := -std=gnu11 -Wall -Wextra
LDLIBS := -pthread

SOURCE_DIR := src
BUILD_DIR := build

SOURCES := $(shell find $(SOURCE_DIR) -type f -name '*.c' | sort)
PROGRAMS := $(patsubst $(SOURCE_DIR)/%.c,%,$(SOURCES))
BINARIES := $(addprefix $(BUILD_DIR)/,$(addsuffix .out,$(PROGRAMS)))

.DEFAULT_GOAL := all

.PHONY: all list run clean

all: $(BINARIES)

$(BUILD_DIR)/%.out: $(SOURCE_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(LDLIBS) -o $@

list:
	@printf '%s\n' $(PROGRAMS)

run:
	@test -n "$(PROGRAM)" || { \
		echo "Uso: make run PROGRAM=<modulo/programa>"; \
		echo "Execute 'make list' para ver os programas disponíveis."; \
		exit 1; \
	}
	@$(MAKE) --no-print-directory $(BUILD_DIR)/$(PROGRAM).out
	@./$(BUILD_DIR)/$(PROGRAM).out

clean:
	$(RM) -r $(BUILD_DIR)
