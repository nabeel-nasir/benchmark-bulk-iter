CC = gcc
CFLAGS = -O2 -Wall -Wextra
TARGETS = gen_input_file bulk_process iter_process

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS)

.PHONY: all clean
