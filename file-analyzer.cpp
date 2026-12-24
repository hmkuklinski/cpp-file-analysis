#include <cctype>
#include <iostream> //input/output
#include <fstream> //for reading and writing files
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm> //for sorting map
#include <unordered_set>

using namespace std;

//articles, pronouns, etc...
const unordered_set<string> ignoredWords = {
    "a", "an", "the",
    "and", "or", "but",
    "of", "to", "in", "on",
    "at", "for", "with", "by",
    "from", "is", "was", "are", "were", "it", 
    "she", "her", "he", "him", "they", "them", "we", "us", "you",
    "me", "my", "i"
};

//method to give all possible flag options
void printHelp(){
    cout << "=============== HELP MENU ===============" << endl;
    cout << "The minimum number of command line arguments you can pass to run this program is 2." << endl;
    cout << "\tie: ./file-analysis myfile.txt\n\nAdditional Flags include:" << endl;
    cout << "-ignoreCase \t\tWill ignore the case of all the characters in the words being read in file" << endl;
    cout << "-includePunctuation \tWill include the punctuation with the word- helpful when determining last words in sentences!" << endl;
    cout << "-setDisplayNumber n \tWhere n is the number of top results you want to see, with a default of 5. if file has less than 5 words, will display all of them." << endl; 
    cout << "-getHelp \t\tDisplays the possible flag options for running the program" << endl;
    cout << "-includeFillerWords \tAllows filler words to be included in top word counts" << endl;
    cout << "-writeResults \t\tWrites the results of the program into results.txt file instead of console" << endl;
    cout << "=========================================" << endl;
}

//method that removes the punctuation from the .txt file
string removePunctuation(string passedWord){
    string cleanedWord = "";

    for (char c: passedWord){
        if (!ispunct(static_cast<unsigned char>(c))){
            cleanedWord +=c;
        }
    }
    return cleanedWord;
}

//method that removes all capitalization from a word
string removeCapitalization(string passedWord){
    string lowercase = "";
    for(char c: passedWord){
        c = tolower(static_cast<unsigned char>(c));
        lowercase +=c;
    }
    return lowercase;
}

//method that sorts the map based on frequency and returns the top generated results based on designated number
vector<pair<string, int>> generateTopValues(const unordered_map<string, int>& wordCount, int topN, bool ignoreFillers){
    
    vector<pair<string,int>> sortedWords;

    // Filter the ignored words if requested
    if (ignoreFillers) {
        for (const auto& [word, count] : wordCount) {
            string lowerword = removeCapitalization(word);

            if (ignoredWords.find(lowerword) == ignoredWords.end()) {
                sortedWords.push_back({word, count});
            }
        }
    }
    else {
        sortedWords.assign(wordCount.begin(), wordCount.end());
    }
    
    
    //sort vector pair by int value (highest to lowest)
    sort(sortedWords.begin(), sortedWords.end(), [](const auto& a, const auto& b){
        //different frequencies, order from highest to lowest
        if (a.second != b.second) {
            return a.second > b.second;
        }
        //alphabetical order if same frequency
        return a.first < b.first;
    });

    //make a vector pair for the topValues only
    vector<pair<string,int>> topValues;

    //set limit to topN passed (or default 5 if not set) OR sortedWords if less than 5
    size_t limit = min(static_cast<size_t>(topN), sortedWords.size());

    //generate topValues with counts and return results
    for (size_t i = 0; i < limit; i++) {
        topValues.push_back(sortedWords[i]);
    }

    return topValues;
}

//method that prints the results for the file's analaysis
void printResults(const string& fileName, const vector<pair<string,int>>& sortedWords, int totalWords, int totalChars, int totalLines, int topN){
    cout << "File name: " << fileName << endl;
    cout << "Total Words: " << totalWords << endl;
    cout << "Total Characters: " << totalChars << endl;
    cout << "Total Lines: " << totalLines <<endl;

    //print the top designated number of results with their count!
    cout << "\nTop " << topN << " Words:\n";
    for (const auto& entry : sortedWords) {
        cout << entry.first << ": " << entry.second << endl;
    }
}

