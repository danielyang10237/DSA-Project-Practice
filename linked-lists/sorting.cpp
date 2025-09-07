#include "listnode.h"
#include "vector.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

/*
 * This utility function deallocates the memory for all the nodes in a
 * given linked list. It can be used to recycle the memory allocated
 * during a test case and avoid memory leaks.
 */
void deallocateList(ListNode* front) {
    ListNode* temp = front;
    if (front == nullptr)
        return;
    while (front->next != nullptr) {
        temp = front->next;
        delete front;
        front = temp;
    }
    delete temp;
}

/*
 * We have provided this utility function as a convenience. This
 * function traverses the linked list represented by the provided
 * front pointer and prints out the data stored in the list along
 * the way in a convenient format. You may find it to be helpful to
 * use this function as a debugging aid.
 */
void printList(ListNode* front) {
   cout << "{";
   for (ListNode *cur = front; cur != nullptr; cur = cur->next) {
       cout << cur->data;
       if (cur->next != nullptr) {
           cout << ", ";
       }
   }
   cout << "}" << endl;
}

// This function finds the first instance where the elements are out of order and splits the linked list
ListNode* splitRun(ListNode* front) {

    // checks for empty linked list
    if (front == nullptr)
        return nullptr;

    // loops through the linked list until the end
    while (front->next != nullptr) {

        // if the next element is smaller, then we break the linked list
        if (front->next->data < front->data) {

            // temporarily store the index of the next element for return value
            ListNode* tempStore = front->next;

            //disconnect the list
            front->next = nullptr;

            return tempStore;
        }
        front = front->next;
    }
    return nullptr;
}

// this function takes in two sorted linked lists then merges the elements into ascending order
ListNode* merge(ListNode* front1, ListNode* front2) {
    ListNode starter;
    ListNode* previous = &starter;

    // while loop to see if there are any remaining elements that still need to be sorted
    while ((front1 != nullptr || front2 != nullptr) && previous != nullptr) {

        if (front1 == nullptr) { // if first list is empty, just add on the second list
            previous->next = front2;
            previous = previous->next;
            front2 = front2->next;
        }
        else if (front2 == nullptr) { // if second list is emtpy, add on the first list
            previous->next = front1;
            previous = previous->next;
            front1 = front1->next;
        }
        else if (front1->data < front2->data) { // compare which element is smaller to be added next
            previous->next = front1;
            previous = front1;
            front1 = front1->next;
        }
        else {
            previous->next = front2;
            previous = front2;
            front2 = front2->next;
        }
    }

    return starter.next;

}

/*
 * This function sorts a linkedlist passed in by splitting the linkedlist and merging the two smaller segements over and over
 */
void runSort(ListNode*& front) {

    // set the initial linkedlist to the first sorted portion
    ListNode* remainder = splitRun(front);

        // loop until there's no more list to sort
        while (remainder != nullptr) {

            /* we merge our current list with the next sorted segment of our remainder */
            ListNode* sorted = splitRun(remainder);
            // swap the linkedlists for sorted and remainder bc of how the splitRun function we made works
            ListNode* swap = sorted;
            sorted = remainder;
            remainder = swap;

            front = merge(front, sorted);
            sorted = splitRun(remainder);
            deallocateList(sorted);
        }

    deallocateList(remainder);
}

// this function takes in four linked lists and splits the first list into less, equal, and greater linked lists
void partition(ListNode* list, ListNode*& less, ListNode*& equal, ListNode*& greater) {

    // get the comparison value
    int pivot = list->data;

    //initialize all the starting points for our linked lists
    ListNode* lessStart = nullptr;
    ListNode* equalStart = nullptr;
    ListNode* greaterStart = nullptr;

    // loop through the linked list provided
    while (list != nullptr) {
        if (list->data > pivot) { // if the data is larger then we add to first list
            if (greater == nullptr) { //if the greater list is empty, we have special case
                greater = list;
                greaterStart = list;
                list = list->next;
                greaterStart->next = nullptr;
            }
            else {
                greater->next = list;
                list = list->next;
                greater = greater->next;
                greater->next = nullptr;
            }
        }
        else if (list->data < pivot) { // if data is smaller we add to second list
            if (less == nullptr) {
                less = list;
                lessStart = list;
                list = list->next;
                lessStart->next = nullptr;
            }
            else {
                less->next = list;
                list = list->next;
                less = less->next;
                less->next = nullptr;
            }
        }
        else {
            if (equal == nullptr) {// if data is equal we add to last list
                equal = list;
                equalStart = list;
                list = list->next;
                equalStart->next = nullptr;
            }
            else {
                equal->next = list;
                list = list->next;
                equal = equal->next;
                equal->next = nullptr;
            }
        }
    }

    // set the reference pointers back to the start
    less = lessStart;
    greater = greaterStart;
    equal = equalStart;
}

