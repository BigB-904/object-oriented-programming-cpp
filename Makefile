# Builds every single-file example into build/, plus the multi-file project.
#   make            build everything
#   make library    build only the Library Management System
#   make list       show every program that can be built
#   make clean      remove build/

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2

PROJECT_DIR := project/library-management-system
PROJECT_SRC := $(wildcard $(PROJECT_DIR)/*.cpp)
PROJECT_HDR := $(wildcard $(PROJECT_DIR)/*.h)
PROJECT_BIN := build/library-management-system

SOURCES := $(shell find . -name '*.cpp' -not -path './build/*' -not -path './project/*' | sort)
TARGETS := $(patsubst ./%.cpp,build/%,$(SOURCES))

.PHONY: all library list clean

all: $(TARGETS) $(PROJECT_BIN)

library: $(PROJECT_BIN)

build/%: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $< -o $@

$(PROJECT_BIN): $(PROJECT_SRC) $(PROJECT_HDR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(PROJECT_SRC) -o $@

list:
	@printf '%s\n' $(TARGETS) $(PROJECT_BIN)

clean:
	rm -rf build
