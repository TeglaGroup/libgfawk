include ../Makefile.def
include ../Makefile.conf
CFLAGS = -I. -I.. -I../libfawk $(CFLAGS_CFG) $(CFLAGS_FAWK)
LDFLAGS = $(LDFLAGS_CFG) $(LDFLAGS_FAWK)
SONAME = libfawk_fawk

OBJ_FAWK = fawk.y.tab.o fawklex.o

all: libfawk_fawk.a libfawk_fawk.so.$(VER)

libfawk_fawk.so.$(VER): $(OBJ_FAWK)
	$(CC) -o libfawk_fawk.so.$(VER) -shared $(SOFLAGS) $(OBJ_FAWK)

libfawk_fawk.a: $(OBJ_FAWK)
	ar rvu libfawk_fawk.a  $(OBJ_FAWK)

### These depend on POSIX shell, gcc and byaccic -- but they don't have ###
### to be run on user's system, only on libfawk developer's system      ###
fawk.y.tab.c fawk.y.tab.h: fawk.y
	@echo "byaccic fawk.y ..."
	@byaccic -fc -fw 500 -se FAWK_API -o fawk.y.tab.c -H fawk.y.tab.h -v fawk.y.output -p fawk_ fawk.y || echo "*** WARNING: byacc not installed, if you make grammar file changes, they are ignored. ***"
	touch fawk.y.tab.c fawk.y.tab.h


dep:
	for o in $(OBJ_FAWK); do gcc -MT $$o -MM $${o%%.o}.c  $(CFLAGS); done > Makefile.dep

### back to portable ###

include Makefile.dep

install_: all
	$(MKDIR) $(LIBDIR) $(INCDIR)/libfawk
	$(CP_) `pwd`/parser_fawk.h             $(INCDIR)/libfawk/parser_fawk.h
	$(CP_) `pwd`/libfawk_fawk.a            $(LIBDIR)/libfawk_fawk.a
	$(CP_) `pwd`/libfawk_fawk.so.$(VER)    $(LIBDIR)/libfawk_fawk.so.$(VER)

uninstall:
	$(RM) $(INCDIR)/libfawk/parser_fawk.h \
	 $(LIBDIR)/libfawk_fawk.a $(LIBDIR)/libfawk_fawk.so.$(VER)

install:
	make install_ "CP_=$(CP)"

linstall:
	make install_ "CP_=$(LNS)"

clean:
	$(RM) $(OBJ_FAWK) libfawk_fawk.a libfawk_fawk.so.$(VER)

sloc:
	sloccount --autogen .
