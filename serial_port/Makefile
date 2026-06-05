# source code files to be compiled
SRCS = serial_port.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -I../lab2

# list of library dependencies
DPADD += ${LIBLCF} ${LIB_NAME} ../lab2/libutils.a
LDADD += -llcf -L. -L../lab2 -lserial_port -lutils

LIB_NAME = libserial_port.a                       # The name filename for your library
LIB_SRCS = serial_port.c                          # The source files to include
LIB_OBJS = ${LIB_SRCS:.c=.o}                # The rule used to convert your .c source files in .o object files
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}       # Add the library file and object files to the files to be cleaned

all: lib                                    # Instruct make run the lib compilation target before building the lab3 program
lib: ${LIB_OBJS} # Define the lib compilation target, with its dependency source files
	ar rcs ${LIB_NAME} ${LIB_OBJS}
# Otherwise you will get a "missing separator" error!