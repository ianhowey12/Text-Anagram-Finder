#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <unordered_map>
#include <direct.h>

using namespace std;

vector<string> fullDictionary;
unordered_map<string, vector<int>> stringToInventory;

int MAX_WORDS = 20;
int MAX_LENGTH = 100;
int minLength = 1;
int maxLength = MAX_LENGTH;

char letterIndex(char c){
    if(c >= 'a' && c <= 'z') return c - 'a';
    if(c >= 'A' && c <= 'Z') return c - 'A';
    return -1;
}

vector<int> makeInventory(string word){
    vector<int> o(27, 0);
    
    for(char c : word){
        int x = letterIndex(c);
        if(x > -1){
            o[x]++;
            o[26]++;
        }
    }
    
    return o;
}

vector<int> subtract(vector<int>& i1, vector<int>& i2){
    // If there are more letters in the other inventory, the result is guaranteed invalid.
    if (i1[26] < i2[26]) {
        return vector<int>();
    }

    vector<int> result(27, 0);
    for (int letter = 0; letter < 27; letter++) {
        result[letter] = i1[letter] - i2[letter];
        if (result[letter] < 0) {
            return vector<int>();
        }
    }

    return result;
}

vector<int> getInventory(string word){
    vector<int> wordInventory = stringToInventory[word];

    // If word's letter inventory is not already computed, compute it.
    if(wordInventory.size() == 0){
        wordInventory = makeInventory(word);
        stringToInventory[word] = wordInventory;
    }
    
    return wordInventory;
}

vector<vector<string>> concatenateAnagrams(vector<vector<vector<string>>>& anagramsOfLengths, int numWords){

    vector<vector<string>> result;

    // Add every anagram for every length to the result, ordered by length.
    for (vector<vector<string>> anagramsOfLength : anagramsOfLengths) {
        for (vector<string> anagram : anagramsOfLength) {
            result.push_back(anagram);
        }
    }
        
    return result;
}

void makeSubDictionary(vector<string>& dictionary, vector<int>& inventory,
        vector<string> &resultDictionary, vector<vector<int>> &resultInventories,
        int startIndex, int wordsLeft) {

    for (int j = startIndex; j < dictionary.size(); j++) {
        string word = dictionary[j];

        /*
         * Skip this word if it is the last word allowed and its length
         * is not the number of remaining letters in the anagram,
         * otherwise add it to the new list.
         */
        if (wordsLeft > 2 || word.size() == inventory[26]) {
            /* Get the word's inventory and subtract it from the anagram's
             * remaining letters.
             */
            vector<int> wordInventory = getInventory(word);
            vector<int> remainingInventory = subtract(inventory, wordInventory);

            /* Add this word and the remaining inventory to the new lists
             * if the word's letters are in the remaining letters.
             */
            if (remainingInventory.size() > 0) {
                resultDictionary.push_back(word);
                resultInventories.push_back(remainingInventory);
            }
        }
    }
}

int makeAnagrams(vector<string>& currAnagram, vector<vector<int>>& remaining, int minLeft, int maxLeft, vector<string>& dictionary, vector<vector<vector<string>>>& anagramsOfLengths){

    int result = 0;
    
    // Iterate over all possible remaining words and try adding them to the current anagram.
    for (int i = 0; i < dictionary.size(); i++) {
            
        vector<int> currRemaining = remaining[i];

        // Append this selected word onto the anagram currently being built if its length is valid
        string word = dictionary[i];
        int numWords = currAnagram.size();
        vector<string> newCurrAnagram(numWords + 1, "");
        for(int j = 0; j < numWords; j++){
            newCurrAnagram[j] = currAnagram[j];
        }
        newCurrAnagram[numWords] = word;

        if(currRemaining[26] == 0){
            if(minLeft <= 1){
                /* 
                * To add an anagram to the list, first make sure there is a place
                * for anagrams of this anagram's length in words.
                */ 
                while (anagramsOfLengths.size() <= numWords) {
                    vector<vector<string>> newAnagrams;
                    anagramsOfLengths.push_back(newAnagrams);
                }

                // Add the anagram to the list at an index equal to its size minus 1.
                anagramsOfLengths[numWords].push_back(newCurrAnagram);

                result++;
            }
        }else{
            if(maxLeft > 1){
                /*
                 * Fill a new dictionary of words with letters that are in the
                 * inventory of remaining letters to add to this current anagram.
                 */
                vector<string> newDictionary;
                vector<vector<int>> newRemaining;
                makeSubDictionary(dictionary, currRemaining, newDictionary, newRemaining,
                    i, maxLeft);
                        
                // Recurse for the new subset of words and the new anagram word.
                result += makeAnagrams(newCurrAnagram, newRemaining, minLeft - 1, maxLeft - 1,
                    newDictionary, anagramsOfLengths);
            }
        }
    }

    return result;
}

vector<vector<string>> getAnagrams(string s, int min, int max){
    vector<string> anagramSubDictionary;
    vector<vector<int>> anagramSubInventories;

    vector<int> sInventory = getInventory(s);

    for (int i = 0; i < fullDictionary.size(); i++) {
        // Get the word from the dictionary and get its inventory from the hashmap.
        string word = fullDictionary[i];

        // Add the word if its size is valid and its letters can be made using the given parameter inventory.
        if(word.size() >= minLength && word.size() <= maxLength){
            vector<int> inventory = getInventory(word);
            vector<int> remainingInventory = subtract(sInventory, inventory);
            if (remainingInventory.size() > 0) {
                anagramSubDictionary.push_back(word);
                anagramSubInventories.push_back(remainingInventory);
            }
        }
    }
    
    vector<vector<vector<string>>> anagramsOfLengths;
    vector<string> emptyAnagram;
    int numAnagrams = makeAnagrams(emptyAnagram, anagramSubInventories, min, max, anagramSubDictionary, anagramsOfLengths);
    
    // Concatenate all found anagrams to form a sorted list of anagrams.
    vector<vector<string>> anagrams = concatenateAnagrams(anagramsOfLengths, numAnagrams);
    return anagrams;
}

