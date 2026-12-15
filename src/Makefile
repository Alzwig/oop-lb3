CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 -MMD -MP

DIRS = board cell controller game input main position render robots utils visibility statuses abilities items
SOURCES = $(foreach dir,$(DIRS),$(wildcard $(dir)/*.cpp))
OBJECTS = $(SOURCES:.cpp=.o)
DEPENDS = $(OBJECTS:.o=.d)
INCLUDES = $(addprefix -I,$(DIRS))

game.exe: $(OBJECTS)
	$(CXX) $(OBJECTS) -o app

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

-include $(DEPENDS)

clean:
	rm -f $(OBJECTS) $(DEPENDS) app