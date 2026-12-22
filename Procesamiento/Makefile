LIB_DIR = ../libs

CFLAGS = -g -Wall -Werror -std=c99 -pedantic -I$(LIB_DIR)

OBJS = procesar.o $(LIB_DIR)/matriz.o $(LIB_DIR)/imagen.o $(LIB_DIR)/tipografia.o $(LIB_DIR)/redNeuronal.o

all: procesar

procesar: $(OBJS)
	gcc -g $(OBJS) -o procesar -lm

procesar.o: procesar.c $(LIB_DIR)/matriz.h $(LIB_DIR)/imagen.h $(LIB_DIR)/tipografia.h $(LIB_DIR)/redNeuronal.h
	gcc $(CFLAGS) -c procesar.c -o procesar.o

$(LIB_DIR)/%.o: $(LIB_DIR)/%.c $(LIB_DIR)/%.h
	gcc $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(LIB_DIR)/*.o procesar procesar.exe

.PHONY: all clean
