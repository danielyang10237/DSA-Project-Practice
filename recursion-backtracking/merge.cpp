/*
 * Daniel Yang
 * Merge.cpp
 */
#include <iostream>    // for cout, endl
#include "queue.h"
#include "SimpleTest.h"
using namespace std;

/* Test helper to fill queue with sorted sequence */

/* Test helper to distribute elements of sorted sequence across k sequences,
   k is size of Vector */
void distribute(Queue<int> input, Vector<Queue<int>>& all) {
    while (!input.isEmpty()) {
        all[randomInteger(0, all.size()-1)].enqueue(input.dequeue());
    }
}

// function to check if queue is in order
bool checkOrder(Queue<int> q)
{
    while (q.size() > 1)
    {
        if (q.dequeue() > q.peek())
            return false;
    }
    return true;
}

/*
 * The funcitont takes in two queues as parameters. This function checks if both the queues are non empty. Then queues the smaller element into result
 */
Queue<int> binaryMerge(Queue<int> a, Queue<int> b) {

    if (!checkOrder(a))
        error("Queue is out of order");

    if (!checkOrder(b))
        error("Queue is out of order");

    Queue<int> result;

    while (!a.isEmpty() && !b.isEmpty())
    {
        if (a.peek() < b.peek())
            result.enqueue(a.dequeue());
        else
            result.enqueue(b.dequeue());
    }

    // if only one queue remains, we add the remaining elements into result
    while (!a.isEmpty())
        result.enqueue(a.dequeue());
    while (!b.isEmpty())
        result.enqueue(b.dequeue());

    return result;
}

Queue<int> naiveMultiMerge(Vector<Queue<int>>& all) {
    Queue<int> result;

    for (Queue<int>& q : all) {
        result = binaryMerge(q, result);
    }
    return result;
}

/*
 * The function naiveMultiMerge assumes you have a correctly working
 * binaryMerge function, which this function calls to iteratively
 * merge a collection of sequences, starting off with an empty sequence
 * and repeatedly merging in an additional sequence until all are merged.
 * The code below is provided to you is implemented correctly and you
 * should not need to modify it.
 */

/*
 * This function uses recursion by splitting the vector of queues into two smaller queues and calling the recMultiMerg function again
 */
Queue<int> recMultiMerge(Vector<Queue<int>>& all) {
    Queue<int> result;

    if (all.size() == 1)
        return all[0];
    else {
        Vector<Queue<int>> left = all.subList(0, all.size() / 2);
        Vector<Queue<int>> right = all.subList(all.size() / 2);
        return binaryMerge(recMultiMerge(left), recMultiMerge(right));
    }

    return result;
}


/* * * * * * Test Cases * * * * * */

Queue<int> createSequence(int size);
void distribute(Queue<int> input, Vector<Queue<int>>& all);

PROVIDED_TEST("binaryMerge, two short sequences") {
    Queue<int> a = {2, 4, 5};
    Queue<int> b = {1, 3, 3};
    Queue<int> expected = {1, 2, 3, 3, 4, 5};
    EXPECT_EQUAL(binaryMerge(a, b), expected);
    EXPECT_EQUAL(binaryMerge(b, a), expected);
}

// further testing of the binaryMerge function
STUDENT_TEST("binaryMerge, two long sequences") {
    Queue<int> a = {2, 4, 5, 5, 5, 6, 9, 10, 11, 23};
    Queue<int> b = {1, 3, 3, 3, 4, 5, 5, 5};
    Queue<int> expected = {1, 2, 3, 3, 3, 4, 4, 5, 5, 5, 5, 5, 5, 6, 9, 10, 11, 23};
    EXPECT_EQUAL(binaryMerge(a, b), expected);
    EXPECT_EQUAL(binaryMerge(b, a), expected);
}

STUDENT_TEST("binaryMerge, two long sequences") {
    Queue<int> a = {2, 4, 5, 3, 5};
    Queue<int> b = {1, 3};
    EXPECT_ERROR(binaryMerge(a, b));
}

STUDENT_TEST("binaryMerge, two long sequences") {
    Queue<int> a = {2, 4, 5, 7, 1};
    Queue<int> b = {5, 3};
    EXPECT_ERROR(binaryMerge(a, b));
}

