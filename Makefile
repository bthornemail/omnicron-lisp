CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -O2

INCLUDE  = -Iinclude

SRC_DIR  = src
TEST_DIR = tests
BUILD_DIR = build

LIB_SRC  = $(SRC_DIR)/omnicron_lisp.c
LIB_OBJ  = $(SRC_DIR)/omnicron_lisp.o

.PHONY: all clean test

all: $(BUILD_DIR)/test_scope_form

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(LIB_OBJ): $(LIB_SRC) include/omnicron_lisp.h
	$(CC) $(CFLAGS) $(INCLUDE) -c $(LIB_SRC) -o $(LIB_OBJ)

$(BUILD_DIR)/test_scope_form: $(LIB_OBJ) $(TEST_DIR)/test_scope_form.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) $(LIB_OBJ) $(TEST_DIR)/test_scope_form.c -o $(BUILD_DIR)/test_scope_form

test: $(BUILD_DIR)/test_scope_form
	./$(BUILD_DIR)/test_scope_form

clean:
	rm -rf $(BUILD_DIR) $(SRC_DIR)/*.o
