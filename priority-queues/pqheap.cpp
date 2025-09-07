// daniel yang
// cs 106b
#include "pqheap.h"
#include "error.h"
#include "random.h"
#include "strlib.h"
#include "datapoint.h"
#include "SimpleTest.h"
using namespace std;

const int INITIAL_CAPACITY = 10;
const int NONE = -1; // used as sentinel index

// create a new pqarray with the size of 10
PQHeap::PQHeap() {
    _numAllocated = INITIAL_CAPACITY;
    // fill everything with default value
    _elements = new DataPoint[_numAllocated]();
    _numFilled = 0;
}

// frees up the memory spaces within the pqarray
PQHeap::~PQHeap() {
    delete[] _elements;
}

// adds new data into the pqarray
void PQHeap::enqueue(DataPoint elem) {

    //checks to make sure there's space for new data and expands the array if needed
    if ( _numAllocated == _numFilled) {
        DataPoint* newArray = new DataPoint[2 * _numAllocated]();

        for (int i = 0; i < _numAllocated; i++) {
             newArray[i] = _elements[i];
        }
        _numAllocated *= 2;
        delete[] _elements;
        _elements = newArray;
    }

    //puts the new element in the last position
    _elements[size()] = elem;

    //gets the index & sets values for other variables for the first run through the while loop
    int currentIndex = size();
    int parentIndex = getParentIndex(currentIndex);

    _numFilled++;

    //while loop to execute code until priority of child is greater than parent priority
    while (_elements[currentIndex].priority < _elements[parentIndex].priority && currentIndex != 0)
    {
        // if child priority is less than parenth, swap the elements and update the variables
        swapElements(currentIndex, parentIndex);
        currentIndex = parentIndex;
        parentIndex = getParentIndex(parentIndex);
    }

}

// gives the first element in the queue without actually removing it
DataPoint PQHeap::peek() const {
    if (isEmpty())
        error("empty thing, cant do");
    return _elements[0];
}

// checking to make sure an index is in the range of a given array size
bool isInRange(int index, int size) {
    return !(index < 0 || index >= size);
}

// gets the index of the parent
int PQHeap::getParentIndex(int child) const {
     return (child - 1) / 2;
}

// gets the index of the left child
int PQHeap::getLeftChildIndex(int parent) const {
    return 2 * parent + 1;
}

// returns the index of the right child
int PQHeap::getRightChildIndex(int parent) const {
    return 2 * parent + 2;
}

// returns the element at index of 0 and updates the rest of the data accordingly
DataPoint PQHeap::dequeue() {

    //gets and stores the first element to be returned at the end
    DataPoint returnItem = _elements[0];

    // create an index variable to keep track where we are in the array
    int currentIndex = 0;

    //update size of the pqarray
    _numFilled--;

    //move the last element into the first position
    _elements[0] = _elements[size()];

    // while loop determines where we swap and when to stop swapping
    bool keepSwapping = true;
    while (keepSwapping) {

        //acquire all the information needed about the children and parent nodes
        bool hasFirstChild = isInRange(getLeftChildIndex(currentIndex), _numFilled);
        bool hasSecondChild = isInRange(getRightChildIndex(currentIndex), _numFilled);

        double firstChildPriority = _elements[getLeftChildIndex(currentIndex)].priority;
        double secondChildPriority = _elements[getRightChildIndex(currentIndex)].priority;
        double currentPriority = _elements[currentIndex].priority;

        // series of if conditions determine course of action, check to see if theres a left child
        if (hasFirstChild) {

            if (hasSecondChild) {
                // if there are two children, we have to compare the priorities to determine to stop looping or make a switch
                if (currentPriority < firstChildPriority && currentPriority < secondChildPriority)
                    keepSwapping = false;
                else {
                    if (firstChildPriority > secondChildPriority) {
                        swapElements(getRightChildIndex(currentIndex), currentIndex);
                        currentIndex = getRightChildIndex(currentIndex);
                    }
                    else {
                        swapElements(getLeftChildIndex(currentIndex), currentIndex);
                        currentIndex = getLeftChildIndex(currentIndex);
                    }
                }

            }
            else if (firstChildPriority < _elements[currentIndex].priority) { // if left child has smaller priority, we make the swap
                swapElements(getLeftChildIndex(currentIndex), currentIndex);
                currentIndex = getLeftChildIndex(currentIndex);
            }
           else // if no right child and left child priority is higher, we stop looping
                keepSwapping = false;
        }
        else // if no left child, we stop looping
            keepSwapping = false;

    }

    return returnItem;
}

