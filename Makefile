CC = clang
CPPFLAGS = -Iinclude -MMD -MP
CFLAGS = -Werror -Wall -Wpedantic -Wextra 

TARGET = main
SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c, build/%.o, $(SRCS))


all: CFLAGS += -O2
all: $(TARGET)

debug: CFLAGS += -g -gdwarf-4
debug: $(TARGET)

asan: CFLAGS += -g -fsanitize=address
asan: build/main.o
	$(CC) $(CFLAGS) $< -o $@.out
	rm -f $^

lsan: CFLAGS += -g -fsanitize=leak
lsan: build/main.o
	$(CC) $(CFLAGS) $< -o $@.out
	rm -f $^

ubsan: CFLAGS += -g -fsanitize=undefined
ubsan: build/main.o
	$(CC) $(CFLAGS) $< -o $@.out
	rm -f $^

# Link objects into the binary in ROOT
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Compile src/*.c into build/*.o
build/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Include auto-generated header dependencies
-include $(DEPS)

clean: 
	rm -f arith *.out build/*.o

.PHONY: all clean debug


