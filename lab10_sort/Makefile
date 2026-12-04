CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2
OBJ = main.o common.o module1.o module2.o module3.o module4.o
TARGET = sorting

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# какие заголовки использует каждый файл
main.o: main.c common.h module1.h module4.h
common.o: common.c common.h
module1.o: module1.c module1.h common.h
module2.o: module2.c module2.h common.h
module3.o: module3.c module3.h common.h
module4.o: module4.c module1.h module2.h module3.h module4.h common.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) $(TARGET).exe data.txt report.txt

.PHONY: all run clean
