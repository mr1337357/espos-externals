COREUTILS=bin/sh bin/cat bin/echo bin/ls bin/pwd 
IO_APPS=bin/ds1302 bin/tm1650
TEST=bin/hello_world
SYS=bin/init

SRC=src
BINDIR=bin

$(BINDIR)/%: $(SRC)/%.c | $(BINDIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $<

coreutils: $(COREUTILS)

io_apps: $(IO_APPS)

test: $(test)

sys: $(SYS)

$(BINDIR):
	mkdir -p $@

.PHONY: clean

clean:
	rm -r bin