//method to write the results in a results.txt file if boolean passed
int writeResults(const string& fileName, const vector<pair<string,int>>& sortedWords, int totalWords, int totalChars, int totalLines, int topN){
    //output file --> one we'll write to
    ofstream outputFile("results.txt");

    //validate it was generated and could open
    if (!outputFile.is_open()) {
        cerr << "Error creating output file." << endl;
        return 1;
    }

    //write stats into file
    outputFile << "File name: " << fileName << endl;
    outputFile << "Total Words: " << totalWords << endl;
    outputFile << "Total Characters: " << totalChars << endl;
    outputFile << "Total Lines: " << totalLines << endl;

    outputFile << "\nTop " << topN << " Words:\n";
    for (const auto& [word, count] : sortedWords) {
        outputFile << word << ": " << count << endl;
    }

    outputFile.close();
    return 0;
}


//method to process file -> generates stats regarding word/character/line count, alters words based on flags passed, generates the top results, then displays results
int processFile(string fileName, bool ignoreCase, bool includePunctuation, int totalDesignation, bool writeToFile, bool ignoreFillers){
    //open file in read mode
    ifstream file(fileName);

    //validate that file is able to be found/opened
    if (!file.is_open()){
        cerr << "Error opening file" <<endl;
        return 1;
    }

    //initialize variables needed
    int totalWords = 0;
    int totalChars = 0;
    int totalLines = 0;
    unordered_map<string, int> wordCount;
    string word;
    string line;

    //go through the file line by line
    while (getline(file, line)) {

        //increment the number of total lines for line counter
        totalLines++;

        //string stream the line --> can go word by word
        stringstream ss(line);
        while (ss >> word) {
            //transform based on flags passed
            if (!includePunctuation) {
                word = removePunctuation(word);
            }

            if (ignoreCase) {
                word = removeCapitalization(word);
            }

            //if remove punctuation and word contents was only punctuation, will be empty string --> don't want to increment or add to our stuff
            if (!word.empty()) {
                wordCount[word]++;
                totalWords++;
                totalChars += word.length();
            }
        }
    }

    //call generateTopValues to get a vector pair with top values, including match of word with its count
    vector<pair<string,int>> topWords = generateTopValues(wordCount, totalDesignation, ignoreFillers);

    //print results and return
    if (!writeToFile){
        printResults(fileName, topWords, totalWords, totalChars, totalLines, totalDesignation); 
        return 0;
    }
    else{
        return writeResults(fileName, topWords, totalWords, totalChars, totalLines, totalDesignation);
    }
    
}

int main(int argc, char* argv[]){
    bool ignoreCase = false;
    bool ignoreFillers = true;
    bool includePunctuation = false;
    bool writeToFile = false;
    int topN = 5;

    //wrong number of arguments passed --> give prompt and return
    if (argc < 2){
        cout << "Minimum Format Required: ./file-analyzer myfile.txt" << endl;
        return 1;
    }

    //get passed file name
    string myfile = argv[1];

    //loop through each argc passed, setting flags and processing values passed
    for(int i= 2; i< argc; i++){
        string flag = string(argv[i]);
        
        //ignore the case of the letters in the word --> word is converted to lowercase and all instances count
        if (flag == "-ignoreCase"){
            ignoreCase = true;
        }
        //add punctuation to word count (can see how often it appears at end of sentence or appears as preposition, etc...)
        else if (flag == "-includePunctuation"){
            includePunctuation = true;
        }
        //edit the total results displayed
        else if (flag == "-setDisplayNumber") {
            //pass the -setDisplayNumber flag but not an int value afterwards
            if (i + 1 >= argc) {
                cerr << "Error: -n requires a number." << endl;
                return 1;
            }
            //try-catch in case user passes another string instead of a number after -setDisplayNumber flag or value larger than int size
            try{
                topN = stoi(argv[++i]);

                //error if pass number less than 1
                if (topN < 1) {
                    cerr << "Error: -n must be at least 1." << endl;
                    return 1;
                }
            }
            catch (const invalid_argument&) {
                cerr << "Error: -n requires a valid integer." << endl;
                return 1;
            }
            catch (const out_of_range&) {
                cerr << "Error: -setDisplayNumber is too large." << endl;
                return 1;
            }
        }
        //forgot the possible flags? call getHelp
        else if (flag == "-getHelp"){
            printHelp();
            return 0;
        }
        //for writing the results to a new file instead of console
        else if (flag == "-writeResults"){
            writeToFile = true;
        }
        //since fillers are default not included, can flip boolean to include filler words to see how often they're used
        else if (flag == "-includeFillerWords"){
            ignoreFillers = false;
        }
    }
    
    return processFile(myfile,ignoreCase, includePunctuation, topN, writeToFile, ignoreFillers);
}