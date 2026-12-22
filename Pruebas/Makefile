LIB_DIR = ../libs

CFLAGS = -g -Wall -Werror -std=c99 -pedantic -I$(LIB_DIR)

all: gradiente

# gradiente.c incluye redNeuronal.c, asi que solo se enlaza matriz.o.
gradiente: gradiente.c $(LIB_DIR)/matriz.o $(LIB_DIR)/redNeuronal.c $(LIB_DIR)/redNeuronal.h
	gcc $(CFLAGS) gradiente.c $(LIB_DIR)/matriz.o -o gradiente -lm

$(LIB_DIR)/%.o: $(LIB_DIR)/%.c $(LIB_DIR)/%.h
	gcc $(CFLAGS) -c $< -o $@

test: gradiente
	./gradiente

clean:
	rm -f $(LIB_DIR)/*.o gradiente gradiente.exe

.PHONY: all test clean
