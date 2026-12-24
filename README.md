
# cpp-file-analysis

A C++ command-line application that reads `.txt` files and generates statistics about their contents.

**Initial Text Files:**
- `beemovie.txt`
- `testfile.txt`

Additional text files can be added to the repository.

## Features

The program provides the following statistics:

- File name
- Total characters
- Total words
- Total lines
- Unique words
- Most frequently used words and their counts

## Program Flags

| Flag | Description |
|---|---|
| `-ignoreCase` | Ignore capitalization when counting word frequencies. For example, `Hello` and `hello` are counted as the same word. |
| `-includePunctuation` | Keep punctuation attached to words when counting. |
| `-setDisplayNumber N` | Display the top `N` most frequently used words. Default is `5`. If fewer than `N` unique words exist, all available words are displayed. |
| `-getHelp` | Display the program help menu. |
| `-includeFillerWords` | Include filler words in the top-word results. The `ignoredWords` variable in `file-analyzer.cpp` can be edited to add or remove words from the filter. |
| `-writeResults` | Write the analysis results to `results.txt` instead of displaying them in the terminal. |

## Running the Program

### Using Custom Arguments

You can pass any combination of supported flags using the `run` Makefile target.

**Syntax:**

```bash
make run ARGS="filename.txt -flag1 -flag2"
```

**Example:**

```bash
make run ARGS="beemovie.txt -ignoreCase -setDisplayNumber 10 -writeResults"
```

### Available Makefile Commands

| Command | Description |
|---|---|
| `make` | Compile the program. |
| `make run-test` | Run with `testfile.txt`, excluding filler words. |
| `make run-test-filler` | Run with `testfile.txt`, including filler words. |
| `make run-bee` | Run with `beemovie.txt`, excluding filler words. |
| `make run-bee-filler` | Run with `beemovie.txt`, including filler words. |
| `make run-test-ignore-case` | Run with `testfile.txt`, ignoring capitalization. |
| `make run-test-top-10` | Display the top 10 words from `testfile.txt`. |
| `make run-test-write-results` | Run with `testfile.txt` and write results to `results.txt`. |
| `make run-test-help` | Run with `testfile.txt` and display the help menu. |
| `make clean` | Remove the compiled executable. |
| `make help` | Display the Makefile help menu. |

### Testing

Additional automated tests for verifying program output and functionality will be added in a future update.
