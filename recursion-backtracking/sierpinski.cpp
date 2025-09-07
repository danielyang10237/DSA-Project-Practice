/*
 * Daniel Yang
 * cs 106b
 * Sierpinski
 */
#include <iostream>    // for cout, endl
#include "recursion.h"
#include "SimpleTest.h"
using namespace std;

/*
 * This function draws a filled, black triangle on the provided GWindow
 * that is defined by the corner GPoints one, two, and three. This
 * function has been provided for you and does not need to be modified.
 */
void fillBlackTriangle(GWindow& window, GPoint one, GPoint two, GPoint three) {
    window.setColor("black");
    window.fillPolygon( {one, two, three} );
}

/*
 * This function takes in and recursively draws triangles on a smaller and smaller scale
 */
int drawSierpinskiTriangle(GWindow& window, GPoint one, GPoint two, GPoint three, int order) {

    // we used order to keep track of when to stop the recursion and when to start drawing the triangles.
    // when order reaches the lowest level, we draw a triangle and increment the triangle count
    if (order == 0) {
        fillBlackTriangle(window, one, two, three);
        return 1;
    }
    else
    {
        // calculating the midpoints
        GPoint midpoint12 = GPoint((one.x + two.x)/2, (one.y + two.y)/2);
        GPoint midpoint13 = GPoint((one.x + three.x)/2, (one.y + three.y)/2);
        GPoint midpoint23 = GPoint((three.x + two.x)/2, (three.y + two.y)/2);

        //recursion for all three new triangles
        return drawSierpinskiTriangle(window, one, midpoint12, midpoint13, order -1) +
                drawSierpinskiTriangle(window, midpoint12, two, midpoint23, order -1) +
                drawSierpinskiTriangle(window, midpoint13, midpoint23, three, order -1);
    }
    return 0;

}


/* * * * * * Test Cases * * * * * */

/*
 * Do not modify the code beyond this line! There are no
 * unit tests for this problem. You should do all your testing
 * via the interactive demo.
 */

PROVIDED_TEST("Test fractal drawing interactively using graphical demo") {
    runInteractiveDemo();
}

