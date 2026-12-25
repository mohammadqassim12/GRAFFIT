CFLAGS ?= -g -O1 -Wall -Wextra
SANITIZE = -fsanitize=address,undefined -fno-sanitize-recover=all
BUILD = build

.PHONY: all test clean

all: $(BUILD)/demo

$(BUILD)/graffit_driver $(BUILD)/test_regressions: CFLAGS += $(SANITIZE)

$(BUILD)/%: %.c graffit.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

test: $(BUILD)/graffit_driver $(BUILD)/test_regressions
	$(BUILD)/graffit_driver
	$(BUILD)/test_regressions

clean:
	rm -rf $(BUILD)
