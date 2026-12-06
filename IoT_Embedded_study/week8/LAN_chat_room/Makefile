.PHONY : clean

CC := gcc 
INCLUDE_DIR := -I .

OBJ := server.o

TARGET := server

$(TARGET):$(OBJ)
    gcc $^ -o $@ 

$(OBJ) : %.o : %.c
    $(CC) -c $< -o $@

clean:
    rm -rf *.o server
