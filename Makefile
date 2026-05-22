all: tarsau

tarsau: src/main.o src/archive.o src/extract.o src/utils.o
	gcc -Wall -Wextra -Iinclude src/main.o src/archive.o src/extract.o src/utils.o -o tarsau

src/main.o: src/main.c
	gcc -Wall -Wextra -Iinclude -c src/main.c -o src/main.o

src/archive.o: src/archive.c
	gcc -Wall -Wextra -Iinclude -c src/archive.c -o src/archive.o

src/extract.o: src/extract.c
	gcc -Wall -Wextra -Iinclude -c src/extract.c -o src/extract.o

src/utils.o: src/utils.c
	gcc -Wall -Wextra -Iinclude -c src/utils.c -o src/utils.o

clean:
	rm -f src/main.o src/archive.o src/extract.o src/utils.o tarsau