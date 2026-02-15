CC = gcc
CFLAGS = -Iinclude -Wall
LIBS = -lssl -lcrypto

SRC = src/main.c src/net.c src/protocol.c src/utils.c
OBJ = $(patsubst src/%.c, obj/%.o, $(SRC))
EXEC = tinyspv

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -o $@ $^ $(LIBS)

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

obj:
	mkdir -p obj

clean:
	rm -rf obj $(EXEC