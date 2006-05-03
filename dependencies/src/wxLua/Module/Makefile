TARGET=wxLuaDLL.so
PREFIX=/usr/local
TARGET_NAME=wxLuaDLL
TARGET_BIN_DIR=$(PREFIX)/bin
TARGET_CONF_DIR=$(PREFIX)/$(TARGET_NAME)
TARGET_DATA_DIR=

COBJS=
OBJS=wxLuaDLL.o wxLuaDebugIO.o wxLuaDebugServer.o wxLuaHtmlWindow.o wxLuaInternals.o wxLuaLibrary.o wxLuaPrinting.o wxLuaSocket.o wxLuaSplitTree.o wxLuaStackTree.o
FLAGS=-Wall -g -O2 -fPIC -shared
INCDIR=-I../Library -I$(LUA)/include --include` `wx-config --cflags`
LIBS=../Library/libwx_lua-2.4.la `wx-config --libs` $(LUA)/lib/liblua.la $(LUA)/lib/liblualib.la 

CC=g++
SUBDIRS=

# NO MORE EDITING BEYOND THIS POINT ####
########################################

all: $(TARGET) FORCE
.PHONY: all

$(SUBDIRS): FORCE
	@$(MAKE) -C $@

SUBDIRS_CLEAN = $(SUBDIRS:%=%/clean)
$(SUBDIRS_CLEAN): FORCE
	$(MAKE) `basename $@` -C `dirname $@`
.PHONY: $(SUBDIRS_CLEAN)

$(TARGET): $(SUBDIRS) $(OBJS) $(COBJS)
	$(CC) $(OBJS) $(COBJS) $(FLAGS) $(INCDIR) $(LIBS) -o $@

%.o: %.cpp
	$(CC) $(FLAGS) $(INCDIR) -c $< -o $@

%.o: %.c
	$(CC) $(FLAGS) $(INCDIR) -c $< -o $@

clean: $(SUBDIRS_CLEAN) FORCE
	$(RM) $(TARGET) $(OBJS) $(COBJS)
.PHONY: clean

install: 
	install -s $(TARGET) $(TARGET_BIN_DIR)
	install -d $(TARGET_CONF_DIR)

FORCE:
.PHONY: FORCE

