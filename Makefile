CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRCS = src/main.c src/utils.c src/storage.c src/story_events.c src/campus_modules.c src/town_modules.c
TARGET = kentingan_days

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) -lm

clean:
	rm -f $(TARGET) $(TARGET).exe kentingan_save.dat *.tmp

test: all
	python test/uat_test.py
