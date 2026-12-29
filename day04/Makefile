# Day 4 多目标 Makefile 模板（后续加新练习只需往 TARGETS 后面追加名字）
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
TARGETS = my_cp sensor_log_demo

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

.PHONY: all clean
clean:
	rm -f $(TARGETS) core*