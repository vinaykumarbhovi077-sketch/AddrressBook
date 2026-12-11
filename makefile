OBJ := $(patsubst %.c, %.o, $(wildcard *.c))
vinay:$(OBJ)
	gcc -o $@ $^
clean:
	rm *.exe *.o