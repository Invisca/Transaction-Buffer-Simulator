CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude
SOURCES = src/main.cpp src/Instruction.cpp src/InstructionParser.cpp src/Memory.cpp src/RegisterFile.cpp src/TransactionBuffer.cpp src/Simulator.cpp

ifeq ($(OS),Windows_NT)
TARGET = simulator.exe
RUN_TARGET = .\$(TARGET)
else
TARGET = simulator
RUN_TARGET = ./$(TARGET)
endif

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	$(RUN_TARGET)

.PHONY: all run