// this function adds two lists together in no particular order
ListNode* concatenate(ListNode* first, ListNode* second) {

    //dummy node to latch onto
    ListNode newLinkedList;
    ListNode *index = &newLinkedList;

    //add everything from the first list
    while (first != nullptr) {
        index->next = first;
        first = first->next;
        index = index->next;
    }

    // add everything from the second list
    while (second != nullptr) {
        index->next = second;
        second = second->next;
        index = index->next;
    }
    return newLinkedList.next;
}

/* recursive function that sorts a passed in linked list by recursively dividing and sorting elements
 */
void quickSort(ListNode*& front) {

    //base condition that stops the recursion when our lists become zero or one element
    if (front == nullptr)
        return;
    if (front->next == nullptr)
        return;
    // create new listnodes for our three sorted lists
    ListNode *one = nullptr;
    ListNode *two = nullptr;
    ListNode *three = nullptr;
    // divide our list into our sorted lists
    partition(front, one, two, three);
    // recursively divide and concatenate
    quickSort(one);
    quickSort(three);
    ListNode *firstTwo = concatenate(one, two);
    front = concatenate(firstTwo, three);
}


// Extensions
void smartPartition(ListNode* list, ListNode*& less, ListNode*& equal, ListNode*& greater) {

    ListNode* first = nullptr;
    ListNode* second = nullptr;

    first = list;

    while (list->next != nullptr) {
        list = list->next;
    }

    second = list;

    int pivot = (second->data + first->data) / 2;

    list = first;

    //initialize all the starting points for our linked lists
    ListNode* lessStart = nullptr;
    ListNode* equalStart = nullptr;
    ListNode* greaterStart = nullptr;

    // loop through the linked list provided
    while (list != nullptr) {
        if (list->data > pivot) { // if the data is larger then we add to first list
            if (greater == nullptr) { //if the greater list is empty, we have special case
                greater = list;
                greaterStart = list;
                list = list->next;
                greaterStart->next = nullptr;
            }
            else {
                greater->next = list;
                list = list->next;
                greater = greater->next;
                greater->next = nullptr;
            }
        }
        else if (list->data < pivot) { // if data is smaller we add to second list
            if (less == nullptr) {
                less = list;
                lessStart = list;
                list = list->next;
                lessStart->next = nullptr;
            }
            else {
                less->next = list;
                list = list->next;
                less = less->next;
                less->next = nullptr;
            }
        }
        else {
            if (equal == nullptr) {// if data is equal we add to last list
                equal = list;
                equalStart = list;
                list = list->next;
                equalStart->next = nullptr;
            }
            else {
                equal->next = list;
                list = list->next;
                equal = equal->next;
                equal->next = nullptr;
            }
        }
    }

    // set the reference pointers back to the start
    less = lessStart;
    greater = greaterStart;
    equal = equalStart;
}


/* * * * * * Test Code Below This Point * * * * * */

/* TODO: Write your own student tests below to test your sorting helper
 * functions and overall sorting algorithm correctness. We have provided
 * the skeleton of some tests below to help you get started with this
 * process.
 */

/*
 * This utility function is given a vector of values anrd constructs
 * an equivalent linked list containing the same values in the same order.
 * It can be used to construct a linked list to use as an input to
 * a function being tested.
 */
ListNode* createList(Vector<int> values) {
    ListNode *next = nullptr;
    ListNode *dataPoint = nullptr;

    for (int i = values.size() - 1; i >= 0; i--) {
        dataPoint = new ListNode(values.get(i), next);
        next = dataPoint;
    }

    return dataPoint;
}

/*
 * This utility function compares a linked list and a vector for
 * equivalence and returns true if both contain the same values in the
 * same order. It can be used to confirm a linked list's contents match
 * the expected.
 */
