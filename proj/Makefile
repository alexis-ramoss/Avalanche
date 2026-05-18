# name of the program (Minix service)
PROG=proj

# Define the output build directory
OBJDIR = build/

# source code files to be compiled
SRCS = src/main.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -I include

# list of library dependencies
DPADD += ${LIBLCF} ${LIB_NAME}
LDADD += -llcf -L.

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
