CC = gcc
CFLAGS = -O0 -fno-stack-protector -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0

demo: main.c
	$(CC) $(CFLAGS) -o demo main.c

clean:
	rm -f demo
