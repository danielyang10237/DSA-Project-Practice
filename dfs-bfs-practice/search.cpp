// Daniel Yang
// Assignment 3
// CS 106B

#include <iostream>
#include <fstream>
#include "error.h"
#include "filelib.h"
#include "map.h"
#include "search.h"
#include "set.h"
#include "simpio.h"
#include "strlib.h"
#include "vector.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;


// This function returns a string with just numbers and lowercase letters
string cleanToken(string s) {

    //make the string lower case
    string result = toLowerCase(s);

    // loop through the string and check to make sure its a letter or number
    for (int i = 0; i < result.length(); i++) {
        if (!((result[i] >= 'a' && result[i] <= 'z') || (result[i] >= '0' && result[i] <= '9')))
        {
            result.erase(i, 1);
            i--;
        }
    }

    return result;
}

// This funciton takes in a text and returns a set of all the words/tokens in the string
Set<string> gatherTokens(string text) {
    Set<string> tokens;

    // splits the string by spaces into strings within a set. Looping through the set, if a token isn't empty it's added to the final set
    for (string token: stringSplit(text, " "))
    {
        if (cleanToken(token) != "")
            tokens.add(cleanToken(token));
    }

    return tokens;
}

// This creates an index for a word and all the appearances of that word
int buildIndex(string dbfile, Map<string, Set<string>>& index) {

    // new integeter to count the websites
    int webCount = 0;

    // imports the lines in the file into a vector
    ifstream in;

    if (!openFile(in, dbfile))
        error("Cannot open file named " + dbfile);

    Vector<string> content;
    readEntireFile(in, content);

    // this for loop loops through every other line in the vector
    for (int i = 1; i < content.size(); i = i+2)
    {
        // every jump means another website is analyzed
        webCount++;

        // looping through the keywords, we find and add the corresponding url to the key. If the key doens't exist yet in index, we create
        // a new one
        Set<string> keywords = gatherTokens(content.get(i));
        for (const string &key: keywords)
        {
            if (!index.containsKey(key))
            {
                Set<string> urls;
                urls.add(content.get(i-1));
                index.put(key, urls);
            }
            else
            {
                index[key].add(content.get(i-1));
            }
        }
    }

    return webCount;
}

// This function returns the amount of words processed in the buildIndex function
int getWordCount(string dbfile) {

    // opens the file and stores the lines into a vector
    Set<string> words;
    int wordCount = 0;

    ifstream in;

    if (!openFile(in, dbfile))
        error("Cannot open file named " + dbfile);

    Vector<string> content;
    readEntireFile(in, content);

    // for every line, we loop through the words, make sure they arent repeats, and increment the count
    for (int i = 1; i < content.size(); i = i+2)
    {
        Set<string> keywords = gatherTokens(content.get(i));
        for (const string &key: keywords)
        {
            if (!words.contains(key))
            {
                words.add(key);
                wordCount++;
            }
        }
    }

    return wordCount;
}

// We use three if statements to check for the +, -, or no operators. We create a new set called result and return
// all the values in the set at the end
Set<string> findQueryMatches(Map<string, Set<string>>& index, string query) {
    Set<string> result;

    for (string searchItem: stringSplit(query, " "))
    {
        if (searchItem[0] == '+')
        {
            result.intersect(index[cleanToken(searchItem)]);
        }
        else if (searchItem[0] == '-')
        {
            result.difference(index[cleanToken(searchItem)]);
        }
        else
        {
            result.unionWith(index[cleanToken(searchItem)]);
        }
    }

    return result;
}

/*This function takes in a file and enables the reader to search through the file
 * */
void searchEngine(string dbfile) {
    // creates a new inverted index
    Map<string, Set<string>> invertedIndex;

    // reports the number of files and words
    cout << "Indexed "<< buildIndex(dbfile, invertedIndex) << " pages containing " << getWordCount(dbfile) << " unique terms." << endl;

    // loops until the else statement is satisfied
    while (true)
    {
        // takes in a string from the user
        cout << "Enter query sentence (RETURN/ENTER to quit): ";
        string userInput;
        getline(cin, userInput, '\n');
        cout << endl;

        // check to make sure they didnt just push enter
        if (userInput.length() != 0)
        {
            // retrieve the urls that contain the keyword
            Set<string> matches = findQueryMatches(invertedIndex, userInput);
            cout << "Found " << matches.size() << " matching pages" << endl;
            cout << matches << endl;
        }
        else
        {
            // nothing was entered
            cout << "terminated program" << endl;
            break;
        }
    }

}


// Testing the cleanToken Function
STUDENT_TEST("cleanToken on empty strings") {
    EXPECT_EQUAL(cleanToken(""), "");
}