bool areEquivalent(ListNode* front, Vector<int> v) {
    int vectorIndex = 0;

    if (front == nullptr && v.size() == 0)
        return true;

    while (front->next != nullptr) {
         if (vectorIndex == v.size())
             return false;
         if (front->data != v.get(vectorIndex))
             return false;
         vectorIndex++;
         front = front->next;
    }

    if (v.size() != vectorIndex +1 )
        return false;
    return true;
}


// Student tests begin here
STUDENT_TEST("Empty list test for quicksort and runsort") {

    Vector<int> notSorted = {};
    Vector<int> sorted = {};
    ListNode* testing = createList(notSorted);

    runSort(testing);
    EXPECT(areEquivalent(testing, sorted)); // works

    quickSort(testing);
    EXPECT(areEquivalent(testing, sorted));

    deallocateList(testing);
}

STUDENT_TEST("One element list test for quicksort and runsort") {

    Vector<int> notSorted = {4};
    Vector<int> sorted = {4};
    ListNode* testing = createList(notSorted);

    runSort(testing);
    EXPECT(areEquivalent(testing, sorted)); // works

    quickSort(testing);
    EXPECT(areEquivalent(testing, sorted));

    deallocateList(testing);
}

STUDENT_TEST("Already sorted test for quicksort and runsort") {

    Vector<int> notSorted = {4, 5};
    Vector<int> sorted = {4, 5};
    ListNode* testing = createList(notSorted);

    runSort(testing);
    EXPECT(areEquivalent(testing, sorted)); // works

    quickSort(testing);
    EXPECT(areEquivalent(testing, sorted));

    deallocateList(testing);
}

STUDENT_TEST("Reverse sorted test for quicksort and runsort") {

    Vector<int> notSorted = {5, 4, 3};
    Vector<int> sorted = {3, 4, 5};
    ListNode* testing = createList(notSorted);

    runSort(testing);
    EXPECT(areEquivalent(testing, sorted)); // works

    quickSort(testing);
    EXPECT(areEquivalent(testing, sorted));

    deallocateList(testing);
}

STUDENT_TEST("Identical Elements test for quicksort and runsort") {

    Vector<int> notSorted = {-1, -1, -1};
    Vector<int> sorted = {-1, -1, -1};
    ListNode* testing = createList(notSorted);

    runSort(testing);
    EXPECT(areEquivalent(testing, sorted)); // works

    quickSort(testing);
    EXPECT(areEquivalent(testing, sorted));

    deallocateList(testing);
}

// student tests for utility function
STUDENT_TEST("Confirm correctness of test utility functions.") {

    ListNode* testList = nullptr;
    testList = new ListNode(5, testList);
    testList = new ListNode(8, testList);
    testList = new ListNode(3, testList);

    EXPECT(areEquivalent(testList, {3, 8, 5})); // works
    EXPECT(!areEquivalent(testList, {5, 8}));
    EXPECT(!areEquivalent(testList, {5, 8, 3, 3}));

    printList(testList); // works

    Vector<int> vectorForm = {6, 8, 5, 10};
    ListNode* testing = createList(vectorForm);
    EXPECT(areEquivalent(testing, vectorForm)); // works

    deallocateList(testList);
    deallocateList(testing);
}

STUDENT_TEST("Confirm correctness of helper functions.") {

    ListNode* testList2 = nullptr;
    testList2 = new ListNode(5, testList2);
    testList2 = new ListNode(2, testList2);
    testList2 = new ListNode(3, testList2);
    testList2 = new ListNode(2, testList2);
    testList2 = new ListNode(3, testList2);

    Vector<int> vectorForm2 = {2, 3, 2, 5};

    EXPECT(areEquivalent(testList2, {3, 2, 3, 2, 5})); // works
    ListNode * temp = splitRun(testList2);

    EXPECT(areEquivalent(temp, vectorForm2));

    deallocateList(testList2);
    deallocateList(temp);

    ListNode* mergeTest1 = nullptr;
    mergeTest1 = new ListNode(5, mergeTest1);
    mergeTest1 = new ListNode(3, mergeTest1);
    mergeTest1 = new ListNode(1, mergeTest1);

    ListNode* mergeTest2 = nullptr;
    mergeTest2 = new ListNode(6, mergeTest2);
    mergeTest2 = new ListNode(4, mergeTest2);
    mergeTest2 = new ListNode(2, mergeTest2);

    Vector<int> vectorMergeForm = {1, 2, 3, 4, 5, 6};

    EXPECT(areEquivalent(merge(mergeTest1, mergeTest2), vectorMergeForm));
    deallocateList(mergeTest1);
}

