CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Iinclude
DEPFLAGS = -MMD -MP

SRCS = $(wildcard src/*.c)
LIB_SRCS = $(filter-out src/main.c,$(SRCS))
TARGET = app

TEST_SRCS = $(wildcard test/*.c)
TEST_BINS = $(patsubst test/%.c,build/%,$(TEST_SRCS))

.PHONY: all run test clean

# Cible par defaut : compile le programme final (sans les tests)
all: $(TARGET)

$(TARGET): $(SRCS)
	@mkdir -p build
	$(CC) $(CFLAGS) $(DEPFLAGS) -MF build/$(TARGET).d $(SRCS) -o $(TARGET)

# Lance uniquement le projet (sans les tests)
run: $(TARGET)
	./$(TARGET)

# Compile et execute tous les fichiers de test dans test/*.c
test: $(TEST_BINS)
	@for bin in $(TEST_BINS); do \
		echo "=== Execution de $$bin ==="; \
		"$$bin" || exit 1; \
	done

build/%: test/%.c $(LIB_SRCS)
	@mkdir -p build
	$(CC) $(CFLAGS) $(DEPFLAGS) -MF build/$*.d $^ -o $@

-include build/*.d

# Supprime le binaire principal, l'ancien app.d eventuel et le dossier build
clean:
	rm -rf $(TARGET) app.d build