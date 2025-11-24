CC = gcc
TARGET = server client
SOURCES = server.c crud.c client.c
LDFLAGS=-pthread 

server:
	$(CC) -o $(word 1, $(TARGET)) $(LDFLAGS) $(word 1, $(SOURCES)) $(word 2, $(SOURCES)) 

client:
	$(CC) -o $(word 2, $(TARGET)) $(word 3, $(SOURCES))