STUDENT_TEST("This is a skeleton to demonstrate an end-to-end student test.") {
    /* Initialize vector to sequence of values */
    Vector<int> values = {2};
    /* Create equivalent list to use as test input */
    ListNode* list = createList(values);

    /* Sort the list */
    runSort(list);

    cout << endl;
    cout << "testing sorting method" << endl;
    printList(list);

    values.sort();

    /* Confirm sorted list matches sorted vector */
    EXPECT(areEquivalent(list, values));

    /* Avoid memory leaks by deallocating list */
    deallocateList(list);
}

STUDENT_TEST("Student test for testing concatenate") {
    /* Initialize vector to sequence of values */
    Vector<int> values = {5, 6, 7, 8, 1, 3};
    Vector<int> first = {5, 6, 7};
    Vector<int> second = {8, 1, 3};

    ListNode* firstPart = createList(first);
    ListNode* secondPart = createList(second);

    ListNode* combined = concatenate(firstPart, secondPart);

    cout << "hello i am testing this" << endl;
    printList(combined);

    /* Confirm sorted list matches sorted vector */
    EXPECT(areEquivalent(combined, values));


    deallocateList(combined);
}

STUDENT_TEST("Student test for testing partition") {
    /* Initialize vector to sequence of values */
    Vector<int> values = {5, 6, 8, 1, 3, 5};
    Vector<int> less = {1, 3};
    Vector<int> same = {5, 5};
    Vector<int> big = {6, 8};
    /* Create equivalent list to use as test input */
    ListNode* list = createList(values);

    ListNode* smaller = nullptr;
    ListNode* greater = nullptr;
    ListNode* equal = nullptr;

    smartPartition(list, smaller, equal, greater);

    /* Confirm sorted list matches sorted vector */
    EXPECT(areEquivalent(smaller, less));
    EXPECT(areEquivalent(equal, same));
    EXPECT(areEquivalent(greater, big));

    deallocateList(smaller);
    deallocateList(greater);
    deallocateList(equal);
}

STUDENT_TEST("Student test for testing partition") {
    /* Initialize vector to sequence of values */
    Vector<int> values = {5, 6, 8, 1, 3, 5};
    Vector<int> less = {1, 3};
    Vector<int> same = {5, 5};
    Vector<int> big = {6, 8};
    /* Create equivalent list to use as test input */
    ListNode* list = createList(values);

    ListNode* smaller = nullptr;
    ListNode* greater = nullptr;
    ListNode* equal = nullptr;

    partition(list, smaller, equal, greater);

    /* Confirm sorted list matches sorted vector */
    EXPECT(areEquivalent(smaller, less));
    EXPECT(areEquivalent(equal, same));
    EXPECT(areEquivalent(greater, big));

    deallocateList(smaller);
    deallocateList(greater);
    deallocateList(equal);
}


//PROVIDED_TEST("Confirm correctness of test utility functions.") {
//    /* Manually construct testList 1 -> 2 -> 3 */
//    ListNode* testList = nullptr;
//    testList = new ListNode(3, testList);
//    testList = new ListNode(2, testList);
//    testList = new ListNode(1, testList);

//    /* Test equality comparison function. */
//    EXPECT(areEquivalent(testList, {1, 2, 3}));
//    EXPECT(!areEquivalent(testList, {1, 2}));
//    EXPECT(!areEquivalent(testList, {1, 2, 3, 4}));
//    EXPECT(!areEquivalent(testList, {1, 3, 2}));

//    /* Test create list function. */
//    ListNode* studentList = createList({1, 2, 3, 4});
//    printList(studentList);
//    ListNode* cur = studentList;
//    for (int i = 1; i <= 4; i++) {
//        EXPECT(cur != nullptr);
//        EXPECT_EQUAL(cur->data, i);
//        cur = cur->next;
//    }

////    /* Test deallocate list functions. There should be no memory leaks from this test. */
//    deallocateList(studentList);
//    deallocateList(testList);
//}

