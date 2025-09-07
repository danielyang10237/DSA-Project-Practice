/*
 * Daniel Yang
 * Balanced
 */
#include <iostream>    // for cout, endl
#include <string>      // for string class
#include "recursion.h"
#include "SimpleTest.h"

using namespace std;

/*
 * Uses recursion to check if the first element should be included in the result. The function then calls itself and passes the remaining string
 */
string operatorsFrom(string str) {

    if (str.length() == 0)
        return "";
    else if (str[0] == '{' || str[0] == '}' || str[0] == '(' || str[0] == ')' || str[0] == '[' || str[0] == ']')
        return str[0] + operatorsFrom(str.substr(1));
    return operatorsFrom(str.substr(1));
}

/*
 * This function takes in a string and finds and removes a closed operator before calling itself again with the remaining string
 */
bool operatorsAreMatched(string ops) {

    if (ops.length() == 0)
        return true;
    else if (ops.find("()") != string::npos)
        return operatorsAreMatched(ops.erase(ops.find("()"), 2));
    else if (ops.find("[]") != string::npos)
        return operatorsAreMatched(ops.erase(ops.find("[]"), 2));
    else if (ops.find("{}") != string::npos)
        return operatorsAreMatched(ops.erase(ops.find("{}"), 2));

    return false;
}

/*
 * The isBalanced function assumes correct implementation of
 * the above two functions operatorsFrom and operatorsMatch.
 * It uses operatorsFrom to extract the operator characters
 * from the input string and then confirms that those
 * operators are balanced by using operatorsMatch.
 * You should not modify the provided code in the isBalanced
 * function.  If the previous two functions have been implemented
 * correctly, the provided isBalanced will correctly report whether
 * the input string has balanced bracketing operators.
 */
bool isBalanced(string str) {
    string ops = operatorsFrom(str);
    return operatorsAreMatched(ops);
}


/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("operatorsFrom on simple example") {
    EXPECT_EQUAL(operatorsFrom("vec[3]"), "[]");
}

// student test to in a more complicated string
STUDENT_TEST("operatorsFrom on complex example") {
    EXPECT_EQUAL(operatorsFrom("{{#gs)edsg(<]fdsf[g(q234(f[[}{"), "{{)(][(([[}{");
}

// student test to just special brackets
STUDENT_TEST("operatorsFrom on just brackets") {
    EXPECT_EQUAL(operatorsFrom("({[]})"), "({[]})");
}

// student test to in final empty string
STUDENT_TEST("operatorsFrom on only character example") {
    EXPECT_EQUAL(operatorsFrom("asgte"), "");
}

PROVIDED_TEST("operatorsAreMatched on simple example") {
    EXPECT(operatorsAreMatched("{}"));
}

PROVIDED_TEST("isBalanced on example from writeup") {
    string example ="int main() { int x = 2 * (vec[2] + 3); x = (1 + random()); }";
    EXPECT(isBalanced(example));
}

PROVIDED_TEST("isBalanced on non-balanced examples from writeup") {
    EXPECT(!isBalanced("( ( [ a ] )"));
    EXPECT(!isBalanced("3 ) ("));
    EXPECT(!isBalanced("{ ( x } y )"));
}

// student test cases for isBalanced
STUDENT_TEST("more student isBalanced test cases") {
    EXPECT(!isBalanced("( gsdg(sfs [ a ] sgds) {"));
    EXPECT(operatorsAreMatched("{([])}"));
    EXPECT(!isBalanced("{"));
}
