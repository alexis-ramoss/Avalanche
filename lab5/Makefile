# name of the program (Minix service)
PROG=lab5

# source code files to be compiled
SRCS = video.c lab5.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic
CFLAGS += -I../lab3       # Specify directories to the compiler to search for header files
                          # This is not needed if you included them in the `libtimers.a` archive
LDADD += -llcf -L../lab3  # Tell the compiler to look in the lab2 directory for libraries
LDADD += -lkbc

DPADD += ${LIBLCF} ${LIB_NAME}              
LDADD += -llcf -L.                         
LDADD += -lvideo                        

LIB_NAME = libvideo.a                      
LIB_SRCS = video.c                 
LIB_OBJS = ${LIB_SRCS:.c=.o}                # The rule used to convert your .c source files in .o object files
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}       # Add the library file and object files to the files to be cleaned

all: lib                                    # Instruct make run the lib compilation target before building the lab2 program
lib: ${LIB_OBJS}                            # Define the lib compilation target, with its dependency source files
	ar rcs ${LIB_NAME} ${LIB_OBJS}          # Package the library

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>