/*
 * Daniel Yang
 * CS 106b
 */
#include <iostream>    // for cout, endl
#include <string>      // for string class
#include "backtracking.h"
#include "gridlocation.h"
#include "grid.h"
#include "set.h"
#include "lexicon.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

// Funciton returns the value corresponding to the length of the word
int points(string str) {
    if (str.length() >= 4)
        return str.length() - 3;
    return 0;
}

// checking to make sure the coordinates of the position are on the board
bool inBounds(Vector<int> pos, Grid<char>& board)
{
    if (pos.get(0) >= 0 && pos.get(0) < board.numRows())
        if (pos.get(1) >= 0 && pos.get(1) < board.numCols())
            return true;
    return false;
}

// adding the data within two coordinate vectors togethers
Vector<int> combineCords(Vector<int> a, Vector<int> b)
{
    return {a.get(0) + b.get(0), a.get(1) + b.get(1)};
}

// recursive function that maps out all the possible words on the board from a starting point
int calculateWords(Grid<char>& board, Lexicon& lex, Vector<int> pos, Set<Vector<int>>& prevPos, string word, Set<string>& usedWords)
{
    // base case to see if the tree is leading no where
    if (!lex.containsPrefix(word))
        return 0;
    // checking to see if such word is a real english word
    if (lex.contains(word)) {
        usedWords.add(word);
    }

    // mapping out all the future possible moves
    Vector<Vector<int>> possibleMoves = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

    // looping through the possible moves from a point, we check if it's a move we should make. If not, the loop backtracks
    for (const Vector<int> & delta : possibleMoves) {
            if (inBounds(combineCords(delta, pos), board) && !prevPos.contains(combineCords(delta, pos))) {
                prevPos.add(combineCords(delta, pos));
                word += board[delta.get(0)+pos.get(0)][delta.get(1)+pos.get(1)];
                calculateWords(board, lex, combineCords(delta, pos), prevPos, word, usedWords);
                word.erase(word.length()-1);
                prevPos.remove(combineCords(delta, pos));
            }
    }
    return 0;
}

/*
 * Wrapper function to call the main recursive function
 */
int scoreBoard(Grid<char>& board, Lexicon& lex) {

    Set<string> alreadyUsed;

    int sum = 0;

    // loop through all the grid locations and call calculate words
    for (int x = 0; x < board.numRows(); x ++) {
        for (int y = 0; y < board.numCols(); y++) {
            Set<Vector<int>> prevPositions = {{x, y}};
            calculateWords(board, lex, {x, y}, prevPositions, "" + to_string(board[x][y]), alreadyUsed);
        }
    }

    // tallying up the total points by finding all the scoring words in the set
    while (alreadyUsed.size() > 0)
    {
        sum += points(alreadyUsed.first());
        alreadyUsed.remove(alreadyUsed.first());
    }
    return sum;




    return 0;
}

/* * * * * * Test Cases * * * * * */

/* Test helper function to return shared copy of Lexicon. Use to
 * avoid (expensive) re-load of word list on each test case. */
static Lexicon& sharedLexicon() {
    static Lexicon lex("res/EnglishWords.txt");
    return lex;
}


PROVIDED_TEST("Load shared Lexicon, confirm number of words") {
    Lexicon lex = sharedLexicon();
    EXPECT_EQUAL(lex.size(), 127145);
}

PROVIDED_TEST("Test point scoring") {
    EXPECT_EQUAL(points("and"), 0);
    EXPECT_EQUAL(points("quad"), 1);
    EXPECT_EQUAL(points("quint"), 2);
    EXPECT_EQUAL(points("sextet"), 3);
    EXPECT_EQUAL(points("seventh"), 4);
    EXPECT_EQUAL(points("supercomputer"), 10);
}


PROVIDED_TEST("Test scoreBoard, board contains no words, score of zero") {
    Grid<char> board = {{'B','C','D','F'}, //no vowels, no words
                        {'G','H','J','K'},
                        {'L','M','N','P'},
                        {'Q','R','S','T'}};
    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), 0);
}

STUDENT_TEST("Simpler Test") {
    Grid<char> board = {{'R','A'},
                        {'R','E'}};
    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), 2);
}

PROVIDED_TEST("Test scoreBoard, board contains one word, scorre of 1") {
    Grid<char> board = {{'C','_','_','_'},
                        {'Z','_','_','_'},
                        {'_','A','_','_'},
                        {'_','_','R','_'}};
    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), 1);
}


PROVIDED_TEST("Test scoreBoard, alternate paths for same word, still score of 1") {
    Grid<char> board = {{'C','C','_','_'},
                        {'C','Z','C','_'},
                        {'_','A','_','_'},
                        {'R','_','R','_'}};
    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), 1);
}


PROVIDED_TEST("Test scoreBoard, small number of words in corner of board") {
    Grid<char> board = {{'L','I','_','_'},
                        {'M','E','_','_'},
                        {'_','S','_','_'},
                        {'_','_','_','_'}};
    Set<string> words = {"SMILE", "LIMES", "MILES", "MILE", "MIES", "LIME", "LIES", "ELMS", "SEMI"};

    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()),  2 + 2 + 2 + 1 + 1 + 1 + 1 + 1 + 1);
}

PROVIDED_TEST("Test scoreBoard, full board, small number of words") {
    Grid<char> board = {{'E','Z','R','R'},
                        {'O','H','I','O'},
                        {'N','J','I','H'},
                        {'Y','A','H','O'}};
    Set<string> words = { "HORIZON", "OHIA", "ORZO", "JOHN", "HAJI"};
    int nPoints = 0;
    for (string word: words) {
        nPoints += points(word);
    }
    EXPECT_EQUAL(nPoints, 4 + 1 + 1 + 1 + 1);
    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), nPoints);
}

PROVIDED_TEST("Test scoreBoard, full board, medium number of words") {
    Grid<char> board = {{'O','T','H','X'},
                        {'T','H','T','P'},
                        {'S','S','F','E'},
                        {'N','A','L','T'}};

    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), 76);
}

PROVIDED_TEST("Test scoreBoard, full board, large number of words") {
    Grid<char> board = {{'E','A','A','R'},
                        {'L','V','T','S'},
                        {'R','A','A','N'},
                        {'O','I','S','E'}};

    EXPECT_EQUAL(scoreBoard(board, sharedLexicon()), 234);
}


