# 注释单独占一行！
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -pthread
TARGETS = race_demo test_rb

all: $(TARGETS)

# 单文件程序：race_demo
race_demo: race_demo.c
	$(CC) $(CFLAGS) $< -o $@

# 多文件程序：依赖 .c 和 .h，改了 ring_buffer.h 也会自动重编；命令里只把两个 .c 交给 gcc 编译链接
test_rb: test_rb.c ring_buffer.c ring_buffer.h
	$(CC) $(CFLAGS) test_rb.c ring_buffer.c -o $@

.PHONY: all clean
clean:
	rm -f $(TARGETS) *.o core*