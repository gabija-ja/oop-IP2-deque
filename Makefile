CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic
RM       := rm -f

LIB_SRC  := deque.cpp
LIB_HDR  := deque.h
DEMO_SRC := demo_main.cpp
TEST_SRC := tests_main.cpp

DEMO_BIN := demo.exe
TEST_BIN := tests.exe
PASS_LOG := pass_log.txt

.PHONY: all demo tests run_demo run_tests run_tests_log clean rebuild

all: demo tests

demo: $(DEMO_BIN)
$(DEMO_BIN): $(LIB_SRC) $(LIB_HDR) $(DEMO_SRC)
	$(CXX) $(CXXFLAGS) -o $@ $(LIB_SRC) $(DEMO_SRC)

run_demo: demo
	./$(DEMO_BIN)

tests: $(TEST_BIN)
$(TEST_BIN): $(LIB_SRC) $(LIB_HDR) $(TEST_SRC)
	$(CXX) $(CXXFLAGS) -o $@ $(LIB_SRC) $(TEST_SRC)

run_tests: tests
	./$(TEST_BIN)

run_tests_log: tests
	./$(TEST_BIN) > $(PASS_LOG) 2>&1
	@echo "Test results saved to $(PASS_LOG)"

clean:
	$(RM) $(DEMO_BIN) $(TEST_BIN) $(PASS_LOG) *.o

rebuild: clean all


