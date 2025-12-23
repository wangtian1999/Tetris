CC = gcc
CFLAGS = -Wall -g

# 目标文件
TARGET = tetris
SRCS = main.c
OBJS = $(SRCS:.c=.o)

# 默认构建目标
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# 编译规则
%.o: %.c tetris.h
	$(CC) $(CFLAGS) -c $< -o $@

# 清理规则
clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
