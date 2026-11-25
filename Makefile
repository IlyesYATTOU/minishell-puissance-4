CC      := cc
CFLAGS  := -Wall -Wextra -std=c99 -g -fsanitize=address,leak -Werror -pthread
LDFLAGS := -fsanitize=address,leak

BUILD_DIR := Build
SOURCE_DIR := src
TEST_SOURCES := $(wildcard Tests/*.c)
TEST_BINARIES := $(patsubst Tests/%.c,$(BUILD_DIR)/%,$(TEST_SOURCES))

TARGET := main


.PHONY: all test tests expr clean

all: $(TARGET) 

main: $(BUILD_DIR)/main.o $(BUILD_DIR)/externe.o $(BUILD_DIR)/pipe.o $(BUILD_DIR)/redirection.o
	$(CC) $(LDFLAGS) -o $@ $^

run: $(TARGET)
	./$(TARGET)

test: $(BUILD_DIR)/test.o $(BUILD_DIR)/externe.o $(BUILD_DIR)/pipe.o $(BUILD_DIR)/redirection.o
	$(CC) $(LDFLAGS) -o $@ $^

tests: $(TEST_BINARIES)
	@for test in $(TEST_BINARIES); do \
		./$$test; \
	done


$(BUILD_DIR)/%.o: $(SOURCE_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/structures.o: src/interne/structures.c src/interne/structures.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%: Tests/%.c $(BUILD_DIR)/externe.o $(BUILD_DIR)/pipe.o $(BUILD_DIR)/redirection.o $(BUILD_DIR)/structures.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -f $(TARGET) test $(TEST_BINARIES) $(BUILD_DIR)/*.o