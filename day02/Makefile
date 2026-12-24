CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
TARGETS = my_memmove heap_demo

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

.PHONY: all clean
clean:
	rm -f $(TARGETS) core*