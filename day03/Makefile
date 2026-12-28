CC = gcc                                                # 指定编译器（以后交叉编译香橙派只改这里）
CFLAGS = -Wall -Wextra -Werror -g                       # 统一编译选项：全警告当错误 + 调试符号表
TARGETS = endian_demo struct_align_demo callback_demo   # 填空位：列出本目录要生成的 3 个可执行文件名

all: $(TARGETS)                                         # 默认总目标：依次把 3 个程序都编出来

%: %.c                                                  # 模式匹配规则：任意目标名，都由同名 .c 文件编译而来
	$(CC) $(CFLAGS) $< -o $@                           

.PHONY: all clean                                       # 声明伪目标，防止目录里恰好有同名文件导致失效
clean:
	rm -f $(TARGETS) core*                              