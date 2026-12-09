CROSS_COMPILE ?=          #stays empty if not defined
CC=$(CROSS_COMPILE)gcc    # CC = gcc if CROSS_COMPILE not defined

writer: writer.o
	$(CC) writer.o -o writer

writer.o : writer.c 
	$(CC) -c writer.c -o writer.o 

.PHONY: clean

clean:
	rm -f writer writer.o


