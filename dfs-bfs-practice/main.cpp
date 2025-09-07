#include <iostream>
#include "console.h"
#include "SimpleTest.h"
#include "maze.h"
#include "search.h"
using namespace std;

// You are free to edit the main in any way that works
// for your testing/debugging purposes.
// We will supply our main() during grading
/*
void generateAllSequences(int length, Vector<string>& allSequences, string sequence) {
// base case: this sequence is full-length and ready to add
    if (sequence.size() == length) {
        allSequences.add(sequence);
        return;
}
    // recursive cases: add H or T and continue
sequence += "H";
generateAllSequences(length, allSequences, sequence); sequence.erase(sequence.size() - 1);
sequence += "T";
generateAllSequences(length, allSequences, sequence);
}
*/
int main() {

    Map<string, int> testing = {{"hi", 8}, {"lol", 9}};
    testing.put("hi", 9);
    cout << testing << endl;

    /* if (runSimpleTests(SELECTED_TESTS)) {
        return 0;
    }

    /*
    Grid<bool> maze;
    readMazeFile("res/21x23.maze", maze);
    solveMazeBFS(maze);

    // searchEngine("res/website.txt");

    Vector<string> test;
    generateAllSequences(0, test, "");
    for (int i = 0; i < test.size(); i++)
    {
      cout << test.get(i) << " " << endl;
    }

    cout << endl << "All done!" << endl;
    */
    return 0;
}


// Do not remove or edit below this line. It is here to confirm that your code
// conforms to the expected function prototypes needed for grading
void confirmFunctionPrototypes() {
    Grid<bool> g;
    GridLocation loc;
    Set<GridLocation> set;
    Vector<GridLocation> path;
    string str;

    set = generateValidMoves(g, loc);
    validatePath(g, path);
    readMazeFile(str, g);
    readSolutionFile(str, path);
    path = solveMazeBFS(g);
    path = solveMazeDFS(g);

    Set<string> strset;
    Map<std::string, Set<std::string>> map;
    str = cleanToken(str);
    strset = gatherTokens(str);
    buildIndex(str, map);
    strset = findQueryMatches(map, str);
    searchEngine(str);
}
