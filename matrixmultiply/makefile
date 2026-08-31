# Find where this makefile exists
MKFILE_PATH := $(realpath $(lastword $(MAKEFILE_LIST)))
MKFILE_DIR  := $(shell dirname $(MKFILE_PATH))
bench       := $(shell basename $(MKFILE_DIR))

.PHONY: all clean inform distclean trace

all: $(bench) $(bench).dump $(bench).readelf
	@echo "To display the make variables run:"
	@echo "    $$ make inform"
	@echo "For notes on how to run a benchmark run:"
	@echo "    $$ make help"
#
# config.mk determines the architecture parameters
#   The expected location of this file is when run from this
#   repository is:
#
#       ${CWD}/../../config.mk
#
#   When run as part of an evaluation, the location of this file is
#   expected to be:
#
#       ${CWD}/../../../config.mk
#
#
_M := $(MKFILE_DIR)
# -include $(_M)/../../../../config.mk
# -include $(_M)/../../../config.mk
# -include $(_M)/../../config.mk
# -include $(_M)/../config.mk
# -include $(_M)/config.mk
-include /data/Documents/Coding/research/openmp-port/bench.git/config.mk

# Modern warnings break MRTC
CFLAGS+=-Wno-implicit-int
CFLAGS+=-Wno-old-style-definition
CFLAGS+=-Wno-implicit-function-declaration

LOADER_OPTS=-device loader,addr=$(THREAD_MEM),data=$(THREADS),data-len=4
objects=$(patsubst %.c,%.o,$(wildcard *.c))

$(objects): %.o : %.c
	$(CC) $(CFLAGS) -O0 -g3 -ggdb -c $< -o $@

$(bench): $(objects)
	$(LD) $(LDFLAGS) $^ -o $@ -lskot -lriscv

$(bench).dump: $(bench)
	$(OBJDUMP) -Mno-aliases -r -D $^ > $@

$(bench).readelf: $(bench)
	$(READELF) -a $^ > $@

$(bench).trace $(bench).acts: $(bench)
	$(QEMU) $(QEMU_CACHE_OPTS) -kernel $^ $(LOADER_OPTS) -D $@ \
	| grep -E 'Activations|Switches' | tee $(bench).acts

debug: all
	@echo "To connect:"
	@echo "   $(GDB) -tui $(bench)"
	$(QEMU) $(QEMU_DEBUG_OPTS) -kernel $(bench) $(LOADER_OPTS)

debug.trace: all
	@echo "To connect:"
	@echo "   $(GDB) -tui $(bench)"
	$(QEMU) $(QEMU_CACHE_OPTS) $(QEMU_DEBUG_OPTS) -kernel $(bench) $(LOADER_OPTS) -D $@

run: all
	$(QEMU) $(QEMU_RUN_OPTS) -kernel $(bench) $(LOADER_OPTS)

trace: $(bench).trace

clean:
	rm -rf *.o cache.log $(bench).dump $(bench).readelf \
	    $(bench).trace $(bench).acts $(bench)

define help_message =
To run the benchmark:
    $$ make run

To run the benchmark, starting in a paused state, waiting for remote
gdb connection run:
    $$ make debug

The default number of threads is $(THREADS), this can be modified
using the $$(THREADS) variable, which can be set on the command line.

For example, to run with 3 threads (in total), run:
    $$ THREADS=3 make run

Or to debug:
    $$ THREADS=3 make debug

To get the instruction counts, cache accesses, and scheduler
activations run:

    $$ make trace
    # $(bench).trace Contains the instruction and cache accesses
    # $(bench).acts  Contains the scheduler activations and context switches
endef
help:; @ $(info $(help_message)):
