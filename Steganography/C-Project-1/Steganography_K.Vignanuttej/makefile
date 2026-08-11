CC = gcc
SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)

addressbook : $(OBJ)
	$(CC) $(OBJ) -o stegano
%.o : %.c
	$(CC) -c $< -o $@
clean :
	rm -f *.o stegano
