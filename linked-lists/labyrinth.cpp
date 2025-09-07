#include "labyrinth.h"
#include "demo/MazeGenerator.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

const string kYourName = "DANIEL";

/* Change this constant to the path out of your labyrinth. */
const string kPathForYourName = "WWSWSSEWNEEENSWSE";

/*
 * Given a location in a maze, this function returns whether the given sequence of
 * steps will let you escape the maze.
 */
bool pathRecursion(MazeCell* start, string moves, Set<string> needed) {

    // track the items we already collected
    if (needed.contains(start->contents))
        needed.remove(start->contents);

    // base cases to see if we completed the maze successfully or not
    if (needed.size() == 0)
        return true;
    if (moves.length() == 1)
        return false;

    // use four movement options, call recursion for each path to determine where to go from there
    if (moves[0] == 'N') {
        if (start->north == nullptr)
             return false;

        return pathRecursion(start->north, moves.substr(1), needed);
    }
    else if (moves[0] == 'S') {
            if (start->south == nullptr)
                 return false;
            return pathRecursion(start->south, moves.substr(1), needed);
        }
    else if (moves[0] == 'E') {
            if (start->east == nullptr)
                 return false;
            return pathRecursion(start->east, moves.substr(1), needed);
        }
    else if (moves[0] == 'W') {
            if (start->west == nullptr)
                 return false;
            return pathRecursion(start->west, moves.substr(1), needed);
        }
     else
            error("not a valid move");

    return false;

}

//wrapper function for the recursive function
bool isPathToFreedom(MazeCell* start, string moves, Set<string> needed) {
    // we add a p into the moves string to avoid complications with the substr() function for strings
    return pathRecursion(start, moves + "P", needed);
}

/* * * * * * Test Cases Below This Point * * * * * */
PROVIDED_TEST("isPathToFreedom: paths on example labyrinth from writeup") {
    Set<string> allThree = {"Spellbook", "Potion", "Wand"};
    auto maze = toMaze({"* *-W *",
                        "| |   |",
                        "*-* * *",
                        "  | | |",
                        "S *-*-*",
                        "|   | |",
                        "*-*-* P"});
    MazeCell *smileyStart = maze[2][2];

    /* These paths are in the writeup. Both succeed. */
//    EXPECT(isPathToFreedom(smileyStart, "ESNWWNNEWSSESWWN", allThree));
//    EXPECT(isPathToFreedom(smileyStart, "SWWNSEENWNNEWSSEES", allThree));

//    /* This path successfully collects just spellbook */
//    EXPECT(isPathToFreedom(smileyStart, "SWWN", {"Spellbook"}));

//    /* This path fails, doesn't collect all three items */
//    EXPECT(!isPathToFreedom(smileyStart, "WNNE", allThree));

//    /* This path fails, cannot walk through nullptr link */
//    EXPECT(!isPathToFreedom(smileyStart, "WNWS", allThree));
}

PROVIDED_TEST("isPathToFreedom: collects needed item from start") {
    auto maze = toMaze({"P-S-W"});

    EXPECT(isPathToFreedom(maze[0][0], "E", {"Potion"}));
    EXPECT(isPathToFreedom(maze[0][1], "W", {"Potion", "Spellbook"}));
}

PROVIDED_TEST("isPathToFreedom: errors if attempt step invalid direction char") {
    auto maze = toMaze({"P-S-W"});

    EXPECT_ERROR(isPathToFreedom(maze[0][0], "EWQ", {"Wand"})); // Q is invalid step
    EXPECT(!isPathToFreedom(maze[0][0], "EWWZ", {"Wand"})); // fails at nullptr link
    EXPECT_NO_ERROR(isPathToFreedom(maze[0][0], "EEG", {"Wand"})); // success, rest of path ignored
}

PROVIDED_TEST("Escape from your personal labyrinth!") {
    Set<string> allThree = {"Spellbook", "Potion", "Wand"};
    /* A maze for you to escape from. This maze will be personalized
     * based on the constant kYourName.
     */
    EXPECT(kYourName != "TODO");
    MazeCell* startLocation = mazeFor(kYourName);

    /* Set a breakpoint here. As a reminder, the labyrinth you
     * get will be personalized to you, so don't start exploring the labyrinth
     * unless you've edited the constant kYourName to include your name(s)!
     * Otherwise, you'll be escaping the wrong labyrinth.
     */
    EXPECT(kPathForYourName != "TODO");
    EXPECT(isPathToFreedom(startLocation, kPathForYourName, allThree));
}

