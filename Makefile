CC      := cc
CFLAGS  := -Wall -Wextra -std=c99 -g -fsanitize=address,leak -Werror -pthread
LDFLAGS := -fsanitize=address,leak -pthread

BUILD_DIR := Build
TARGET    := main

# Tous les fichiers de src/ et src/interne/ sont compilés, main.c est exclu des tests
SOURCES       := $(wildcard src/*.c src/interne/*.c)
OBJECTS       := $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(SOURCES)))
TEST_SOURCES  := $(wildcard Tests/*.c)
TEST_BINARIES := $(patsubst Tests/%.c,$(BUILD_DIR)/%,$(TEST_SOURCES))
TEST_OBJECTS  := $(filter-out $(BUILD_DIR)/main.o,$(OBJECTS))

.PHONY: all run test tests clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^

run: $(TARGET)
	./$(TARGET)

# Lance tous les tests et échoue si au moins un test échoue
tests: $(TARGET) $(TEST_BINARIES)
	@statut=0; \
	for test in $(TEST_BINARIES); do \
		./$$test || { echo "ÉCHEC : $$test"; statut=1; }; \
	done; \
	exit $$statut

test: tests

# -MMD -MP génère les dépendances vers les fichiers .h
$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: src/interne/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%: Tests/%.c $(TEST_OBJECTS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -f $(TARGET) $(TEST_BINARIES) $(BUILD_DIR)/*.o $(BUILD_DIR)/*.d

-include $(OBJECTS:.o=.d)
