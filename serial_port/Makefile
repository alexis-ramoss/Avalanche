# Makefile for the serial_port library

# Name of the library to be created
LIB = libserial_port.a

# C source files for the library
SRCS = serial_port.c

# Object files to be generated from source files
OBJS = $(SRCS:.c=.o)

# Include directory for LCOM headers.
# This path is relative to this Makefile's location.
LCOM_INC_DIR = ../.minix-src/include

# Compiler and its flags
CC = lcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -D__LCOM__ -I$(LCOM_INC_DIR)

# Archiver program
AR = ar

# Default target
.PHONY: all
all: $(LIB)

# Rule to create the static library from object files
$(LIB): $(OBJS)
	$(AR) rcs $@ $^

# Rule to compile C source files into object files
%.o: %.c serial_port.h
	$(CC) $(CFLAGS) -c $< -o $@

# Target to clean up generated files
.PHONY: clean
clean:
	rm -f $(OBJS) $(LIB)

# Target to re-build the library from scratch
.PHONY: re
re: clean all