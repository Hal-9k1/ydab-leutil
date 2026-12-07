MAKEFLAGS += --no-builtin-rules --no-builtin-variables

CXX :=
LD :=
NM :=
OBJCOPY :=

include Makefile.localconfig

ifndef CXX
  CXX := g++
endif
ifndef LD
  LD := $(CXX:g++=ld)
endif
ifndef NM
  NM := $(CXX:g++=nm)
endif
ifndef OBJCOPY
  OBJCOPY := $(CXX:g++=objcopy)
endif

ifdef DEBUG
  debug_defs := DEBUG _DEBUG
  debug_cxx_flags := -O0 -ggdb3 -fno-inline
else
  debug_defs := NDEBUG
  debug_cxx_flags := -O3 -s
endif

ifndef NOWARN
  warnings := -Wall -Wextra -Werror
endif

# Equality function
eq = $(and $(findstring $(1),$(2)),$(findstring $(2),$(1)))


# Resource files
# Also add built resources manually and remove their sources
res := $(filter-out %.hpp %.o,$(wildcard res/*))
# Resource headers (needed for generate_dep.sh)
resh := $(addsuffix .hpp,$(res))
# Source files
src := $(wildcard *.cpp)
# Source headers (needed for generate_dep.sh)
hdr := $(wildcard *.hpp)
# Source dependencies
dep := $(src:.cpp=.d)
# Source objects
obj := $(src:.cpp=.o)
# Preprocessor definitions
defs := $(debug_defs)
# Compiler/preprocessor flags
CXXFLAGS := $(warnings) $(debug_cxx_flags) $(addprefix -D,$(defs)) -std=c++17 \
  $(shell pkg-config --cflags gtk4)
# Linker flags
LDFLAGS :=
LDLIBS := $(shell pkg-config --libs gtk4)

.PHONY: all clean test
all: leutil

# Build missing dependencies (existing ones can remake themselves)
$(filter-out $(wildcard *.d),$(dep)): %.d: %.cpp
	./generate_dep.sh "$(CXX)" "$(<:.cpp=)"
	
# Build executables
leutil: $(obj)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ $(wildcard res/*.o) $(LDLIBS) -o $@

# Build source objects
$(obj): %.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $< -I.

# Build resource headers as needed by deps
# Note binary_FILE_size is meaningless with position independent linking
resh_template := $\
	\#ifndef FILE_HPP\n$\
	\#define FILE_HPP\n$\
  extern char *_binary_FILE_start;\n$\
	extern char *_binary_FILE_end;\n$\
	const char *pResourceFile_FILE = reinterpret_cast<const char *>(&_binary_FILE_start);\n$\
	const unsigned int resourceLength_FILE = reinterpret_cast<const char *>(&_binary_FILE_end)$\
	- reinterpret_cast<const char *>(&_binary_FILE_start);\n$\
	\#endif
res/%.hpp: res/%.o
	printf '$(subst FILE,$(shell echo $(<:.o=) | tr ./- _),$(resh_template))' > $@
# Rudimentary XML minifier (broken for comments containing gt):
res/%.ui.min: res/%.ui
	sed -e 's/^ *//' $< | tr '\n' ' ' | sed 's/<!--[^>]*-->//g' > $@
res/%.svg.min: res/%.svg
	sed -e 's/^ *//' $< | tr '\n' ' ' | sed 's/<!--[^>]*-->//g' > $@
# Rudimentary CSS minifier (no comment stripping):
res/%.css.min: res/%.css
	sed -e 's/^ *//;s/ {/{/;s/: /:/' $< | tr -d '\n' > $@

# Build resource objects as needed by resh rule
# --leading-underscore is seemingly ignored, so also check if we need to append one
res/%.o: res/%
	$(LD) -r -b binary -o $@ $<
	case `$(NM) --demangle --format=just-symbols $@ | head -1` in \
		_*) \
			;; \
		*) \
			$(OBJCOPY) --prefix-symbols=_ $@ \
			;; \
	esac
# Don't delete res/*.o because they're needed for linking, even though 'all' doesn't have a
# dependency on them (figuring out which are needed by included headers would be a pain):
.NOTINTERMEDIATE: res/%.o

# Deletes all generated files
clean:
	rm -rf leutil $(obj) $(wildcard res/*.hpp) $(wildcard res/*.o) $(dep)

test: leutil
	./leutil

# Existing dependency files have rules to update themselves. This also directs make to build
# missing dep files.
# Don't update/generate dependency files if clean is the only target.
ifeq (,$(call eq,clean,$(MAKECMDGOALS)))
  include $(dep)
endif
