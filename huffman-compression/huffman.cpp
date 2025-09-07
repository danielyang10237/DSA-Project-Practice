#include "bits.h"
#include "treenode.h"
#include "treenodeLZW.h"
#include "huffman.h"
#include "map.h"
#include "vector.h"
#include "priorityqueue.h"
#include "strlib.h"
#include "SimpleTest.h"  // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

void deallocateTreeLZW(EncodingTreeNodeLZW* t) {

    if (t == nullptr) {
        delete t;
        return;
    }

    deallocateTreeLZW(t->zero);
    deallocateTreeLZW(t->one);

    delete t;

}

// The decodeText function takes in the root pointer of a tree and a queue of bits to determine the letters
// corresponding to the output by traversing the tree
string decodeText(EncodingTreeNode* tree, Queue<Bit>& messageBits) {

    // Initialize the output string to append chracters to
    string output = "";
    // Create a new pointer to move throughout the tree while maintaining a pointer to the root
    EncodingTreeNode* mover = tree;

    //we loop until the message list is empty and we retrieved all the characters
    while (messageBits.size() > 0) {

        // This if statement tells us where to move down in the tree
        if (messageBits.dequeue() == false) {
            mover = mover->zero;
        }
        else {
            mover = mover->one;
        }

        // if the current node is a leaf, attach the corresponding letter to the end of the output
        if (mover->isLeaf()) {
            output = output + mover->ch;
            mover = tree;
        }
    }

    return output;
}

