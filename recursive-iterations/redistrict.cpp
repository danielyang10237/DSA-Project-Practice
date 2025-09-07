/*
 * Daniel Yang
 * CS 106b
 */
#include <iostream>    // for cout, endl
#include <string>      // for string class
#include "backtracking.h"
#include "grid.h"
#include "gridgraphics.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

// This function finds the sum of all the population locations in a range defined for a grid
int subgridSum(Grid<int>& g, GridLocationRange range) {
    int sum = 0;
    // loop through the grid within the grid locations provided
    for (GridLocation pop : range) {
        //add up the population in each location before returning
        sum += g[pop];
    }
    return sum;
}

// splits the range into two horizontally by defining the new range for each half
void divideHorizontal(GridLocationRange range, int topEndRow, GridLocationRange& top, GridLocationRange& bottom) {
    top = GridLocationRange(range.startRow(), range.startCol(), topEndRow, range.endCol());
    bottom = GridLocationRange(topEndRow+1, range.startCol(), range.endRow(), range.endCol());
}

// splits the range into two vertically by defining the new range for each half
void divideVertical(GridLocationRange range, int leftEndCol, GridLocationRange& left, GridLocationRange& right) {
    left = GridLocationRange(range.startRow(), range.startCol(), range.endRow(), leftEndCol);
    right = GridLocationRange(range.startRow(), leftEndCol+1, range.endRow(), range.endCol());
}

// recursive function to find if it's possible to divide the region into sections of equal population
bool redistrict(Grid<int>& populationGrid, GridLocationRange subGrid, int districtPop) {

    // checking if the district reaches target population
    if(subgridSum(populationGrid, subGrid) == districtPop)
        return true;
    // pruning to make sure the section could be divided into further districts
    if (subgridSum(populationGrid, subGrid) % districtPop != 0) // potential issue here with truncating
        return false;

    // loop through all the possible divison horizontally across the range
    GridLocationRange upper;
    GridLocationRange lower;
    for (int x = 0; x < subGrid.endRow(); x ++)
    {
        divideHorizontal(subGrid, x, upper, lower);
        if (redistrict(populationGrid, upper, districtPop) && redistrict(populationGrid, lower, districtPop))
            return true;
    }

    // loop through all the possible divison vertically across the range
    GridLocationRange left;
    GridLocationRange right;
    for (int x = 0; x < subGrid.endCol(); x ++)
    {
        divideVertical(subGrid, x, left, right);
        if (redistrict(populationGrid, left, districtPop) && redistrict(populationGrid, right, districtPop))
            return true;
    }

    return false;
}


/* Wrapper function that calls and sets up the recursive function
 */
bool canRedistrict(Grid<int>& populationGrid, int nDistricts) {

   //  we pass in all the parameters from the original complete population grid
    if (redistrict(populationGrid, populationGrid.locations(), subgridSum(populationGrid, populationGrid.locations()) / nDistricts))
        return true;

    return false;
}

/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("subgridSum sums values in grid range") {
    Grid<int> grid = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 10, 10} };
    GridLocationRange all = grid.locations();
    GridLocationRange firstColumn = GridLocationRange(0, 0, 3, 0);
    GridLocationRange bottomCorner = GridLocationRange(3, 2, 3, 2);

    EXPECT_EQUAL(subgridSum(grid, firstColumn), 22);
    EXPECT_EQUAL(subgridSum(grid, bottomCorner), 10);
    EXPECT_EQUAL(subgridSum(grid, all), 75);
}

PROVIDED_TEST("divide grid range horizontally, test using subgridSum") {
    Grid<int> grid = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 10, 10} };
    GridLocationRange all = grid.locations();
    GridLocationRange subrange1, subrange2;

    divideHorizontal(all, 0, subrange1, subrange2); // split first row from rest
    EXPECT_EQUAL(subgridSum(grid, subrange1), 6);
    EXPECT_EQUAL(subgridSum(grid, subrange2), 69);
}

PROVIDED_TEST("nevada example from writeup can be divided into 4 districts") {
    Grid<int> nevada = { {20, 31, 20},
                         { 5, 19, 30},
                         {25, 25, 25} };

    // initForPopulationGrid(nevada, true); // you can remove if not animating test case
    EXPECT(canRedistrict(nevada, 4));
}

PROVIDED_TEST("wyoming example from writeup cannot be divided into 2 districts") {
    Grid<int> wyoming = { {10, 15},
                          { 5, 10} };

    // initForPopulationGrid(wyoming, true); // you can remove if not animating test case
    EXPECT(!canRedistrict(wyoming, 2));
}


PROVIDED_TEST("medium-size animated example from writeup can be divided into 12 districts") {
    Grid<int> medium = { {10, 1,  2, 5, 1, 4},
                          {1, 1,  8, 2, 1, 7},
                          {9, 8, 10, 3, 3, 4},
                          {5, 2,  2, 8, 7, 3},
                          {2, 1,  1, 7, 1, 1} };
    // initForPopulationGrid(medium, false); // you can remove if not animating test case
    EXPECT(canRedistrict(medium, 12));
}

PROVIDED_TEST("large example can be divided into 25 districts") {
    Grid<int> large = { { 5,  2, 2,  1,  6, 4, 8, 2},
                        {10, 10, 2,  1,  3, 4, 2, 3},
                        { 1,  1, 4,  5,  1, 9, 1, 4},
                        { 9,  5, 5, 10, 10, 3, 3, 4},
                        { 3,  1, 1,  1,  2, 8, 6, 2},
                        { 2,  1, 1,  7,  3, 5, 1, 1},
                        { 1,  1, 2,  2,  7, 5, 1, 9},
                        { 4,  1, 2, 10,  1, 9, 5, 5} };
    // initForPopulationGrid(large, false); // you can remove if not animating test case
    EXPECT(canRedistrict(large, 25));
}

