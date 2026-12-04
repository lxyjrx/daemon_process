CC = gcc
CFLAGS = -Wall
CPPFLAGS = -I./

TARGET = mydaemon
SRCS = main.c daemon.c
OBJS := $(SRCS:%.c=%.o)

.PHONY = clean all

all:$(TARGET)

$(TARGET):$(OBJS)
	$(CC) -o $@ $^

$(OBJS):%.o:%.c
	$(CC) -o $@ -c $< $(CFLAGS) $(CPPFLAGS)

clean:
	$(RM) $(OBJS) $(TARGET)
