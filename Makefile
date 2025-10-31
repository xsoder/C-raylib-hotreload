RAYLIB = raylib-5.5_linux_amd64

CFLAGS = -Wall -I$(RAYLIB)/include
LDFLAGS = -ldl -L$(RAYLIB)/lib -lraylib -lm

all: main plug

main: main.c hotreload.c
	$(CC) $(CFLAGS) main.c hotreload.c -o main $(LDFLAGS) -Wl,-rpath,./raylib-5.5_linux_amd64/lib

plug: plug.c
	$(CC) $(CFLAGS) -fPIC -shared -o libplug.so plug.c -lm

clean:
	rm -f main libplug.so

run:
	./main
