CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic
PROGRAMS = showfile listdir chdir_demo
OBJECTS = $(addsuffix .o,$(PROGRAMS))

.PHONY: all clean
all: $(PROGRAMS)

$(PROGRAMS): %: %.o
	$(CC) $(LDFLAGS) -o $@ $< $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJECTS)
