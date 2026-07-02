#######################################
#    Makefile for SmileNetwork		  #
#######################################

#   The general compiling commands    #

CP = cp
CC = gcc
SUDO = sudo
CCFLAGES = -c -g -O0

TARGET = SmileImageTool

TGT = tgt/*

OBJS = tgt/main.o tgt/memory.o tgt/logger.o tgt/stack.o tgt/exception.o tgt/assertion.o tgt/printer.o tgt/file.o

.PHONY : build clean

build : clean $(TARGET)

clean :
	 rm -rf $(TARGET) $(TGT)

tgt/memory.o : src/memory/memory.c src/memory/memory.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/stack.o : src/datatype/stack.c src/datatype/stack.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/exception.o : src/except/exception.c src/except/exception.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/assertion.o : src/except/assertion.c src/except/assertion.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/printer.o : src/printer/printer.c src/printer/printer.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/file.o : src/filesys/filesys.c src/filesys/filesys.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/logger.o : src/logger/logger.c src/logger/logger.h
	$(CC) $(CCFLAGES) $< -o $@

tgt/main.o : src/main.c
	$(CC) $(CCFLAGES) $< -o $@

SmileImageTool : $(OBJS)
	$(CC) $(OBJS) -g -O0 -o $@ -lz -lm