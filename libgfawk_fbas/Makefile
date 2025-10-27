include ../Makefile.def
include ../Makefile.conf
CFLAGS = -I. -I.. -I../libfawk $(CFLAGS_CFG) $(CFLAGS_FAWK)
LDFLAGS = $(LDFLAGS_CFG) $(LDFLAGS_FAWK)
SONAME = libfawk_fbas

OBJ_BAS = fbas.y.tab.o fbaslex.o

all: libfawk_fbas.a libfawk_fbas.so.$(VER)

libfawk_fbas.so.$(VER): $(OBJ_FAWK)
	$(CC) -o libfawk_fbas.so.$(VER) -shared $(SOFLAGS) $(OBJ_FAWK)

libfawk_fbas.a: $(OBJ_BAS)
	ar rvu libfawk_fbas.a  $(OBJ_BAS)

### These depend on POSIX shell, gcc and byacc -- but they don't have ###
### to be run on user's system, only on libfawk developer's system    ###
fbas.y.tab.c fbas.y.tab.h: fbas.y
	@echo "byacc bas.y ..."
	@byaccic -fc -fw 500 -se FAWK_API -o fbas.y.tab.c -H fbas.y.tab.h -v fbas.y.output -p fbas_ fbas.y || echo "*** WARNING: byacc not installed, if you make grammar file changes, they are ignored. ***"
	touch fbas.y.tab.c fbas.y.tab.h

dep:
	for o in $(OBJ_BAS); do gcc -MT $$o -MM $${o%%.o}.c  $(CFLAGS); done > Makefile.dep

### back to portable ###

include Makefile.dep

install_: all
	$(MKDIR) $(LIBDIR) $(INCDIR)/libfawk
	$(CP_) `pwd`/parser_fbas.h             $(INCDIR)/libfawk/parser_fbas.h
	$(CP_) `pwd`/libfawk_fbas.a            $(LIBDIR)/libfawk_fbas.a
	$(CP_) `pwd`/libfawk_fbas.so.$(VER)    $(LIBDIR)/libfawk_fbas.so.$(VER)

uninstall:
	$(RM) $(INCDIR)/libfawk/parser_fbas.h \
	 $(LIBDIR)/libfawk_fbas.a $(LIBDIR)/libfawk_fbas.so.$(VER)

install:
	make install_ "CP_=$(CP)"

linstall:
	make install_ "CP_=$(LNS)"

clean:
	$(RM) $(OBJ_BAS) libfawk_fbas.a libfawk_fbas.so.$(VER)

sloc:
	sloccount --autogen .
