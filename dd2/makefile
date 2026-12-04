CXX = g++
CXXFLAGS = -std=c++20 -fmodules-ts -Wall -g
EXEC = watopoly

.PHONY: all clean

all: $(EXEC)

# Modules must be built one at a time, in the order listed in order.txt.
$(EXEC): order.txt syslibs.txt $(wildcard *.cc)
	for h in $$(cat syslibs.txt); do $(CXX) $(CXXFLAGS) -c -x c++-system-header $$h || exit 1; done
	for f in $$(cat order.txt); do echo "Compiling $$f"; $(CXX) $(CXXFLAGS) -c $$f || exit 1; done
	$(CXX) $(CXXFLAGS) $$(sed 's/\.cc$$/.o/' order.txt) -o $(EXEC)

clean:
	rm -rf gcm.cache *.o $(EXEC)
