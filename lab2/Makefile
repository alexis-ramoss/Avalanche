# name of the program (Minix service)
PROG=lab2 

# source code files to be compiled
SRCS = lab2.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF} ${LIB_NAME_UTILS} ${LIB_NAME_TIMER}
LDADD += -llcf -L.
LDADD += -ltimer -lutils

LIB_NAME_UTILS = libutils.a                       # The name filename for the library
LIB_NAME_TIMER = libtimer.a

LIB_UTILS_SRCS = utils.c                          # The source files to include
LIB_TIMER_SRCS = timer.c

LIB_UTILS_OBJS = ${LIB_UTILS_SRCS:.c=.o}                # The rule used to convert your .c source files 
LIB_TIMER_OBJS = ${LIB_TIMER_SRCS:.c=.o}

CLEANFILES += ${LIB_NAME_UTILS} ${LIB_NAME_TIMER} ${LIB_UTILS_OBJS} ${LIB_TIMER_OBJS}      # Add the library file and object files to the files to be cleaned

all: lib_utils lib_timer                          # Instruct make run the lib compilation target before building the lab2 program
lib_utils: ${LIB_UTILS_OBJS}
	ar rcs ${LIB_NAME_UTILS} ${LIB_UTILS_OBJS}
lib_timer: ${LIB_TIMER_OBJS}
	ar rcs ${LIB_NAME_TIMER} ${LIB_TIMER_OBJS}

# ^ This MUST be a Tab character, not spaces
# Otherwise you will get a "missing separator" error!

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
