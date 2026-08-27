CC = gcc
CFLAGS = -Wall

demo: main.c
	$(CC) $(CFLAGS) -o demo main.c

clean:
	rm -f demo
