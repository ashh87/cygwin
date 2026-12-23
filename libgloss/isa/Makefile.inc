## An instruction set from a description.  isa-start.S is from hls-isa, next to the
## headers of the compiler.

multilibtool_DATA += \
	%D%/isa-host.ld \
	%D%/nano.specs \
	%D%/sim.specs \
	%D%/crt0.o

# The entry and what it calls, as one object: the compiler looks for no other.
libobjs_a_SOURCES += \
	%D%/start.S \
	%D%/cstart.c
%D%/crt0.o: %D%/start.o %D%/cstart.o
	$(AM_V_GEN)$(CC) -nostdlib -r -o $@ $^

multilibtool_LIBRARIES += %D%/libsim.a
%C%_libsim_a_SOURCES = \
	%D%/host_call.c \
	%D%/host_exit.c \
	%D%/host_files.c \
	%D%/host_none.c \
	%D%/host_sbrk.c

CLEANFILES += %D%/crt0.o
