# name of the program (Minix service)
PROG=lab3

# source code files to be compiled
SRCS = kbc.c lab3.c timer.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic
CFLAGS += -DLAB3
CFLAGS += -I../lab2       # Specify directories to the compiler to search for header files
                          # This is not needed if you included them in the `libtimers.a` archive
LDADD += -llcf -L../lab2  # Tell the compiler to look in the lab2 directory for libraries
LDADD += -ltimer          # Link the library named libtimers.a
# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF}
LDADD += -llcf

DPADD += ${LIBLCF} ${LIB_NAME}              
LDADD += -llcf -L.                         
LDADD += -lkbc                        

LIB_NAME = libkbc.a                      
LIB_SRCS = kbc.c                 
LIB_OBJS = ${LIB_SRCS:.c=.o}                # The rule used to convert your .c source files in .o object files
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}       # Add the library file and object files to the files to be cleaned

all: lib                                    # Instruct make run the lib compilation target before building the lab2 program
lib: ${LIB_OBJS}                            # Define the lib compilation target, with its dependency source files
	ar rcs ${LIB_NAME} ${LIB_OBJS}          # Package the library

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>