CXX = /usr/local/bin/g++-15.2.0
CXXFLAGS = -std=c++20 -fmodules-ts -Wall -g
EXEC = watopoly

.PHONY: all clean

all: $(EXEC)

$(EXEC): makefile order.txt syslibs.txt $(wildcard *.cc)
	rm -rf gcm.cache
	for h in $$(cat syslibs.txt); do $(CXX) $(CXXFLAGS) -c -x c++-system-header $$h || exit 1; done
	for f in $$(cat order.txt); do echo "Compiling $$f"; $(CXX) $(CXXFLAGS) -c $$f || exit 1; done
	$(CXX) $(CXXFLAGS) $$(sed 's/\.cc$$/.o/' order.txt) -o $(EXEC)

clean:
	rm -rf gcm.cache *.o $(EXEC)
