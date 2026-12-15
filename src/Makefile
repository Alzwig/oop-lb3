CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 -MMD -MP

DIRS = board cell controller game input levels main position render robots save utils visibility statuses abilities items
SOURCES = $(foreach dir,$(DIRS),$(wildcard $(dir)/*.cpp))
OBJECTS = $(SOURCES:.cpp=.o)
DEPENDS = $(OBJECTS:.o=.d)
INCLUDES = $(addprefix -I,$(DIRS))

app: $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

.PHONY: game.exe clean

game.exe: app

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

-include $(DEPENDS)

clean:
	rm -f $(OBJECTS) $(DEPENDS) app
