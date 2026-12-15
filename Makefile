CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror
TEST_INCLUDES = -Itests/stubs -Iinclude
INVENTORY_SOURCES = src/Inventory.cpp src/Character.cpp src/Position.cpp tests/InventoryTest.cpp
HEADERS = $(wildcard include/*.h tests/stubs/*.h)

.PHONY: test clean sanitize

test: build/game_tests build/player_tests build/inventory_tests
	./build/game_tests
	./build/player_tests
	./build/inventory_tests

build/inventory_tests: $(INVENTORY_SOURCES) $(HEADERS) | build
	$(CXX) $(CXXFLAGS) -Iinclude $(INVENTORY_SOURCES) -o $@

build:
	mkdir -p build

build/game_tests: src/Game.cpp src/Player.cpp tests/GameTest.cpp $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(TEST_INCLUDES) \
		src/Game.cpp src/Player.cpp tests/GameTest.cpp \
		-o build/game_tests

build/player_tests: src/Player.cpp tests/PlayerTest.cpp $(HEADERS) | build
	$(CXX) $(CXXFLAGS) $(TEST_INCLUDES) \
		src/Player.cpp tests/PlayerTest.cpp \
		-o build/player_tests

clean:
	rm -rf build

sanitize: | build
	$(CXX) $(CXXFLAGS) $(TEST_INCLUDES) -g -fsanitize=address,undefined -fno-omit-frame-pointer src/Game.cpp src/Player.cpp tests/GameTest.cpp -o build/game_sanitized
	$(CXX) $(CXXFLAGS) $(TEST_INCLUDES) -g -fsanitize=address,undefined -fno-omit-frame-pointer src/Player.cpp tests/PlayerTest.cpp -o build/player_sanitized
	$(CXX) $(CXXFLAGS) -Iinclude -g -fsanitize=address,undefined -fno-omit-frame-pointer $(INVENTORY_SOURCES) -o build/inventory_sanitized
	./build/inventory_sanitized
	./build/game_sanitized
	./build/player_sanitized