// checks if pqarray has data
bool PQHeap::isEmpty() const {
    return size() == 0;
}

// gets the number of filled slots in pqarray
int PQHeap::size() const {
    return _numFilled;
}

// prints out all the elements of pqarray
void PQHeap::printDebugInfo(string msg) const {
    cout << msg << endl;
    for (int i = 0; i < size(); i++) {
        cout << "[" << i << "] = " << _elements[i] << endl;
    }
}

// checks to make sure the index is within bounds
bool PQHeap::validateIndex(int index) const{
    return index < 0 || index >= _numFilled;
}

/*
 * We strongly recommend implementing this helper function, which
 * should traverse the heap array and ensure that the heap property
 * holds for all elements in the array. If elements are found that
 * violate the heap property, an error should be thrown.
 */

void PQHeap::validateInternalState() {

    for (int index = 0; index < size(); index ++) {

        if (isInRange(getLeftChildIndex(index), _numFilled)) {
            if (_elements[index].priority > _elements[getLeftChildIndex(index)].priority)
                error("child larger than parent");
         }
        if (isInRange(getRightChildIndex(index), _numFilled)) {
            if (_elements[index].priority > _elements[getRightChildIndex(index)].priority)
                error("child larger than parent");
            if (!isInRange(getLeftChildIndex(index), _numFilled))
                error("not a complete pair/tree");
         }
    }
}

void PQHeap::clear() {
    _numFilled = 0;
}


void PQHeap::swapElements(int indexA, int indexB) {

    validateIndex(indexA);
    validateIndex(indexB);
    DataPoint tmp = _elements[indexA];
    _elements[indexA] = _elements[indexB];
    _elements[indexB] = tmp;
}


/* * * * * * Test Cases Below This Point * * * * * */

// student test cases

// tests an expanded queue where we double the size
STUDENT_TEST("Student Testing for PQHeap") {
    PQHeap pq;
    Vector<DataPoint> input = {
        { "R", 4 }, { "A", 5 }, { "B", 3 }, { "K", 7 }, { "G", 2 },
        { "V", 9 }, { "T", 60 }, { "O", 124 }, { "S", 6 }, { "S", 103 }, { "S", 353}, { "X", -3}, { "P", 0}};


    pq.validateInternalState();
    for (DataPoint dp : input) {
        pq.enqueue(dp);
        pq.validateInternalState();
    }
    pq.printDebugInfo("dequeue testing");

    while (!pq.isEmpty()) {
        pq.dequeue();
        pq.printDebugInfo("dequeue testing");
        pq.validateInternalState();
    }
}

// tests a smaller dataset
STUDENT_TEST("Student Testing for PQHeap") {
    PQHeap pq;
    Vector<DataPoint> input = {
        { "R", 4 }, { "A", 4 }, { "B", 3 }};


    pq.validateInternalState();
    for (DataPoint dp : input) {
        pq.enqueue(dp);
        pq.validateInternalState();
    }

    while (!pq.isEmpty()) {
        pq.dequeue();
        pq.printDebugInfo("dequeue testing");
        pq.validateInternalState();
    }
}

// provided tests
PROVIDED_TEST("PQHeap example from writeup, validate each step") {
    PQHeap pq;
    Vector<DataPoint> input = {
        { "R", 4 }, { "A", 5 }, { "B", 3 }, { "K", 7 }, { "G", 2 },
        { "V", 9 }, { "T", 1 }, { "O", 8 }, { "S", 6 } };


    pq.validateInternalState();
    for (DataPoint dp : input) {
        pq.enqueue(dp);
        pq.validateInternalState();
    }



    while (!pq.isEmpty()) {
        pq.dequeue();
        pq.printDebugInfo("dequeue testing");
        pq.validateInternalState();
    }
}

