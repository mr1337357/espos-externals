SRC=src
OBJDIR=build
OBJS=build/dirent.o build/env.o build/fcntl.o build/lib.o build/stdio.o build/string.o build/unistd.o build/gpio.o build/stdlib.o build/i2c.o build/time.o build/select.o build/wifi.o
libc.a: $(OBJS)
	$(AR) rcs libc.a $^

$(OBJDIR)/%.o: $(SRC)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -fPIE -nostdlib -static -static-libgcc -lgcc -ffunction-sections -Iinc -c -o $@ $<

$(OBJDIR):
	mkdir -p $@

.PHONY: clean

clean:
	rm build/*.o *.a

dummy.o:
	$(CC) -x c -c /dev/null -o dummy.o
