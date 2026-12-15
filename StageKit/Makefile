# Build the static library using the active Xcode Command Line Tools.
CXX := xcrun clang++
FLAGS := -std=c++17 -fobjc-arc -O3 -Wall -Wextra -MMD -MP -I.build
OBJECTS := .build/src/Pipeline.o .build/Renderer.o .build/Offline.o .build/Window.o .build/Audio.o

.build/libStageKit.a: $(OBJECTS)
	xcrun libtool -static -o $@ $(OBJECTS)

# Compiled only on request. The default archive has no asset loaders.
MESH_OBJECTS := .build/modules/mesh/Geometry.o .build/modules/mesh/OBJ.o
.build/libMesh.a: $(MESH_OBJECTS)
	xcrun libtool -static -o $@ $(MESH_OBJECTS)

.build/%.o: %.cpp Makefile
	mkdir -p $(@D)
	$(CXX) $(FLAGS) -c $< -o $@

.build/%.o: %.mm Makefile
	mkdir -p $(@D)
	$(CXX) $(FLAGS) -c $< -o $@

# Embed the source so apps can run without a project checkout or an asset folder.
.build/src/Pipeline.o: .build/Shaders.inc
.build/Shaders.inc: film.metal Screen.metal Makefile
	mkdir -p $(@D)
	{ printf '%s\n' 'static constexpr char shaderSource[] = R"STAGEKIT('; \
	  cat film.metal Screen.metal; printf '%s\n' ')STAGEKIT";'; } > $@.tmp
	mv $@.tmp $@

-include $(OBJECTS:.o=.d)
-include $(MESH_OBJECTS:.o=.d)
