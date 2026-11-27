CC = gcc

OBJ = main.o equadiff.o blabla.o choix.o eq.o

prog: $(OBJ)
	$(CC) $(OBJ) -o prog

main.o: main.c choix.h
	$(CC) -c main.c

blabla.o: blabla.c blabla.h eq.h
	$(CC) -c blabla.c

equadiff.o: equadiff.c equadiff.h
	$(CC) -c equadiff.c

choix.o: choix.c choix.h equadiff.h blabla.h
	$(CC) -c choix.c

eq.o: eq.c eq.h
	$(CC) -c eq.c

clean :
	rm -f *.o prog