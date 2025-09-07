// Daniel Yang
// cs 106b
#include <iostream>
#include <fstream>
#include "error.h"
#include "filelib.h"
#include "grid.h"
#include "maze.h"
#include "mazegraphics.h"
#include "queue.h"
#include "set.h"
#include "stack.h"
#include "vector.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;


// This function checks the four possible adjacent squares to determine the set of possible moves. For each location, two if statements check to make sure
// the spot is within the bounds of the grid and if it's not a wall. If both if statements are satisfied, a new GridLocation is created and added to the
// the set.

Set<GridLocation> generateValidMoves(Grid<bool>& maze, GridLocation cur) {
    Set<GridLocation> neighbors;

    if (maze.inBounds(cur.row - 1, cur.col))
    {
        if (maze[cur.row-1][cur.col])
        {
            neighbors.add(GridLocation(cur.row - 1, cur.col));
        }
    }
    if (maze.inBounds(cur.row + 1, cur.col))
    {
        if (maze[cur.row+1][cur.col])
        {
            neighbors.add(GridLocation(cur.row + 1, cur.col));
        }
    }
    if (maze.inBounds(cur.row, cur.col - 1))
    {
        if (maze[cur.row][cur.col - 1])
        {
            neighbors.add(GridLocation(cur.row, cur.col - 1));
        }
    }
    if (maze.inBounds(cur.row, cur.col + 1))
    {
        if (maze[cur.row][cur.col + 1])
        {
            neighbors.add(GridLocation(cur.row , cur.col + 1));
        }
    }

    return neighbors;
}

// Three if statemetns check if the path in the parameters is empty, or if the path doesnt start at 0,0 or
// doesnt end correctly based off the maze paramenter dimensions. for each location in the path reached
// through a for loop, the location is stored so it won't be used again and checked to make sure it was
// a valid move from the previous step. If everything in the path is correct, no error will be thrown
void validatePath(Grid<bool>& maze, Vector<GridLocation>& path) {

    if (path.isEmpty()) {
        error("Path is empty!");
    }

    if (path.get(0).col != 0 || path.get(0).row != 0)
    {
        error("Path doesn't start at top left!");
    }

    if (path.get(path.size()-1).col != maze.numCols() -1 || path.get(path.size()-1).row != maze.numRows() -1)
    {
        error("Path doesn't end at lower right!");
    }

    Set<GridLocation> prevMoves = {{0,0}};
    GridLocation gl = {0,0};
    Set<GridLocation> validMoves = generateValidMoves(maze, gl);


    for (int i = 1; i < path.size(); i++)
    {
        if (validMoves.contains(path.get(i)))
        {
            if (!prevMoves.contains(path.get(i)))
            {
                gl = path.get(i);
                prevMoves.add(gl);
                validMoves = generateValidMoves(maze, gl);
            }
            else
            {
                error("location was repeated!");
            }
        }
        else
        {
            error("was not a valid move!");
        }
    }

}

// Determines if the last element of path is the bottom right corner of maze
bool isEnd(Vector<GridLocation>& path, Grid<bool>& maze)
{
    if (path.get(path.size()-1).col == maze.numCols() - 1 && path.get(path.size()-1).row == maze.numRows() - 1)
        return true;
    return false;
}

/* This function takes in a maze parameter to find the shortest distance through the maze.
 * */
Vector<GridLocation> solveMazeBFS(Grid<bool>& maze) {
    /* The funciton creates a new vector to store every location in a path and a queue of every possible path through
     * the maze. The first location on the path is 0,0. */
    Vector<GridLocation> path;
    Queue<Vector<GridLocation>> allPaths;

    drawMaze(maze);

    path = {{0, 0}};
    allPaths.enqueue(path);

    // We use a while loop to check if the first path reached the end of the maze.
    while (allPaths.size() != 0)
    {
        Vector<GridLocation> currentPath = allPaths.dequeue();
        highlightPath(currentPath, "blue", 2);

        if (isEnd(currentPath, maze))
            return currentPath;

        GridLocation lastLoc = currentPath.get(currentPath.size() -1);
        Set<GridLocation> validMoves = generateValidMoves(maze, lastLoc);

        /* Using a for loop and an if statement, we check to make sure all of the valid moves from the end of the
         * currentPath don't repeat locations from previous moves. */
        for (int i = 0; i < currentPath.size(); i++)
        {
            if (validMoves.contains(currentPath.get(i)))
            {
                validMoves.remove(currentPath.get(i));
            }
        }

        /* Then looping through the potential valid moves, we create a new path with the possible next location
        attached to the end. We then enqueue the new path back into all Paths*/
        for (const auto & valid_move : validMoves)
        {
            Vector<GridLocation> newPath = currentPath;
            newPath.add(valid_move);
            allPaths.enqueue(newPath);
        }
    }

    cout << "something went wrong" << endl;

    return path;
}

