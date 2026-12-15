CC = gcc

CFLAGS = -Iheaders

DEPFLAGS = -MMD -MP

TARGET = target.out
SRC_DIR = src
OBJ_DIR = build
MAIN = main.c

SOURCES = $(shell find $(SRC_DIR) -type f -name '*.c')

OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

MAIN_OBJ = $(OBJ_DIR)/main.o

ALL_OBJECTS = $(MAIN_OBJ) $(OBJECTS)

DEPS = $(ALL_OBJECTS:.o=.d)

.PHONY: all clean rebuild

all: $(TARGET)

$(TARGET): $(ALL_OBJECTS)
	$(CC) $^ -o $@

$(MAIN_OBJ): $(MAIN)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

rebuild: clean all
