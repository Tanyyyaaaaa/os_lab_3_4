CC = gcc
CFLAGS = -Wall -Wextra

LIB_EXT = so
LIB_PREFIX = lib
LDFLAGS = -shared -fPIC
EXE_EXT = 
stat_link_LIBS = -L. -l1 -lm -Wl,-rpath,.
din_load_LIBS = -ldl

all: lib1.so lib2.so stat_link din_load

lib1.so: lib1.c lib1.h
	$(CC) $(CFLAGS) $(LDFLAGS) lib1.c -lm -o lib1.so

lib2.so: lib2.c lib2.h
	$(CC) $(CFLAGS) $(LDFLAGS) lib2.c -lm -o lib2.so

stat_link: stat_link.c lib1.so
	$(CC) $(CFLAGS) stat_link.c -L. -l1 -lm -Wl,-rpath,. -o stat_link

din_load: din_load.c lib1.so lib2.so
	$(CC) $(CFLAGS) din_load.c -ldl -o din_load

clean:
	rm -f *.so stat_link din_load *.o

test: all
	@echo "=== Тест программы 1 ==="
	@echo -e "1 0 3.14 0.01\n2 5 3 8 1 9\nexit" | ./stat_link
	@echo ""
	@echo "=== Тест программы 2 ==="
	@echo -e "1 0 3.14 0.01\n0\n1 0 3.14 0.01\n2 5 3 8 1 9\nexit" | ./din_load

.PHONY: all clean test