CC= gcc
CFLAGS= -std=c11 -Wall -Wextra -Werror 
LDFLAGS= -g -O0
LEAKS_FLAG= 
# -fsanitize=address
# -fsanitize=leak
# -fsanitize=undefined
# -fsanitize=unreachable

### all ################################################
.PHONY: all run format clean cat_h test rebuild cppcheck review valgrind

all: cat_h

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@ $(LEAKS_FLAG) $(LDFLAGS) 
##############
DIR_COM = ../common
SRC_COM = $(DIR_COM)/common.c $(DIR_COM)/arr_str.c
OBJ_COM = $(SRC_COM:.c=.o)


##############
SRC_CAT = cat_args.c
OBJ_CAT = $(SRC_CAT:.c=.o)
TARGET_CAT = cat_h

cat_h: $(OBJ_CAT) $(OBJ_COM)
	$(CC) $^ -o $@ $(LEAKS_FLAG) $(LDFLAGS) 

###############
format: 
# 	clang-format -i *.c *.h  $(DIR_COM)/*.c $(DIR_COM)/*.h ../grep/*.c ../grep/*.h
	cp ../../format/.clang-format .
	cp ../../format/.clang-format ../common/.clang-format
	cp ../../format/.clang-format ../grep/.clang-format
	clang-format -i *.c *.h  $(DIR_COM)/*.c $(DIR_COM)/*.h ../grep/*.c ../grep/*.h
#  	rm ../grep/.clang-format ../common/.clang-format .clang-format

clean:
	@rm *.o $(TARGET_CAT) $(DIR_COM)/*.o *.txt mytest ../grep/.clang-format ../common/.clang-format .clang-format

test: all
	./test.sh cat_h ./$(TARGET_CAT)

valgrind:
	./test.sh cat_h ./$(TARGET_CAT) valgrind 2>log.txt

rebuild: clean all

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(SRC_COM) $(SRC_CAT)
