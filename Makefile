TARGET   := ffd
SRCDIR   := src
BUILDDIR := build

CC         ?= cc
CFLAGS     ?= -O2 -g
PKG_CONFIG ?= pkg-config

RAYLIB_CFLAGS := $(shell $(PKG_CONFIG) --cflags raylib 2>/dev/null)
RAYLIB_LIBS   := $(shell $(PKG_CONFIG) --libs   raylib 2>/dev/null || echo -lraylib)

# Required — not user-overridable.
override CFLAGS += -std=gnu23 -Wall -Wextra -Wpedantic -MMD -MP $(RAYLIB_CFLAGS)
LDLIBS += $(RAYLIB_LIBS) -lm

SRCS := $(wildcard $(SRCDIR)/*.c)
OBJS := $(SRCS:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILDDIR):
	mkdir -p $@

clean:
	$(RM) -r $(BUILDDIR) $(TARGET)

-include $(DEPS)
