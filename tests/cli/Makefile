# Makefile for Toxic-GTK CLI Tests

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
LDFLAGS = -ltoxcore -lpthread -lm

# Toxic 源码路径
TOXIC_SRC = /home/user/sync_codes/toxic-gtk/toxic/src
TOXIC_INC = /home/user/sync_codes/toxic-gtk/toxic/src

# 测试程序列表
TESTS = test_toxic_init

.PHONY: all clean run

all: $(TESTS)

# 通用规则：编译测试程序
test_%: test_%.c
	$(CC) $(CFLAGS) -I$(TOXIC_INC) -o $@ $< $(LDFLAGS)
	@echo "✓ 编译完成：$@"

# 清理
clean:
	rm -f $(TESTS)
	@echo "✓ 清理完成"

# 运行测试
run: test_toxic_init
	./test_toxic_init
