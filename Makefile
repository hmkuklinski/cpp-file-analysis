CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET = file-analyzer.exe
SOURCE = file-analyzer.cpp
TESTFILE = testfile.txt
BEEMOVIE = beemovie.txt

ARGS ?= $(TESTFILE)

help:
	@echo "File Analyzer - Makefile Help"
	@echo ""
	@echo "Available commands:"
	@echo "  make                         Compile the program"
	@echo "  make run-test                Run with testfile.txt without filler words"
	@echo "  make run-test-filler         Run with testfile.txt with filler words"
	@echo "  make run-bee                 Run with beemovie.txt without filler words"
	@echo "  make run-bee-filler          Run with beemovie.txt with filler words"
	@echo "  make run-test-ignore-case    Run testfile.txt ignoring case"
	@echo "  make run-test-top-10         Display top 10 words"
	@echo "  make run-test-write-results  Run with testfile.txt and write results to results.txt"
	@echo "  make run-test-help			  Run with testfile.txt to see help options"
	@echo "  make clean                   Remove compiled executable"
	@echo "  make help                    Display this help menu"
	@echo ""
	@echo "Program arguments:"
	@echo "  -ignoreCase                  Ignore capitalization"
	@echo "  -includePunctuation          Keep punctuation in words"
	@echo "  -setDisplayNumber N          Display top N words"
	@echo "  -getHelp                     Display program help"
	@echo "  -includeFillerWords		  Include filler words in top words"
	@echo "  -writeResults				  Write results in results.txt file"

# Compile the program
all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

run: all
	./$(TARGET) $(ARGS)

# Run with default arguments
run-test: all
	./$(TARGET) $(TESTFILE)

run-test-filler: all
	./$(TARGET) $(TESTFILE) -includeFillerWords

run-bee: all
	./$(TARGET) $(BEEMOVIE)

run-bee-filler: all
	./$(TARGET) $(BEEMOVIE) -includeFillerWords

# Run with custom arguments
run-test-ignore-case: all
	./$(TARGET) $(TESTFILE) -ignoreCase

run-test-top-10: all
	./$(TARGET) $(TESTFILE) -setDisplayNumber 10

run-test-write-results: all
	./$(TARGET) $(BEEMOVIE) -setDisplayNumber 10 -ignoreCase  -writeResults

run-test-help: all
	./$(TARGET) $(TESTFILE) -getHelp

# Remove compiled executable
clean:
	rm -f $(TARGET)

.PHONY: all run run-test run-test-filler run-bee run-bee-filler run-test-ignore-case run-test-top-10 run-test-write-results run-test-help help clean