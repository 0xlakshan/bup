# Makefile for bup (backup utility)

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
LDFLAGS =
TARGET = bup
SRC = src/main.c

# Installation paths
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
MANDIR = $(PREFIX)/share/man/man1

# Default target
all: $(TARGET)

# Build the binary
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(SRC)

# Install the binary and man page
install: all
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(TARGET) $(DESTDIR)$(BINDIR)
	install -d $(DESTDIR)$(MANDIR)
	install -m 644 bup.1 $(DESTDIR)$(MANDIR)
	@echo "bup has been installed to $(DESTDIR)$(BINDIR)/bup"
	@echo "Man page installed to $(DESTDIR)$(MANDIR)/bup.1"
	@echo "Run 'man bup' for help."

# Uninstall
uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)
	rm -f $(DESTDIR)$(MANDIR)/bup.1
	@echo "bup uninstalled from $(DESTDIR)$(BINDIR) and man page removed."

# Clean build files
clean:
	rm -f $(TARGET)

# Phony targets
.PHONY: all install uninstall clean
