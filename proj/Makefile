# name of the program (Minix service)
PROG=proj

# Define the directory search paths
.PATH.c: . control model view

# source code files to be compiled

SRCS = main.c main_menu.c game.c arena.c hero_view.c hero_model.c hero_control.c button_model.c button_view.c cursor_model.c cursor_view.c main_menu_ui.c serial_data.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -I include/control -I include/model -I include/view -I ../lab1 -I ../lab2 -I ../lab3 -I ../lab4 -I ../lab5 -I ../serial_port

# list of library dependencies
DPADD += ${LIBLCF} ${LIB_NAME} ../lab1/librtc.a ../lab2/libtimer.a ../lab2/libutils.a ../lab3/libkbd.a ../lab4/libmouse.a ../lab5/libgraphics_card.a ../serial_port/libserial_port.a
LDADD += -llcf -L. -L../lab1 -L../lab2 -L../lab3 -L../lab4 -L../lab5 -L../serial_port -lrtc -ltimer -lkbd -lmouse -lgraphics_card -lutils -lserial_port

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
