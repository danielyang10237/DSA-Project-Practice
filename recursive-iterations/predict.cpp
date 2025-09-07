/*
 * Daniel Yang
 * CS 106b
 */
#include <iostream>
#include "backtracking.h"
#include "lexicon.h"
#include "set.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

// keypad is a program-wide constant that stores the Map from digit char to
// its associated set of possible letters
static const Map<char, Set<char>> keypad = {
    {'2', {'a','b','c'} }, {'3', {'d','e','f'} }, {'4', {'g','h','i'} },
    {'5', {'j','k','l'} }, {'6', {'m','n','o'} }, {'7', {'p','q','r','s'} },
    {'8', {'t','u','v'} }, {'9', {'w','x','y','z'} } };

int sum(Vector<int> v) {
    int s = 0;
    for (int ss: v)
        s += ss;
    return s;
}


bool canMakeSum(Vector<int>& values, Vector<int>& components, int target) {

    if (sum(components) == target)
        return true;
    if (sum(components) > target)
        return false;

    for (int i = 0; i < values.size(); ) {
        int num = values.get(i);
        components.add(num);
        values.remove(i);
        if (canMakeSum(values, components, target))
            return true;
        else {
            components.remove(num);
            values.add(num);
        }
    }
    return false;
}

// Recursive funcition to test all the possible letters corresponding to the numbers
void checkWord(string digits, string word, int length, Lexicon& lex, Set<string>& suggestions)
{
    // if the length of the word becomes large enough to become a suggestion, we return and add the word to the suggestions
    if (word.length() == length) {
        if (lex.contains(word)) {
            suggestions.add(word);
            return;
        }
    }
    // if the start of the wrod doesn't match any word in the lexicon, we terminate this branch
    if (!lex.containsPrefix(word) && word.length() > 0)
            return;

    // find the possible letters corresponding to the number
    Set<char> possibleLetters = keypad.get(digits[word.length()]);

    // recursive test all the possible letters for each number
    while (possibleLetters.size() > 0) {
         word += possibleLetters.first();
         possibleLetters.remove(possibleLetters.first());
         checkWord(digits, word, length, lex, suggestions);
         word.erase(word.length()-1);
    }
}

/* Wrapper function to call our main recursive function
 */
void predict(string digits, Set<string>& suggestions, Lexicon& lex) {

     checkWord(digits, "", digits.length(), lex, suggestions);

}


/* * * * * * Test Cases * * * * * */

/* Test helper function to return shared copy of Lexicon. Use to
 * avoid (expensive) re-load of word list on each test case. */
static Lexicon& sharedLexicon() {
    static Lexicon lex("res/EnglishWords.txt");
    return lex;
}


STUDENT_TEST("testing for midterm") {
    Vector<int> expected = {1,4,5,6};
    Vector<int> c;

    EXPECT(canMakeSum(expected, c, 9));
}

/*
STUDENT_TEST("predict intended words for simple sequence") {
    string digits = "66";
    Set<string> expected = {"no", "mo", "om", "on", "mm"};
    Set<string> suggestions;



    predict(digits, suggestions, sharedLexicon());
    EXPECT_EQUAL(suggestions, expected);
}


PROVIDED_TEST("Predict intended words for digit sequence 6263, example from writeup") {
    string digits = "6263";
    Set<string> expected = {"name", "mane", "oboe"};
    Set<string> suggestions;



    predict(digits, suggestions, sharedLexicon());
    EXPECT_EQUAL(suggestions, expected);
}

PROVIDED_TEST("What words can I spell from my phone number?") {
    string digits = "3228679";  // my old phone number :-)
    Set<string> expected = {"factory"};
    Set<string> suggestions;

    predict(digits, suggestions, sharedLexicon());
    EXPECT_EQUAL(suggestions, expected);
}
*/
