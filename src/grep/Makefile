CC= gcc
CFLAGS= -std=c11 -Werror -Wextra -Wall 
LDFLAGS= #-g -O0
LEAKS_FLAG= 
# -fsanitize=address
# -fsanitize=leak
# -fsanitize=undefined
# -fsanitize=unreachable

### all ###############################################
.PHONY: all run format clean grep_h test rebuild cppcheck review valgrind

all: grep_h

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@  $(LDFLAGS) $(LEAKS_FLAG)
##############
DIR_COM = ../common
SRC_COM = $(DIR_COM)/common.c $(DIR_COM)/arr_str.c
OBJ_COM = $(SRC_COM:.c=.o)

###############
SRC_GREP = grep_args.c
OBJ_GREP = $(SRC_GREP:.c=.o)
TARGET_GREP = grep_h

grep_h: $(OBJ_GREP) $(OBJ_COM)
	$(CC) $^ -o $@ $(LDFLAGS) $(LEAKS_FLAG)

###############
format: 
	clang-format -i  $(DIR_COM)/*.c $(DIR_COM)/*.h *.c *.h ../cat/*.c ../cat/*.h

clean:
	@rm  *.o $(TARGET_GREP) $(DIR_COM)/*.o *.txt 

test:
	./test.sh grep_h ./$(TARGET_GREP)

valgrind:
	./test.sh grep_h ./$(TARGET_GREP) valgrind 2>log.txt


rebuild: clean all

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(SRC_COM) $(SRC_GREP)

