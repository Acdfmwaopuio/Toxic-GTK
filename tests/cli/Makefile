# Makefile for Toxic-GTK CLI Tests

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11 -DTOXICVER="\"test\"" -D_GNU_SOURCE

# 库文件
LDFLAGS_TOXCORE = -ltoxcore -lpthread -lm
LDFLAGS_TOXIC = -ltoxcore -lpthread -lm -lncursesw -lcurl -lconfig -lsodium

# Toxic 源码路径
TOXIC_SRC = /home/user/sync_codes/toxic-gtk/toxic/src
TOXIC_INC = /home/user/sync_codes/toxic-gtk/toxic/src

# Toxic 源文件（用于链接）
TOXIC_OBJS = \
    $(TOXIC_SRC)/api.o \
    $(TOXIC_SRC)/bootstrap.o \
    $(TOXIC_SRC)/friendlist.o \
    $(TOXIC_SRC)/windows.o \
    $(TOXIC_SRC)/settings.o \
    $(TOXIC_SRC)/paths.o \
    $(TOXIC_SRC)/configdir.o \
    $(TOXIC_SRC)/init_queue.o \
    $(TOXIC_SRC)/execute.o \
    $(TOXIC_SRC)/line_info.o \
    $(TOXIC_SRC)/misc_tools.o \
    $(TOXIC_SRC)/toxic_strings.o \
    $(TOXIC_SRC)/prompt.o \
    $(TOXIC_SRC)/chat.o \
    $(TOXIC_SRC)/log.o \
    $(TOXIC_SRC)/notify.o \
    $(TOXIC_SRC)/term_mplex.o

# 测试程序列表
TESTS = test_toxic_init

.PHONY: all clean run

all: $(TESTS)

# 编译 toxcore 测试（不需要 Toxic 源码）
test_toxic_init: test_toxic_init.c
	$(CC) $(CFLAGS) -I$(TOXIC_INC) -o $@ $< $(LDFLAGS_TOXCORE)
	@echo "✓ 编译完成：$@"

# 编译 Toxic API 测试（需要 Toxic 源码）- 目前不可用
# test_toxic_api: test_toxic_api.c $(TOXIC_OBJS)
# 	$(CC) $(CFLAGS) -I$(TOXIC_INC) -o $@ test_toxic_api.c $(TOXIC_OBJS) $(LDFLAGS_TOXIC)
# 	@echo "✓ 编译完成：$@"

# 清理
clean:
	rm -f $(TESTS)
	rm -f $(TOXIC_OBJS)
	@echo "✓ 清理完成"

# 运行测试
run: test_toxic_init
	./test_toxic_init