// this function recursively goes through the tree node by node to map out the treeshape in binary bits
// and the characters in the tree
void recursiveUnFlatten(EncodingTreeNode* node, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {

    //base case to stop the recursion when full tree shape is fully traversed through
    if (treeShape.size() == 0)
        return;

    // checks if the node is a parent node
    if (treeShape.dequeue() == true) {

        // if it is parent node, we create two new children nodes
        node->zero = new EncodingTreeNode(nullptr, nullptr);
        node->one = new EncodingTreeNode(nullptr, nullptr);

        // recursively do the process again for the children nodes
        recursiveUnFlatten(node->zero, treeShape, treeLeaves);
        recursiveUnFlatten(node->one, treeShape, treeLeaves);
    }
    else {
        // if node is a leaf node, we acquire the character and attach it to treeLeaves
        node->ch = treeLeaves.dequeue();
    }

}


/*
 * Wrapper function for creating a tree node from the treeShape and treeLeaves
 */
EncodingTreeNode* unflattenTree(Queue<Bit>& treeShape, Queue<char>& treeLeaves) {

    // create the root node for where all successive nodes will be attached to
    EncodingTreeNode* start = new EncodingTreeNode(nullptr, nullptr);

    // call the recursive function
    recursiveUnFlatten(start, treeShape, treeLeaves);

    return start;
}


/* This funciton takes in an EncodedData type and returns the string with the corresponding letters
 */
string decompress(EncodedData& data) {

    // we create a binary tree and retrieve the pointer to the root node
    EncodingTreeNode* tree = unflattenTree(data.treeShape, data.treeLeaves);

    // we find the string corresponding to the binary bits
    string returnString = decodeText(tree, data.messageBits);

    // deallocate memory for future use
    deallocateTree(tree);

    return returnString;
}

/* This function takes in a text with characters and builds a huffman
 * tree based of the frequency of the characters
 */
EncodingTreeNode* buildHuffmanTree(string text) {

    // we track how often each char appears in the string
    Map<char, int> frequency;

    // loop through the text and keep track of how many times each character appears
    for (int i = 0; i < text.length(); i++) {
        int count = frequency.get(text[i]);
        frequency.put(text[i], count+1);
    }

    // we take the frequency from the Map and put it into a priorityQueue
    // the priority of the queue is the frequency of the letters
    PriorityQueue<EncodingTreeNode*> build;

    for (char letter: frequency) {
        EncodingTreeNode* node = new EncodingTreeNode(letter);
        build.enqueue(node, frequency.get(letter));
    }

    // checking for edge case
    if (build.size() < 2) {
        deallocateTree(build.dequeue());
        error("need more than one distinct element");
    }

    /* We continuously loop through the priorityQueue and dequeueing the first two
     * elements. We add the sum of the frequencies together and create new noes
     * with that value/priority. We add the new node to the queue and repeat until
     * there's only one node left in the queue */
    while(!build.isEmpty()) {
        int prior1 = build.peekPriority();
        EncodingTreeNode* one = build.dequeue();
        if (build.isEmpty())
            return one;
        int prior2 = build.peekPriority();
        EncodingTreeNode* two = build.dequeue();

        EncodingTreeNode* connectingNode = new EncodingTreeNode(one, two);
        build.enqueue(connectingNode, prior1 + prior2);
    }

    return nullptr;
}


// This is a recursive function that takes in a tree and makes a map of all the
// characters found in the tree with their corresponding path
void reference(EncodingTreeNode* tree, Vector<Bit> path, Map<char, Vector<Bit>>& list) {

    // base case to stop the recursion and update the list
    if (tree->isLeaf()) {
        list.put(tree->ch, path);
        return;
    }

    //we make two new paths and go down those respective paths
    Vector<Bit> currentPath = path;
    currentPath.add(0);
    path.add(1);
    reference(tree->zero, currentPath, list);
    reference(tree->one, path, list);

}

/* Take in a text full of characters with a huffman tree and return
 * a queue with the bit path
 */
Queue<Bit> encodeText(EncodingTreeNode* tree, string text) {

    //get a map/decoder for all the characters and their paths
    Queue<Bit> encoded;
    Map<char, Vector<Bit>> decoder;
    reference(tree, {}, decoder);

    // for each character in the text, append the bit path from the decoder
    for (int i = 0; i < text.length(); i++) {
        for (int x = 0; x < decoder.get(text[i]).size(); x++) {
            encoded.enqueue(decoder.get(text[i]).get(x));
        }
    }

    return encoded;
}


/* Recursively traverse a huffman tree to map out the shape and the character leaves
 */

void flattenTree(EncodingTreeNode* tree, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {

    // base case where if the node is a leaf, we add the corressponding bit and character
    // value to the queues
    if (tree->isLeaf()) {
        treeLeaves.enqueue(tree->ch);
        treeShape.enqueue(0);
        return;
    }

    treeShape.enqueue(1);

    // recursively check the children nodes
    flattenTree(tree->zero, treeShape, treeLeaves);
    flattenTree(tree->one, treeShape, treeLeaves);
}

/* We take in a text of characters and return the EncodedData type
 */
EncodedData compress(string messageText) {

    EncodedData treeinfo;

    // build a huffman tree based of the characters
    EncodingTreeNode* root = buildHuffmanTree(messageText);

    // get the shape and characters of the tree in queues
    Queue<Bit> shape;
    Queue<char> leaves;
    flattenTree(root, shape, leaves);

    treeinfo.treeShape = shape;
    treeinfo.treeLeaves = leaves;

    treeinfo.messageBits = encodeText(root, messageText);

    deallocateTree(root);

    return treeinfo;
}

/* * * * * * Extension Functions * * * * * */


/* * * * * * Testing Helper Functions Below This Point * * * * * */

// Creates the example huffman tree by manually making each individual node and connecting them
EncodingTreeNode* createExampleTree() {

    EncodingTreeNode* nodeT = new EncodingTreeNode('T');
    EncodingTreeNode* nodeR = new EncodingTreeNode('R');
    EncodingTreeNode* nodeS = new EncodingTreeNode('S');
    EncodingTreeNode* nodeE = new EncodingTreeNode('E');

    EncodingTreeNode* node1 = new EncodingTreeNode(nodeR, nodeS);
    EncodingTreeNode* node2 = new EncodingTreeNode(node1, nodeE);
    EncodingTreeNode* node3 = new EncodingTreeNode(nodeT, node2);

    return node3;
}

// recursively traverses a huffman tree and deallocates the memory of each node
void deallocateTree(EncodingTreeNode* t) {

    if (t == nullptr) {
        delete t;
        return;
    }

    deallocateTree(t->zero);
    deallocateTree(t->one);

    delete t;

}

// checks if two huffman trees are equal by traveling and checking each individual child node
bool areEqual(EncodingTreeNode* a, EncodingTreeNode* b) {

    if (a == nullptr || b == nullptr)
        return a == b;

    if (a->ch != b->ch)
        return false;

    return areEqual(a->zero, b->zero) && areEqual(a->one, b->one);
}

/* * * * * * Test Cases Below This Point * * * * * */

void testingFunctions(string t) {
    EncodingTreeNode* root = buildHuffmanTree(t);
    Queue<Bit> encoded = encodeText(root, t);
    EXPECT_EQUAL(t, decodeText(root, encoded));

    Queue<Bit> shape;
    Queue<char> leaves;
    flattenTree(root, shape, leaves);
    EncodingTreeNode* root2 = unflattenTree(shape, leaves);
    EXPECT(areEqual(root, root2));

    EncodedData ed = compress(t);
    EXPECT_EQUAL(t, decompress(ed));

    deallocateTree(root);
    deallocateTree(root2);
}

STUDENT_TEST("Testing all the student created functions") {
    testingFunctions("cs 106b");
    EXPECT_ERROR(testingFunctions("ggggggg"));
    testingFunctions("cxcxcxccccxx");
    testingFunctions("cx");
    EXPECT_ERROR(testingFunctions(""));
    testingFunctions("qwertyuiopasdfghjklzxcvbnm1234567890!?@#$%^&*()");
}

/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("decodeText, small example encoding tree") {
    EncodingTreeNode* tree = createExampleTree(); // see diagram above
    EXPECT(tree != nullptr);

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(decodeText(tree, messageBits), "E");

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(decodeText(tree, messageBits), "SET");

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1}; // STREETS
    EXPECT_EQUAL(decodeText(tree, messageBits), "STREETS");

    deallocateTree(tree);
}

PROVIDED_TEST("unflattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit>  treeShape  = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeLeaves = { 'T', 'R', 'S', 'E' };
    EncodingTreeNode* tree = unflattenTree(treeShape, treeLeaves);

    EXPECT(areEqual(tree, reference));

    deallocateTree(tree);
    deallocateTree(reference);
}

PROVIDED_TEST("decompress, small example input") {
    EncodedData data = {
        { 1, 0, 1, 1, 0, 0, 0 }, // treeShape
        { 'T', 'R', 'S', 'E' },  // treeLeaves
        { 0, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1 } // messageBits
    };

    EXPECT_EQUAL(decompress(data), "TRESS");

}

PROVIDED_TEST("buildHuffmanTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    EncodingTreeNode* tree = buildHuffmanTree("STREETTEST");
    EXPECT(areEqual(tree, reference));

    deallocateTree(reference);
    deallocateTree(tree);
}

PROVIDED_TEST("encodeText, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(encodeText(reference, "E"), messageBits);

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(encodeText(reference, "SET"), messageBits);

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1 }; // STREETS
    EXPECT_EQUAL(encodeText(reference, "STREETS"), messageBits);

    deallocateTree(reference);
}

