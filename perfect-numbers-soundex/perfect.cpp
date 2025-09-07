/*
 * Daniel Yang
 * I learned how to effectively use multiple test cases to ensure my code works as intended.
 * I also learned my macbook pro processes the perfect integer more than twice as fast as my old macbook air
 * I also play guitar
 */
#include "console.h"
#include <iostream>
#include "SimpleTest.h"
using namespace std;


long divisorSum(long n) {
    long total = 0;
    for (long divisor = 1; divisor < n; divisor++) {
        if (n % divisor == 0) {
            total += divisor;
        }
    }
    return total;
}


bool isPerfect(long n) {
    return (n != 0) && (n == divisorSum(n));
}

void findPerfects(long stop) {
    for (long num = 1; num < stop; num++) {
        if (isPerfect(num)) {
            cout << "Found perfect number: " << num << endl;
        }
        if (num % 10000 == 0) cout << "." << flush; // progress bar
    }
    cout << endl << "Done searching up to " << stop << endl;
}

/* This function takes in a number then determines all the divisable factors that multiply into that funmber between 1 and the square root of such number.
 * The funciton then returns the sum of the divisors and their complements that multiply to the original number
 */
long smarterSum(long n) {
    long total = 0;
    for (long divisor = 1; divisor < sqrt(n); divisor++) {
        if (n % divisor == 0) {
            total += divisor;
            if (divisor != 1)
            {
                long complement = n / divisor;
                total += complement;
            }
        }
    }
    return total;
}

/*
 * This function makes sure the input is not zero and determines whether or not a number is perfect by seeing of the number is equal to the sum of its divisors
 */
bool isPerfectSmarter(long n) {
     return (n != 0) && (n == smarterSum(n));;
}

/* This funciton finds all the perfect number between 1 and the input number. If a perfect number is found, the computer will print it out. Every 10000 numbers
 * the computer sifts through, it will print a .
 */
void findPerfectsSmarter(long stop) {
    for (long num = 1; num < stop; num++) {
        if (isPerfectSmarter(num)) {
            cout << "Found perfect number: " << num << endl;
        }
        if (num % 10000 == 0) cout << "." << flush; // progress bar
    }
    cout << endl << "Done searching up to " << stop << endl;
}

/* This function loops through all the positive integers and raises 2 to its power. For each mutiple of 2, if the preceding number is odd, the function
 * will then calculate the resulting perfect number. The function stops the while loop when it has found enough perfect numbers equal to the input number.
 */
long findNthPerfectEuclid(long n) {
    int count = 1;
    int k = 1;
    double value = -99;
    while (count <= n)
    {
        k++;
        if (smarterSum(pow(2, k) - 1) == 1)
        {
            count++;
        }
    }
    return pow(2, k-1) * (pow(2, k) - 1);
}


/* * * * * * Test Cases * * * * * */

/* Note: Do not add or remove any of the PROVIDED_TEST tests.
 * You should add your own STUDENT_TEST tests below the
 * provided tests.
 */
/*
 PROVIDED_TEST("Confirm divisorSum of small inputs") {
    EXPECT_EQUAL(divisorSum(1), 0);
    EXPECT_EQUAL(divisorSum(6), 6);
    EXPECT_EQUAL(divisorSum(12), 16);
}

PROVIDED_TEST("Confirm 6 and 28 are perfect") {
    EXPECT(isPerfect(6));
    EXPECT(isPerfect(28));
}

PROVIDED_TEST("Confirm 12 and 98765 are not perfect") {
    EXPECT(!isPerfect(12));
    EXPECT(!isPerfect(98765));
}

PROVIDED_TEST("Test oddballs: 0 and 1 are not perfect") {
    EXPECT(!isPerfect(0));
    EXPECT(!isPerfect(1));
}

PROVIDED_TEST("Confirm 33550336 is perfect") {
    EXPECT(isPerfect(33550336));
}

PROVIDED_TEST("Time trial of findPerfects on input size 1000") {
    TIME_OPERATION(1000, findPerfects(1000));
}


*/

// Following is to make sure the output from the smarter perfect number finder and the normal perfect number finder matches each other
STUDENT_TEST("Comparison trial between smarter and normal functions") {
        EXPECT_EQUAL(smarterSum(35), divisorSum(35));
}

// Following are tests used to verify question nine
STUDENT_TEST("Find 3rd Euclid") {
         EXPECT_EQUAL(496, findNthPerfectEuclid(3));
}

STUDENT_TEST("Find 1st Euclid") {
         EXPECT_EQUAL(6, findNthPerfectEuclid(1));
}

STUDENT_TEST("Find 5th Euclid") {
         EXPECT_EQUAL(33550336, findNthPerfectEuclid(5));
}

STUDENT_TEST("Find 4th Euclid") {
         EXPECT_EQUAL(8128, findNthPerfectEuclid(4));
}

STUDENT_TEST("Expect 4th Euclid") {
    EXPECT(isPerfect(findNthPerfectEuclid(4)));
}


// following are test cases used to measure the speed of the smarter perfect number finding functions
STUDENT_TEST("Time trial of findPerfects for negative numbers") {
        TIME_OPERATION(35, findPerfectsSmarter(35));
}

STUDENT_TEST("Time trial of findPerfects for negative numbers") {
        TIME_OPERATION(1440000, findPerfectsSmarter(1440000));
}

STUDENT_TEST("Time trial of findPerfects for negative numbers") {
        TIME_OPERATION(2880000, findPerfectsSmarter(2880000));
}

STUDENT_TEST("Time trial of findPerfects for negative numbers") {
        TIME_OPERATION(5760000, findPerfectsSmarter(5760000));
}

STUDENT_TEST("Time trial of findPerfects for negative numbers") {
        TIME_OPERATION(11520000, findPerfectsSmarter(11520000));
}


// Test cases used to ensure the output between the smartersum and the original sum are the same
STUDENT_TEST("Comparison trial between smarter and normal functions") {
        EXPECT_EQUAL(smarterSum(35), divisorSum(35));
}

STUDENT_TEST("Comparison trial between smarter and normal functions") {
        EXPECT_EQUAL(smarterSum(0), divisorSum(0));
}

STUDENT_TEST("Comparison trial between smarter and normal functions") {
        EXPECT_EQUAL(smarterSum(-50), divisorSum(-50));
}

STUDENT_TEST("Comparison trial between smarter and normal functions") {
        EXPECT_EQUAL(smarterSum(50000), divisorSum(50000));
}


// test cases to find perfect numbers by doubling the input every time until it takes around 60 seconds to compute
STUDENT_TEST("Multiple time trials of findPerfects on increasing input sizes") {

    int smallest = 1000, largest = 8000;

    for (int size = smallest; size <= largest; size *= 2) {
        TIME_OPERATION(size, findPerfects(size));
    }

/* STUDENT_TEST("Multiple time trials of findPerfectsSmarter on increasing input sizes") {

    int smallest = 1440000, largest = 11520000;

    for (int size = smallest; size <= largest; size *= 2) {
        TIME_OPERATION(size, findPerfectsSmarter(size));
    }
} */

}
