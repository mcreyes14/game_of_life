# Files
EXEC := main
SRC := $(wildcard *.cpp)
OBJ := $(patsubst %.cpp,%.o,$(SRC))
# Options
CC		:= g++
CFLAGS	:= -O3
LDFLAGS := -LC:/msys64/mingw64/lib
LDLIBS	:= -lm
# RULES
$(EXEC) : $(OBJ)
	$(CC) $(LDFLAGS) $(LDLIBS) -o $@ $^
%.o: %.cpp
	$(CC) $(CFLAGS) -c -std=c++11 $<
main.o writePBM.o func.o: func.h
# Useful phony targets
.PHONY: clobber clean neat echo
clobber: clean
	$(RM) $(EXEC)
clean: neat
	$(RM) $(OBJ)
neat:
	$(RM) *~ .*~
echo:
	@echo $(OBJ)