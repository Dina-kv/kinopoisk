TARGET	=	kinopoisk
CC	=	gcc
CFLAGS	=	-Wall -g
OBJS	=	main.o movie.o
all:	$(TARGET)
$(TARGET):	$(OBJS)
	$(CC)	$(CFLAGS)	-o	$(TARGET)	$(OBJS)
main.o:	main.c movie.h
	$(CC) $(CFLAGS)	-c main.c
movie.o:	movie.c	movie.h
	$(CC)	$(CFLAGS)	-c movie.c
clean:	rm	-f	$(OBJS)	$(TARGET)
