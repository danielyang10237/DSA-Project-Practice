/*
 * Daniel Yang
 * Ballots
 */
#include "recursion.h"
#include "SimpleTest.h"
using namespace std;

/*
 * The base case checks if theres only one possible ordering remaining and returns one. The recusion occurs by taking
 * one ballot from both a and b and creating a branch for each new ballot.
 */
int countAllOrderings(int a, int b) {

    if (a == 0 || b == 0)
        return 1;
    else {
        return countAllOrderings(a, b - 1) + countAllOrderings(a - 1, b);
    }
    return 0;
}

/*
 * The base case checks if theres only one possible ordering remaining and returns one. Another if statement is put
 * in the recursion case. If theres a difference of 2 or more between a and b, one ballot is counted from both
 * because a will still be in the lead. Otherwise, one ballot from B is taken and counted
 */
int countGoodOrderings(int a, int b) {

    if (a == 0 || b == 0)
        return 1;
    else {
        if (a - b > 1)
            return countGoodOrderings(a, b - 1) + countGoodOrderings(a - 1, b);
        return countGoodOrderings(a, b - 1) ;
    }
    return 0;
}

/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("countAllOrderings, two A one B") {
   EXPECT_EQUAL(countAllOrderings(2, 1), 3);
}

STUDENT_TEST("countAllOrderings, two A two B") {
   EXPECT_EQUAL(countAllOrderings(2, 2), 6);
}

STUDENT_TEST("countAllOrderings, three A one B") {
   EXPECT_EQUAL(countAllOrderings(3, 2), 10);
}

PROVIDED_TEST("countGoodOrderings, two A one B") {
   EXPECT_EQUAL(countGoodOrderings(2, 1), 1);
}

STUDENT_TEST("countGoodOrderings, three A two B") {
   EXPECT_EQUAL(countGoodOrderings(3, 2), 2);
}
/* three A two B all possibilities
 * BBAAA
 * BABAA
 * BAABA
 * BAAAB
 * ABBAA
 * ABABA
 * ABAAB
 * AABBA
 * AABAB
 * AAABB
 *
 * good counting possibilities
 * AABAB
 * AAABB
 *
 * */

// Student test for Bertrand's Theorem
STUDENT_TEST("testing with Bertrands Theorem") {
    for (int a = 0; a < 15; a++)
    {
        for (int b = 0; b < a; b++)
        {
            EXPECT_EQUAL(countGoodOrderings(a, b) / countAllOrderings(a, b), (a - b)/(a + b));
        }
    }
}