//STUDENT_TEST("Student test for quicksort") {

//    Vector<int> tester = {5, 6, 8, 1, 3, 5};

//    ListNode* list = createList(tester);

//    quickSort(list);

//    printList(list);

//    deallocateList(list);
//}

///*
// * The provided test case demonstrates a comparsion between the same
// * algorithm (quicksort) operating on a linked list versus a vector.
// */
//PROVIDED_TEST("Time linked list quicksort vs vector quicksort") {
//    int startSize = 50000;

//    for(int n = startSize; n < 10*startSize; n *= 2) {
//        Vector<int> v(n);
//        ListNode* list = nullptr;

//        /* Create linked list and vector with the same random sequence. */
//        for (int i = n-1; i >= 0; i--) {
//            v[i] = randomInteger(-10000, 10000);
//            list = new ListNode(v[i], list);
//        }

//        /* NOTE: This test does not check correctness of the linked list sort
//         * function. It only times the two operations to compare relative speed. */
//        TIME_OPERATION(n, quickSort(list));
//        TIME_OPERATION(n, v.sort());        /* Standard vector sort operation is backed
//                                               with quicksort algorithm. */

//        deallocateList(list);
//    }
//}

STUDENT_TEST("Time trial for RunSort") {
    int startSize = 5000;

    for(int n = startSize; n < 10*startSize; n *= 2) {
        Vector<int> v(n);
        ListNode* list = nullptr;

        /* Create linked list and vector with the same random sequence. */
        for (int i = n-1; i >= 0; i--) {
            v[i] = randomInteger(-10000, 10000);
            list = new ListNode(v[i], list);
        }

        /* NOTE: This test does not check correctness of the linked list sort
         * function. It only times the two operations to compare relative speed. */
        TIME_OPERATION(n, runSort(list));
        TIME_OPERATION(n, v.sort());        /* Standard vector sort operation is backed
                                               with quicksort algorithm. */

        deallocateList(list);
    }
}

//STUDENT_TEST("Time trial for QuickSort") {
//    int startSize = 60000;

//    for(int n = startSize; n < 10*startSize; n *= 2) {
//        Vector<int> v(n);
//        ListNode* list = nullptr;

//        /* Create linked list and vector with the same random sequence. */
//        for (int i = n-1; i >= 0; i--) {
//            v[i] = randomInteger(-10000, 10000);
//            list = new ListNode(v[i], list);
//        }

//        /* NOTE: This test does not check correctness of the linked list sort
//         * function. It only times the two operations to compare relative speed. */
//        TIME_OPERATION(n, quickSort(list));
//        TIME_OPERATION(n, v.sort());        /* Standard vector sort operation is backed
//                                               with quicksort algorithm. */

//        deallocateList(list);
//    }
//}

//STUDENT_TEST("Time trial for QuickSort in Worst Case") {
//    int startSize = 500;

//    for(int n = startSize; n < 10*startSize; n *= 2) {
//        Vector<int> v(n);
//        ListNode* list = nullptr;

//        /* Create linked list and vector with the same random sequence. */
//        for (int i = n-1; i >= 0; i--) {
//            v[i] = i;
//            list = new ListNode(v[i], list);
//        }

//        /* NOTE: This test does not check correctness of the linked list sort
//         * function. It only times the two operations to compare relative speed. */
//        TIME_OPERATION(n, quickSort(list));
//        TIME_OPERATION(n, v.sort());        /* Standard vector sort operation is backed
//                                               with quicksort algorithm. */

//        deallocateList(list);
//    }
//}

//STUDENT_TEST("Trial run race between default") {
//    int startSize = 10000;

//    for(int n = startSize; n < 10*startSize; n *= 2) {
//        Vector<int> v(n);
//        ListNode* list = nullptr;

//        /* Create linked list and vector with the same random sequence. */
//        for (int i = n-1; i >= 0; i--) {
//            v[i] = randomInteger(-10000, 10000);
//            list = new ListNode(v[i], list);
//        }

//        /* NOTE: This test does not check correctness of the linked list sort
//         * function. It only times the two operations to compare relative speed. */
//        TIME_OPERATION(n, quickSort(list));
//        TIME_OPERATION(n, v.sort());        /* Standard vector sort operation is backed
//                                               with quicksort algorithm. */

//        deallocateList(list);
//    }
//}
