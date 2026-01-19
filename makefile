EXE	:= $(shell basename $$PWD)

CXX := $(HOME)/local/gcc-13.2.0/bin/g++

CXXFLAGS =             \
    -std=c++20         \
    -O0                \
    -D_GLIBCXX_DEBUG   \
    -g                 \
    -ggdb              \
    -W                 \
    -Wall              \
    -Werror            \
    -Wextra            \
    -Wno-uninitialized \
    -Wunused           \
    -fsanitize=address \

.PHONY: clean all run

all: run

$(EXE):

run: $(EXE)
	LD_LIBRARY_PATH=$(HOME)/local/gcc-13.2.0/lib64 ./$(EXE)
	
clean:
	-rm -f $(EXE)



