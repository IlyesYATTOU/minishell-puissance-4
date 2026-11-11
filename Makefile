CC      := cc
CFLAGS  := -Wall -Wextra -std=c99 -g -fsanitize=address,leak -Werror -pthread
LDFLAGS := -fsanitize=address,leak

BUILD_DIR := Build
SOURCE_DIR := Source

TARGET := main


.PHONY: all test expr clean

all: $(TARGET) 

main: $(BUILD_DIR)/main.o $(BUILD_DIR)/externe.o
	$(CC) $(LDFLAGS) -o $@ $^

test: $(BUILD_DIR)/test.o $(BUILD_DIR)/externe.o
	$(CC) $(LDFLAGS) -o $@ $^


$(BUILD_DIR)/%.o: $(SOURCE_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -f $(TARGET) test $(BUILD_DIR)/*.o