STUDENT_TEST("Looping testing for binary search")
{
    int size = 100000;
    for (int i = 0; i < 4; i++)
    {
        Queue<int> a = {};
        Queue<int> b = {};
        for (int x = 1; x < size; x ++)
        {
            a.enqueue(x);
            b.enqueue(x);
        }
        TIME_OPERATION(size, binaryMerge(a, b));
        size *= 2;
    }
}

PROVIDED_TEST("naiveMultiMerge, small collection of short sequences") {
    Vector<Queue<int>> all = {{3, 6, 9, 9, 100},
                             {1, 5, 9, 9, 12},
                             {5},
                             {},
                             {-5, -5},
                             {3402}
                            };
    Queue<int> expected = {-5, -5, 1, 3, 5, 5, 6, 9, 9, 9, 9, 12, 100, 3402};
    EXPECT_EQUAL(naiveMultiMerge(all), expected);
}

// studnet tests for naiveMultiMerge
STUDENT_TEST("Testing for empty queues") {
    Vector<Queue<int>> all = {{},
                              {},
                              {}};
    Queue<int> expected = {};
    EXPECT_EQUAL(naiveMultiMerge(all), expected);
}

STUDENT_TEST("Testing for short queues") {
    Vector<Queue<int>> all = {{1},
                              {3, 5},
                              {-1, 5}};
    Queue<int> expected = {-1, 1, 3, 5, 5};
    EXPECT_EQUAL(naiveMultiMerge(all), expected);
}

STUDENT_TEST("Testing for same queues") {
    Vector<Queue<int>> all = {{1},
                              {1},
                              {1}};
    Queue<int> expected = {1, 1, 1};
    EXPECT_EQUAL(naiveMultiMerge(all), expected);
}

Queue<int> createSequence(int size) {
    Queue<int> q;
    for (int i = 0; i < size; i++) {
        q.enqueue(i);
    }
    return q;
}


STUDENT_TEST("Looping testing for naiveMultiMerge; keeping n fixed")
{
    int n = 500000;
    int numQs = 5;
    for (int x=0; x < 5; x++)
    {
        Vector<Queue<int>> list;
        for (int i = 0; i < numQs; i++)
        {
            list.add(createSequence(500000 / numQs));
        }
        numQs *= 2;
        TIME_OPERATION(n, naiveMultiMerge(list));
    }
}

STUDENT_TEST("Looping testing for naiveMultiMerge; keeping k fixed")
{
    int n = 50000;
    for (int x=0; x < 5; x++)
    {
        Vector<Queue<int>> list;
        for (int i = 0; i < 5; i++)
        {
            list.add(createSequence(n));
        }
        TIME_OPERATION(n, naiveMultiMerge(list));
        n *= 2;
    }
}

PROVIDED_TEST("recMultiMerge, compare to naiveMultiMerge") {
    int n = 20;
    Queue<int> input = createSequence(n);
    Vector<Queue<int>> all(n);
    distribute(input, all);
    EXPECT_EQUAL(recMultiMerge(all), naiveMultiMerge(all));
}

PROVIDED_TEST("Time binaryMerge operation") {
    int n = 1000000;
    Queue<int> a = createSequence(n);
    Queue<int> b = createSequence(n);
    TIME_OPERATION(a.size() + b.size(), binaryMerge(a, b));
}

PROVIDED_TEST("Time naiveMultiMerge operation") {
    int n = 11000;
    int k = n/10;
    Queue<int> input = createSequence(n);
    Vector<Queue<int>> all(k);
    distribute(input, all);
    TIME_OPERATION(input.size(), naiveMultiMerge(all));
}


STUDENT_TEST("Time recMultiMerge operation; varying k") {
    int n = 500000;
    int numQs = 5;
    for (int x=0; x < 5; x++)
    {
        Vector<Queue<int>> list;
        for (int i = 0; i < numQs; i++)
        {
            list.add(createSequence(500000 / numQs));
        }
        numQs *= 2;
        TIME_OPERATION(n, recMultiMerge(list));
    }
}


STUDENT_TEST("Testing recMultiMerge with looping; varying n") {
    int n = 50000;
    for (int x=0; x < 5; x++)
    {
        Vector<Queue<int>> list;
        for (int i = 0; i < 5; i++)
        {
            list.add(createSequence(n));
        }
        TIME_OPERATION(n, recMultiMerge(list));
        n *= 2;
    }
}
