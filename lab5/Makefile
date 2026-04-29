# name of the program (Minix service)
PROG=lab5

# source code files to be compiled
SRCS = lab5.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -DLAB5 -I../lab3 -I../lab2

# list of library dependencies
DPADD += ${LIBLCF} ${LIB_NAME} ../lab3/libkbd.a ../lab2/libutils.a
LDADD += -llcf -L. -L../lab3 -L../lab2 -lgraphics_card -lkbd -lutils

LIB_NAME = libgraphics_card.a                       # The name filename for your library
LIB_SRCS = graphics_card.c                          # The source files to include
LIB_OBJS = ${LIB_SRCS:.c=.o}                # The rule used to convert your .c source files in .o object files
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}       # Add the library file and object files to the files to be cleaned

all: lib                                    # Instruct make run the lib compilation target before building the lab3 program
lib: ${LIB_OBJS}                            # Define the lib compilation target, with its dependency source files
	ar rcs ${LIB_NAME} ${LIB_OBJS}
# ^ This MUST be a Tab character, not spaces
# Otherwise you will get a "missing separator" error!

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>