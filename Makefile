CXX = g++
CXXFLAGS = -Wshadow -Winit-self -Wredundant-decls -Wcast-align -Wundef -Wfloat-equal -Winline -Wunreachable-code -Wmissing-declarations -Wmissing-include-dirs -Wswitch-enum -Wswitch-default -Weffc++ -Wmain -Wextra -Wall -g -pipe -fexceptions -Wcast-qual -Wconversion -Wctor-dtor-privacy -Wempty-body -Wformat-security -Wformat=2 -Wignored-qualifiers -Wlogical-op -Wno-missing-field-initializers -Wnon-virtual-dtor -Woverloaded-virtual -Wpointer-arith -Wsign-promo -Wstack-usage=8192 -Wstrict-aliasing -Wstrict-null-sentinel -Wtype-limits -Wwrite-strings -Werror=vla -D_DEBUG -D_EJUDGE_CLIENT_SIDE -Iinclude -DDEBUG

all: akinator

akinator: obj/akinator.o obj/main.o obj/stack.o obj/verify.o obj/tree.o
	$(CXX) $(CXXFLAGS) $^ -o akinator

obj/%.o: src/%.cpp
	mkdir -p obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

obj/stack.o: include/stack.h include/config.h include/colors.h
obj/verify.o: include/verify.h include/config.h include/tree.h
obj/akinator.o: include/akinator.h include/stack.h include/verify.h include/tree.h include/config.h
obj/tree.o: include/tree.h include/verify.h
obj/main.o:	include/verify.h include/tree.h include/akinator.h

clear:
	rm -f akinator
	rm -rf obj
