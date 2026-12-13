COREUTILS=bin/sh bin/cat bin/echo bin/ls bin/pwd 
IO_APPS=bin/ds1302 bin/tm1650 bin/gpio bin/wifiutil bin/nc
TEST=bin/hello_world
SYS=bin/init bin/filesend

SRC=src
BINDIR=bin

$(BINDIR)/%: $(SRC)/%.c | $(BINDIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $<

coreutils: $(COREUTILS)

io_apps: $(IO_APPS)

test: $(test)

sys: $(SYS)

all: coreutils io_apps test sys

$(BINDIR):
	mkdir -p $@

.PHONY: clean

clean:
	rm -r bin
