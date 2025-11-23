program: main.o protocols.o mem_dump.o parsers.o
	gcc main.o protocols.o mem_dump.o parsers.o -o prog.exe


main.o: main.c protocols.h mem_dump.h
	gcc -c main.c -o main.o

protocols.o: protocols.c protocols.h
	gcc -c protocols.c -o protocols.o

mem_dump.o: mem_dump.c mem_dump.h
	gcc -c mem_dump.c -o mem_dump.o

parsers.o: parsers.h parsers.c protocols.h util.h
	gcc -c parsers.c -o parsers.o

clean:
	rm -f prog.exe *.o
