# Invoked by ./build. Compile Jolt and its adapter with identical C++ settings.
ifndef OUT
$(error Run ./build to select the Jolt version and local cache)
endif
.DELETE_ON_ERROR:
CXX := xcrun clang++
FLAGS := -std=c++17 -O2 -DNDEBUG -fvisibility=hidden -I$(SRC)
OBJECTS := $(patsubst %.cpp,$(OUT)/%.o,$(shell cat $(SRC)/files))

$(OUT)/libPhysics.a: $(OBJECTS) $(OUT)/Physics.o
	xcrun libtool -static -no_warning_for_no_symbols -o $@.tmp $^
	mv $@.tmp $@

$(OUT)/%.o: $(SRC)/Jolt/%.cpp Makefile $(SRC)/.ready
	mkdir -p $(@D)
	$(CXX) $(FLAGS) -c $< -o $@

$(OUT)/Physics.o: Physics.cpp Physics.h ../../Vector.h ../../Game.h Makefile $(SRC)/.ready
	mkdir -p $(@D)
	$(CXX) $(FLAGS) -Wall -Wextra -c $< -o $@
