include ../Makefile.def
include ../Makefile.conf
CFLAGS = -I. -I.. -I../libfawk $(CFLAGS_CFG) $(CFLAGS_FAWK)
LDFLAGS = $(LDFLAGS_CFG) $(LDFLAGS_FAWK)
SONAME = libfawk_fpas

OBJ_PAS = fpas.y.tab.o fpaslex.o

all: libfawk_fpas.a libfawk_fpas.so.$(VER)

libfawk_fpas.so.$(VER): $(OBJ_PAS)
	$(CC) -o libfawk_fpas.so.$(VER) -shared $(SOFLAGS) $(OBJ_PAS)

libfawk_fpas.a: $(OBJ_PAS)
	ar rvu libfawk_fpas.a  $(OBJ_PAS)

### These depend on POSIX shell, gcc and byacc -- but they don't have ###
### to be run on user's system, only on libfawk developer's system    ###
fpas.y.tab.c fpas.y.tab.h: fpas.y
	@echo "byacc pas.y ..."
	@byaccic -fc -fw 500 -se FAWK_API -o fpas.y.tab.c -H fpas.y.tab.h -v fpas.y.output -p fpas_ fpas.y || echo "*** WARNING: byacc not installed, if you make grammar file changes, they are ignored. ***"
	touch fpas.y.tab.c fpas.y.tab.h

dep:
	for o in $(OBJ_PAS); do gcc -MT $$o -MM $${o%%.o}.c  $(CFLAGS); done > Makefile.dep

### back to portable ###

include Makefile.dep

install_: all
	$(MKDIR) $(LIBDIR) $(INCDIR)/libfawk
	$(CP_) `pwd`/parser_fpas.h             $(INCDIR)/libfawk/parser_fpas.h
	$(CP_) `pwd`/libfawk_fpas.a            $(LIBDIR)/libfawk_fpas.a
	$(CP_) `pwd`/libfawk_fpas.so.$(VER)    $(LIBDIR)/libfawk_fpas.so.$(VER)

uninstall:
	$(RM) $(INCDIR)/libfawk/parser_fpas.h \
	 $(LIBDIR)/libfawk_fpas.a $(LIBDIR)/libfawk_fpas.so.$(VER)

install:
	make install_ "CP_=$(CP)"

linstall:
	make install_ "CP_=$(LNS)"

clean:
	$(RM) $(OBJ_PAS) libfawk_fpas.a libfawk_fpas.so.$(VER)

sloc:
	sloccount --autogen .
