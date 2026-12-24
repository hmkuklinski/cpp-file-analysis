# cpp-file-analysis

This is a project that will read in different .txt files and give stats about the file.

Initial Provided Text Files in the Repository: beemovie.txt, testfile.txt
[NOTE: feel free to add additional text files!]

The stats provided:
* The file name
* Total characters
* Total words
* Total lines
* Unique words
* Most Frequently Used Words + Counts

## Program Flags
This program allows for multiple flags to alter the results.
  -ignoreCase                  Ignore capitalization when counting most commonly used words
  -includePunctuation          Keep punctuation attached to words when counting
  -setDisplayNumber N          Display top N words [NOTE: default value is 5]
  -getHelp                     Display program help
  -includeFillerWords          Include filler words in top words. ignoredWords variable in file-analyzer.cpp can be edited manually to include additional words or remove words as needed.
  -writeResults                Write results in results.txt file

To use these, you can pass in the flags needed by using the Makefile command: make run ARGS="argumentsHere"
ie: make run ARGS="beemovie.txt -ignoreCase -setDisplayNumber 10 -writeResults"

## Makefile Run Commands
Available commands:
    make                         Compile the program
    make run-test                Run with testfile.txt without filler words
    make run-test-filler         Run with testfile.txt with filler words
    make run-bee                 Run with beemovie.txt without filler words
    make run-bee-filler          Run with beemovie.txt with filler words
    make run-test-ignore-case    Run testfile.txt ignoring case
    make run-test-top-10         Display top 10 words
    make run-test-write-results  Run with testfile.txt and write results to results.txt
    make run-test-help           Run with testfile.txt to see help menu
    make clean                   Remove compiled executable
    make help                    Display this help menu

The following commands are already declared and can be used. These will primarily be for testing functionality (which will be added at a later point in time).