/* This function takes in a maze parameter to find one solution to the maze using DFS
 * */
Vector<GridLocation> solveMazeDFS(Grid<bool>& maze) {
    /* The funciton creates a new vector to store every location in a path and a stack of every possible path through
     * the maze. The first location on the path is 0,0. */
    Vector<GridLocation> path;
    Stack<Vector<GridLocation>> allPaths;

    drawMaze(maze);

    path = {{0, 0}};
    allPaths.push(path);

    // We use a while loop to check if the last path on the stack reached the end of the maze.
    while (allPaths.size() != 0)
    {
        Vector<GridLocation> currentPath = allPaths.pop();
        highlightPath(currentPath, "blue", 2);

        if (isEnd(currentPath, maze))
            return currentPath;

        GridLocation lastLoc = currentPath.get(currentPath.size() -1);
        Set<GridLocation> validMoves = generateValidMoves(maze, lastLoc);

        /* Using a for loop and an if statement, we check to make sure all of the valid moves from the end of the
         * currentPath don't repeat locations from previous moves. */
        for (int i = 0; i < currentPath.size(); i++)
        {
            if (validMoves.contains(currentPath.get(i)))
            {
                validMoves.remove(currentPath.get(i));
            }
        }

        /* Then looping through the potential valid moves, we create a new path with the possible next location
        attached to the end. We then push the new path back into allPaths */
        for (const auto & valid_move : validMoves)
        {
            Vector<GridLocation> newPath = currentPath;
            newPath.add(valid_move);
            allPaths.push(newPath);
        }

    }

    cout << "something went wrong" << endl;

    return path;
}

/*
 * The given readMazeFile function correctly reads a well-formed
 * maze from a file.
 *
 * This provided function is fully correct. You do not need to change
 * any of the code in this function.
 */
void readMazeFile(string filename, Grid<bool>& maze) {
    /* The following code reads data from the file into a Vector
     * of strings representing the lines of the file.
     */
    ifstream in;

    if (!openFile(in, filename))
        error("Cannot open file named " + filename);

    Vector<string> lines;
    readEntireFile(in, lines);

    /* Now that the file data has been read into the Vector, populate
     * the maze grid.
     */
    int numRows = lines.size();        // rows is count of lines
    int numCols = lines[0].length();   // cols is length of line
    maze.resize(numRows, numCols);     // resize grid dimensions

    for (int r = 0; r < numRows; r++) {
        if (lines[r].length() != numCols) {
            error("Maze row has inconsistent number of columns");
        }
        for (int c = 0; c < numCols; c++) {
            char ch = lines[r][c];
            if (ch == '@') {        // wall
                maze[r][c] = false;
            } else if (ch == '-') { // corridor
                maze[r][c] = true;
            } else {
                error("Maze location has invalid character: '" + charToString(ch) + "'");
            }
        }
    }
}

/* The given readSolutionFile correctly reads a path from a file.
 *
 * This provided function is fully correct. You do not need to change
 * any of the code in this function.
 */
void readSolutionFile(string filename, Vector<GridLocation>& soln) {
    ifstream in;

    if (!openFile(in, filename)) {
        error("Cannot open file named " + filename);
    }

    if (!(in >> soln)) {// if not successfully read
        error("Maze solution did not have the correct format.");
    }
}


/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("generateValidMoves on location in the center of 3x3 grid with no walls") {
    Grid<bool> maze = {{true, true, true},
                       {true, true, true},
                       {true, true, true}};
    GridLocation center = {1, 1};
    Set<GridLocation> expected = {{0, 1}, {1, 0}, {1, 2}, {2, 1}};


    EXPECT_EQUAL(generateValidMoves(maze, center), expected);
}

