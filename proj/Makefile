# name of the program (Minix service)
PROG=proj

# source code files to be compiled
SRCS = main.c main_menu.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -I include

# list of library dependencies
DPADD += ${LIBLCF} ${LIB_NAME} ../lab1/librtc.a ../lab2/libtimer.a ../lab2/libutils.a ../lab3/libkbd.a ../lab4/libmouse.a ../lab5/libgraphics_card.a
LDADD += -llcf -L. -L../lab1 -L../lab2 -L../lab3 -L../lab4 -L../lab5 -lrtc -ltimer -lkbd -lmouse -lgraphics_card -lutils

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
