# Makefile for docview example (UNIX).

WXCONFIG := wx-config

WXDIR = $(shell $(WXCONFIG) --prefix)
WXLIBDIR = $(WXDIR)/lib

WXBASENAME = $(shell $(WXCONFIG) --basename)
WXLIBBASE  = $(shell $(WXCONFIG) --basename)
WXVERSION  = $(shell $(WXCONFIG) --version)
WXRELEASE  = $(shell $(WXCONFIG) --release)

CXXFLAGS = $(shell $(WXCONFIG) --cxxflags) -MMD -g  -Wall -Wunused -Wunused-parameter
# -ggdb -pthread 
LDLIBS   = $(shell $(WXCONFIG) --libs)
CXX      = $(shell $(WXCONFIG) --cxx) 

WXSTC_LIB = $(WXBASENAME)_stc-$(WXRELEASE)

WXSTEDIT_LIB = $(WXBASENAME)_stedit-$(WXRELEASE)

PROFILE = #-pg
APPEXTRALIBS = -l$(WXSTC_LIB) $(PROFILE)
APPEXTRADEFS = -I$(WXDIR)/contrib/include -I../include $(PROFILE)

LIBVERSION_CURRENT=1
LIBVERSION_REVISION=0
LIBVERSION_AGE=0

TARGET_LIBNAME = lib$(WXLIBBASE)_stedit-$(WXRELEASE)

TARGET_LIB_STATIC = $(WXLIBDIR)/$(TARGET_LIBNAME).a
TARGET_LIB_SHARED = $(WXLIBDIR)/$(TARGET_LIBNAME).so.$(LIBVERSION_CURRENT).$(LIBVERSION_REVISION).$(LIBVERSION_AGE)
TARGET_LIB_LINK1  = $(TARGET_LIBNAME).so.$(LIBVERSION_CURRENT)
TARGET_LIB_LINK2  = $(TARGET_LIBNAME).so

RM        = rm -f
AR        = ar
AROPTIONS = rcu
RANLIB    = ranlib
LN_S      = ln -s

PROGRAM = wxstedit

OBJECTS = \
    stedit.o \
    stedlgs.o \
    stedlgs_wdr.o \
    steprefs.o

DEPFILES=$(OBJECTS:.o=.d)

.cpp.o:
	$(CXX) -c $(CXXFLAGS) $(APPEXTRADEFS) -o $@ $<

all: $(TARGET_LIB_STATIC) $(TARGET_LIB_SHARED) $(PROGRAM)  

$(TARGET_LIB_STATIC) : $(OBJECTS)   
		@$(RM) $@
		$(AR) $(AROPTIONS) $@ $(OBJECTS)
		$(RANLIB) $@

$(TARGET_LIB_SHARED): $(OBJECTS)
		$(CXX) -shared -o $@ $(OBJECTS)
		cd $(WXLIBDIR) \
			&& $(RM) $(TARGET_LIB_LINK1) $(TARGET_LIB_LINK2) \
				&& $(LN_S) $(TARGET_LIB_SHARED) $(TARGET_LIB_LINK1) \
				&& $(LN_S) $(TARGET_LIB_SHARED) $(TARGET_LIB_LINK2)

# wxstedit program using shared stedit library
#$(PROGRAM): $(PROGRAM).o $(TARGET_LIB_SHARED)
#	$(CXX) $(LDFLAGS_EXE) -o $@ $(PROGRAM).o $(LDLIBS) $(APPEXTRALIBS) -l$(WXSTEDIT_LIB)

# wxstedit program using static stedit library
#$(PROGRAM): $(PROGRAM).o $(TARGET_LIB_STATIC)
#	$(CXX) $(LDFLAGS_EXE) -o $@ $(PROGRAM).o $(LDLIBS) $(APPEXTRALIBS) $(TARGET_LIB_STATIC)
 
# wxstedit program using just object files and not the stedit lib
$(PROGRAM): $(PROGRAM).o $(OBJECTS)
	$(CXX) $(LDFLAGS_EXE) -o $@ $(PROGRAM).o $(OBJECTS) $(LDLIBS) $(APPEXTRALIBS) 

clean:
	rm -f $(OBJECTS) $(DEPFILES) $(PROGRAM) $(PROGRAM).o $(PROGRAM).d core \
            $(TARGET_LIB_STATIC) \
	    $(TARGET_LIB_SHARED) \
            $(WXLIBDIR)/$(TARGET_LIB_LINK1) \
            $(WXLIBDIR)/$(TARGET_LIB_LINK2) 

-include $(DEPFILES)