PROVIDED_TEST("flattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit>  expectedShape  = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> expectedLeaves = { 'T', 'R', 'S', 'E' };

    Queue<Bit>  treeShape;
    Queue<char> treeLeaves;
    flattenTree(reference, treeShape, treeLeaves);

    EXPECT_EQUAL(treeShape,  expectedShape);
    EXPECT_EQUAL(treeLeaves, expectedLeaves);

    deallocateTree(reference);
}

PROVIDED_TEST("compress, small example input") {
    EncodedData data = compress("STREETTEST");
    Queue<Bit>  treeShape   = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeChars   = { 'T', 'R', 'S', 'E' };
    Queue<Bit>  messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 1, 0 };

    EXPECT_EQUAL(data.treeShape, treeShape);
    EXPECT_EQUAL(data.treeLeaves, treeChars);
    EXPECT_EQUAL(data.messageBits, messageBits);
}

PROVIDED_TEST("Test end-to-end compress -> decompress") {
    Vector<string> inputs = {
        "HAPPY HIP HOP",
        "Nana Nana Nana Nana Nana Nana Nana Nana Batman",
        "Research is formalized curiosity. It is poking and prying with a purpose. – Zora Neale Hurston",
    };

    for (string input: inputs) {
        EncodedData data = compress(input);
        string output = decompress(data);

        EXPECT_EQUAL(input, output);
    }
}