void getDictionary(){
    string basePath = "";

    char basePathBuffer[10000];
    if (getcwd(basePathBuffer, 10000) == NULL) {
        cout << "Error getting the base executable directory.\n";
        exit(1);
    } 
    else {
        basePath = string(basePathBuffer);
        /*for(int i=0;i<10000;i++){
            if(basePathBuffer[i] == '\0'){
                break;
            }else{
                basePath += basePathBuffer[i];
            }
        }*/
    }

    ifstream f;
    
    cout << "Enter the path of a file on your computer to use as the dictionary of words to select for anagrams (one word per line) or enter nothing to use the built-in dictionary: ";
    
    while(1){
        string userString = "";
        getline(cin, userString);
        if(userString == ""){
            userString = basePath + "\\words";
        }
        f.open(userString);
        
        if(f.is_open()){
            while (1) {
                string line;
                
                if(getline(f, line)){
                    string word = "";
                    for(char c : line){
                        if(c >= 'a' && c <= 'z'){
                            word += c;
                        }
                        if(c >= 'A' && c <= 'Z'){
                            word += c + ('a' - 'A');
                        }
                    }
                    if(word.size() > 0) fullDictionary.push_back(word);
                }else{
                    cout << "Finished reading file with " << fullDictionary.size() << " lines.\n";
                    break;
                }
            }

            f.close();

            break;
        }else{
            cout << "Dictionary file '" << userString << "' could not be opened. Check the file path to make sure it is correct.\n";
            cout << "Enter a file path: ";
        }
    }
}

int main(){

    getDictionary();

    while(1){
        cout << "Enter a string of text to find for anagrams for: ";
        string userString = "";
        getline(cin, userString);

        cout << "Enter the minimum number of words allowed in the anagram (1-" << MAX_WORDS << ", default is 1): ";
        string minWordsString = "";
        getline(cin, minWordsString);

        int minWords = 1;
        if(minWordsString != "") minWords = stoi(minWordsString);
        if(minWords < 1 || minWords > MAX_WORDS){
            minWords = 1;
        }

        cout << "Enter the maximum number of words allowed in the anagram (" << minWords << "-" << MAX_WORDS << ", default is " << MAX_WORDS << "): ";
        string maxWordsString = "";
        getline(cin, maxWordsString);

        int maxWords = MAX_WORDS;
        if(maxWordsString != "") maxWords = stoi(maxWordsString);
        if(maxWords < minWords || maxWords > MAX_WORDS){
            maxWords = MAX_WORDS;
        }

        cout << "Enter the minimum word length allowed in the anagram (1-" << MAX_LENGTH << ", default is 1): ";
        string minLengthString = "";
        getline(cin, minLengthString);

        minLength = 1;
        if(minLengthString != "") minLength = stoi(minLengthString);
        if(minLength < 1 || minLength > MAX_LENGTH){
            minLength = 1;
        }

        cout << "Enter the maximum word length allowed in the anagram (" << minLength << "-" << MAX_LENGTH << ", default is " << MAX_LENGTH << "): ";
        string maxLengthString = "";
        getline(cin, maxLengthString);

        maxLength = MAX_LENGTH;
        if(maxLengthString != "") maxLength = stoi(maxLengthString);
        if(maxLength < minLength || maxLength > MAX_LENGTH){
            maxLength = MAX_LENGTH;
        }

        clock_t start = clock();
        vector<vector<string>> anagrams = getAnagrams(userString, minWords, maxWords);
        clock_t time = clock() - start;
        double t = (double)time / (double)CLOCKS_PER_SEC;

        int n = anagrams.size();
        cout << "Found " << n << " anagrams in " << t << " seconds.\n";
        for(int i = 0; i < n; i++){
            int m = anagrams[i].size();
            for(int j = 0; j < m; j++){
                cout << anagrams[i][j] << " ";
            }
            cout << "\n";
        }
        cout << "\nFound " << n << " anagrams in " << t << " seconds.\n";
    
        cout << "Enter the path of a file on your computer to save these anagrams to or enter nothing to continue: ";
    
        ofstream f;

        while(1){
            string userString = "";
            getline(cin, userString);
            if(userString == ""){
                break;
            }else{
                f.open(userString);

                if(f.is_open()){
                    cout << "Saving " << n << " anagrams.\n\n";

                    int l = 0;
                    int n = anagrams.size();
                    for(int i = 0; i < n; i++){
                        int m = anagrams[i].size();
                        for(int j = 0; j < m; j++){
                            l += anagrams[i][j].size() + 1;
                        }
                    }

                    char* s = (char*)calloc(l, 1);
                    int c = 0;
                    for(int i = 0; i < n; i++){
                        int m = anagrams[i].size();
                        for(int j = 0; j < m; j++){
                            int x = anagrams[i][j].size();
                            for(int k = 0; k < x; k++){
                                s[c] = anagrams[i][j][k];
                                c++;
                            }
                            if(j < m - 1){
                                s[c] = ' ';
                                c++;
                            }else{
                                s[c] = '\n';
                                c++;
                            }
                        }
                    }
                    
                    f.write(s, l);
                    
                    cout << "Anagrams have been saved.\n\n";
                    break;
                }else{
                    cout << "Destination file '" << userString << "' could not be opened or created. Check the file path to make sure it is correct.\n";
                    cout << "Enter a file path or enter nothing to continue: ";
                }
            }
        }
    }
}