// Testing the gatherTokens Function
STUDENT_TEST("gatherTokens from words that are just special characters and numbers") {
    Set<string> tokens = gatherTokens("#%@ ^#$(^#% !@#(@!*#$@!( )$# )");
    EXPECT_EQUAL(tokens.size(), 0);
}

STUDENT_TEST("gatherTokens from one string") {
    Set<string> tokens = gatherTokens("#%@gY^%R(Wg))");
    EXPECT_EQUAL(tokens.size(), 1);
    EXPECT(tokens.contains("gyrwg"));
}

/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("cleanToken on strings of letters and digits") {
    EXPECT_EQUAL(cleanToken("hello"), "hello");
    EXPECT_EQUAL(cleanToken("WORLD"), "world");
    EXPECT_EQUAL(cleanToken("CS106B"), "cs106b");
}

PROVIDED_TEST("cleanToken on strings containing punctuation") {
    EXPECT_EQUAL(cleanToken("/hello/"), "hello");
    EXPECT_EQUAL(cleanToken("~woRLD!"), "world");
    EXPECT_EQUAL(cleanToken("they're"), "theyre");
}

PROVIDED_TEST("cleanToken on string of only punctuation") {
    EXPECT_EQUAL(cleanToken("#$^@@.;"), "");
}

PROVIDED_TEST("gatherTokens from simple string") {
    Set<string> expected = {"go", "gophers"};
    EXPECT_EQUAL(gatherTokens("go go go gophers"), expected);
}

PROVIDED_TEST("gatherTokens correctly cleans tokens") {
    Set<string> expected = {"i", "love", "cs106b"};
    EXPECT_EQUAL(gatherTokens("I _love_ CS*106B!"), expected);
}

PROVIDED_TEST("gatherTokens from seuss, 6 unique tokens, mixed case, punctuation") {
    Set<string> tokens = gatherTokens("One Fish Two Fish *Red* fish Blue fish ** 10 RED Fish?");
    EXPECT_EQUAL(tokens.size(), 6);
    EXPECT(tokens.contains("fish"));
    EXPECT(!tokens.contains("Fish"));
}

PROVIDED_TEST("buildIndex from tiny.txt, 4 pages, 12 unique tokens") {
    Map<string, Set<string>> index;
    int nPages = buildIndex("res/tiny.txt", index);
    EXPECT_EQUAL(nPages, 4);
    EXPECT_EQUAL(index.size(), 12);
    EXPECT(index.containsKey("fish"));

    // making sure the output for buildIndex is exactly correct
    cout << endl;
    for (string test: index)
    {
        cout << test << ": ";
        for (string t: index.get(test))
        {
            cout << t << ", ";
        }
        cout << endl;
    }
}

PROVIDED_TEST("findQueryMatches from tiny.txt, single word query") {
    Map<string, Set<string>> index;
    buildIndex("res/tiny.txt", index);
    Set<string> matchesRed = findQueryMatches(index, "red");
    EXPECT_EQUAL(matchesRed.size(), 2);
    EXPECT(matchesRed.contains("www.dr.seuss.net"));
    Set<string> matchesHippo = findQueryMatches(index, "hippo");
    EXPECT(matchesHippo.isEmpty());
}

PROVIDED_TEST("findQueryMatches from tiny.txt, compound queries") {
    Map<string, Set<string>> index;
    buildIndex("res/tiny.txt", index);
    Set<string> matchesRedOrFish = findQueryMatches(index, "red fish");
    EXPECT_EQUAL(matchesRedOrFish.size(), 4);
    Set<string> matchesRedAndFish = findQueryMatches(index, "red +fish");
    EXPECT_EQUAL(matchesRedAndFish.size(), 1);
    Set<string> matchesRedWithoutFish = findQueryMatches(index, "red -fish");
    EXPECT_EQUAL(matchesRedWithoutFish.size(), 1);
}


// Testing findQueryMatches further
STUDENT_TEST("findQueryMatches for more complex queries") {
    Map<string, Set<string>> index;
    buildIndex("res/tiny.txt", index);
    Set<string> matchesRedOrFish = findQueryMatches(index, "tissue stanford @#$%^&");
    EXPECT_EQUAL(matchesRedOrFish.size(), 0);
    Set<string> matchesRedAndFish = findQueryMatches(index, "red +crayfish");
    EXPECT_EQUAL(matchesRedAndFish.size(), 0);
    Set<string> matchesRedWithoutFish = findQueryMatches(index, "red -red");
    EXPECT_EQUAL(matchesRedWithoutFish.size(), 0);
}