PROVIDED_TEST("generateValidMoves on location on the side of 3x3 grid with no walls") {
    Grid<bool> maze = {{true, true, true},
                       {true, true, true},
                       {true, true, true}};
    GridLocation side = {0, 1};
    Set<GridLocation> expected = {{0, 0}, {0, 2}, {1, 1}};

    EXPECT_EQUAL(generateValidMoves(maze, side), expected);
}

PROVIDED_TEST("generateValidMoves on corner of 2x2 grid with walls") {
    Grid<bool> maze = {{true, false},
                       {true, true}};
    GridLocation corner = {0, 0};
    Set<GridLocation> expected = {{1, 0}};

    EXPECT_EQUAL(generateValidMoves(maze, corner), expected);
}

// Additional student tests to test the generateValidMoves Function
STUDENT_TEST("generateValidMoves in middle of 3x3 grid with perimeter walls") {
    Grid<bool> maze = {{false, false, false},
                       {false, true, false},
                       {false, false, false}};
    GridLocation middle = {1, 1};
    Set<GridLocation> expected = {};

    EXPECT_EQUAL(generateValidMoves(maze, middle), expected);
}

STUDENT_TEST("generateValidMoves in but out of bounds") {
    Grid<bool> maze = {{false, false, false},
                       {false, true, false},
                       {false, false, false}};
    GridLocation middle = {4, 4};
    Set<GridLocation> expected = {};

    EXPECT_EQUAL(generateValidMoves(maze, middle), expected);
}

STUDENT_TEST("generateValidMoves in all walls") {
    Grid<bool> maze = {{false, false, false},
                       {false, false, false},
                       {false, false, false}};

    GridLocation side = {1, 1};
    Set<GridLocation> expected = {};


    EXPECT_EQUAL(generateValidMoves(maze, side), expected);
}

// student tests for the validatePath function

STUDENT_TEST("validatePath on wrong starting point") {
    Grid<bool> maze = {{true, false},
                       {true, true}};
    Vector<GridLocation> soln = { {0 ,0}, {1, 0}, {1, 1} };

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

//provided tests again
PROVIDED_TEST("validatePath on correct solution, hand-constructed maze") {
    Grid<bool> maze = {{true, false},
                       {true, true}};
    Vector<GridLocation> soln = { {0 ,0}, {1, 0}, {1, 1} };

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

PROVIDED_TEST("validatePath on correct solution read from file, medium maze") {
    Grid<bool> maze;
    Vector<GridLocation> soln;
    readMazeFile("res/5x7.maze", maze);
    readSolutionFile("res/5x7.soln", soln);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}


PROVIDED_TEST("validatePath on invalid path should raise error") {
    Grid<bool> maze = {{true, false},
                       {true, true},
                       {true, true}};
    Vector<GridLocation> not_end_at_exit = { {0, 0}, {1, 0}, {2, 0} };
    Vector<GridLocation> not_begin_at_entry = { {1, 1}, {2, 1} };
    Vector<GridLocation> go_through_wall = { {0 ,0}, {0, 1}, {1, 1}, {2, 1} };

    EXPECT_ERROR(validatePath(maze, not_end_at_exit));
    EXPECT_ERROR(validatePath(maze, not_begin_at_entry));
    EXPECT_ERROR(validatePath(maze, go_through_wall));
}

//student test for validatePath

PROVIDED_TEST("validatePath on invalid path should raise error") {
    Grid<bool> maze = {{true, true, false},
                       {true, true, true},
                       {false, false, true}};
    Vector<GridLocation> works = { {0, 0}, {0, 1}, {1, 1}, {1, 2}, {2, 2} };
    Vector<GridLocation> loop = { {0, 0}, {0, 1}, {1, 1}, {1, 0}, {0, 0}, {2, 2} };
    Vector<GridLocation> jumpsAround = { {0 ,0}, {1, 1}, {1, 1}, {2, 2} };

    EXPECT_NO_ERROR(validatePath(maze, works));
    EXPECT_ERROR(validatePath(maze, loop));
    EXPECT_ERROR(validatePath(maze, jumpsAround));
}


PROVIDED_TEST("solveMazeBFS on file 5x7") {
    Grid<bool> maze;
    readMazeFile("res/5x7.maze", maze);
    Vector<GridLocation> soln = solveMazeBFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

PROVIDED_TEST("solveMazeDFS on file 21x23") {
    Grid<bool> maze;
    readMazeFile("res/21x23.maze", maze);
    Vector<GridLocation> soln = solveMazeDFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}


