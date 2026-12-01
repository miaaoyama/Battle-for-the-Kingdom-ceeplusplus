CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror
TEST_INCLUDES = -Itests/stubs -Iinclude
HEADERS = $(wildcard include/*.h tests/stubs/*.h)

.PHONY: test clean sanitize

test: build/game_tests build/player_tests
	./build/game_tests
	./build/player_tests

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
	./build/game_sanitized
	./build/player_sanitized
