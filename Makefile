TARGET   := aw3dc
SRCDIR   := src
BUILDDIR := build

CXX        ?= c++
CXXFLAGS   ?= -O2 -g
PKG_CONFIG ?= pkg-config

RAYLIB_CFLAGS := $(shell $(PKG_CONFIG) --cflags raylib 2>/dev/null)
RAYLIB_LIBS   := $(shell $(PKG_CONFIG) --libs   raylib 2>/dev/null || echo -lraylib)

# Required — not user-overridable.
override CXXFLAGS += -std=c++20 -Wall -Wextra -Wpedantic -MMD -MP $(RAYLIB_CFLAGS)
LDLIBS += $(RAYLIB_LIBS) -lm

SRCS := $(wildcard $(SRCDIR)/*.cpp)
OBJS := $(SRCS:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILDDIR):
	mkdir -p $@

clean:
	$(RM) -r $(BUILDDIR) $(TARGET)

-include $(DEPS)
