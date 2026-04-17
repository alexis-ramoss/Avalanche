# name of the program (Minix service)
PROG=lab4

# source code files to be compiled
SRCS = lab4.c

# additional compilation flags
CFLAGS += -pedantic
CFLAGS += -DLAB4
CFLAGS += -I../lab3
CFLAGS += -I../lab2

# list of library dependencies
DPADD += ${LIBLCF} ${LIB_NAME}
DPADD += ../lab3/liblab3.a
DPADD += ../lab2/libtimer.a
LDADD += -llcf -L.
LDADD += -L../lab3 -llab3
LDADD += -L../lab2 -ltimer

LIB_NAME = libmouse.a
LIB_SRCS = mouse.c
LIB_OBJS = ${LIB_SRCS:.c=.o}
CLEANFILES += ${LIB_NAME} ${LIB_OBJS}

all: lib
lib: ${LIB_OBJS}
	ar rcs ${LIB_NAME} ${LIB_OBJS}

.include <minix.lcom.mk>