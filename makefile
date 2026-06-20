CC = gcc
CFLAGS = -Wall -Wextra -std=c99


OBJ = c2html.o lexer.o


SurcToHTML: $(OBJ)
	$(CC) $(CFLAGS) -o SurcToHTML $(OBJ)


c2html.o: c2html.c lexer.h
	$(CC) $(CFLAGS) -c c2html.c

lexer.o: lexer.c lexer.h
	$(CC) $(CFLAGS) -c lexer.c


clean:
	rm -f SurcToHTML *.o
