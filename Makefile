CXX = x86_64-w64-mingw32-g++
CXXFLAGS = -Wall -O2 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN
LDFLAGS = -shared -static-libgcc -static-libstdc++ -Wl,--kill-at
LIBS = -lole32 -loleaut32 -luuid -ladvapi32

TARGET = apl-ime.dll
DEF = apl-ime.def

SRCDIR = src
SOURCES = $(SRCDIR)/dllmain.cpp \
          $(SRCDIR)/globals.cpp \
          $(SRCDIR)/tip.cpp \
          $(SRCDIR)/register.cpp \
          $(SRCDIR)/keymap.cpp

OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS) $(DEF)
	$(CXX) $(LDFLAGS) -o $@ $(OBJECTS) $(DEF) $(LIBS)

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(SRCDIR)/*.o $(TARGET)

.PHONY: all clean
