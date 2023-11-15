// UMBC - CMSC 341 - Fall 2023 - Proj2
#include "satnet.h"

// Name: SatNet (default constructor)
// Desc: Function that creates default sattelite net object
// Preconditions: none
// Postconditions: empty sattelite net created
SatNet::SatNet(){
    m_root = nullptr;
}

// Name: ~SatNet (destructor)
// Desc: Function that deallocates memory of satellite net
// Preconditions: satellite net exists, even if empty
// Postconditions: everything successfully deallocated and root
//                 set to null ptr
SatNet::~SatNet(){
    deleteAVLTree(m_root);
    m_root = nullptr;
    
}

// Name: insert
// Desc: function that inserts element to AVL tree
// Preconditions: tree exists.
// Postconditions: Inserts node to tree, balances and returns root
//                 and adjusts root just in case it was changed
void SatNet::insert(const Sat& satellite){
    // Runs if not trying to insert default object
    if (satellite.getID() != DEFAULT_ID){
        // Calls recursive function that allows for variable to be
        // inserted with the data given. (also replaces root if changed)
        m_root = insertRec(m_root, satellite);
    }
}

// Name: clear
// Desc: Function that deallocates entire tree
// Preconditions: Tree exists even if empty
// Postconditions: Nodes inside LL are deallocated and root
//                 set to nullptr
void SatNet::clear(){
    deleteAVLTree(m_root);
    m_root = nullptr;
}

// Name: remove
// Desc: Function that removes node based on id but keeps balanced
// Preconditions: Tree exists, even if empty
// Postconditions: Root adjusted in case changed, and node deleted
//                 whilst keeping tree still balanced
void SatNet::remove(int id){
    m_root = removeRec(m_root, id);
}

// Name: dumpTree
// Desc: Function that displays all info for a tree
// Preconditions: tree exists, even if empty
// Postconditions: All data successfully output
void SatNet::dumpTree() const{
    dump(m_root);
}

// Name: dump
// Desc: Function that displays all info for a satelllite
// Preconditions: satellite exists to be acessed
// Postconditions: All data successfully output
void SatNet::dump(Sat* satellite) const{
    if (satellite != nullptr){
        cout << "(";
        dump(satellite->m_left);//first visit the left child
        cout << satellite->m_id << ":" << satellite->m_height;//second visit the node itself
        dump(satellite->m_right);//third visit the right child
        cout << ")";
    }
}

// Name: listSatellites
// Desc: Function that outputs all satellites in the tree
// Preconditions: Tree exists, even if empty
// Postconditions: If values are in the tree they have been output
void SatNet::listSatellites() const{
    // Runs Recursive function which does all output
    // by using the root
    listSatellitesRec(m_root);
}

// Name: setState
// Desc: Function that changes state of satellite based on id
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Output true or false output based on if satellite exists 
//                 and has had its state changed
bool SatNet::setState(int id, STATE state){
    // Calls Recursive function to change state
    // starting at the root
    return setStateRec(m_root, id, state);
}

// Name: removeDeorbited
// Desc: Function that goes through tree removing all deorbited
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Any nodes that have been deorbited succesfully deallocated
void SatNet::removeDeorbited(){
    // Runs recursive function starting at the root
    // to delete all deorbited
    removeDeorbitedRec(m_root);
}

// Name: findSatellite
// Desc: Function that returns true if satellite exists and false if not
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Output true or false based on if satellite exists
bool SatNet::findSatellite(int id) const{
    // Returns result of recursive function (which started
    // at root)
    return findSatelliteRec(m_root, id);
}

// Name: operator= (overloaded = operator)
// Desc: Function that makes a deep copy of rhs
// Preconditions: RHS not shallow copy of LHS
// Postconditions: Copy of tree succesfully created
const SatNet & SatNet::operator=(const SatNet & rhs){
    // Stops self assignment
    if (this != &rhs){
        // Deallocates whatever node currently is
        clear();

        // Creates deep copy of the current tree
        recursiveClone(rhs.m_root);
    }
    return *this;
}

// Name: countSatellites
// Desc: Function that goes through tree counting all satellites with specific INCLIN
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Succesfully iterates the count passed through for each count
int SatNet::countSatellites(INCLIN degree) const{
    // Default counter is created
    int counter = 0;

    // Recursive function determines the count then 
    // count is returned
    countSatellitesRec(m_root, degree, counter);
    return counter;

}

//////////////SatNet Private Function Implementation///////////////
// Name: deleteAVLTree
// Desc: Function that take a specific point on tree
//       deallocates all memory below it by acessing 
//       through post order
// Preconditions: An BST/AVL tree exists
// Postconditions: Nodes inside LL are deallocated
void SatNet::deleteAVLTree(Sat* node){
    // Checks to make sure you are not at a leaf node
    if (node != nullptr) {
        // Goes to the left node and runs recursivly
        // and then goes to the right and does the same
        deleteAVLTree(node->m_left);
        deleteAVLTree(node->m_right);

        // Actually deletes the node
        delete node;
    }
}
// Name: updateHeight
// Desc: Function that updates the height of a node 
//       to the correct height after roation occurs
// Preconditions: Tree exists and passed node not null
// Postconditions: Nodes heights are sucesfully adjusted
void SatNet::updateHeight(Sat* node){
    // Default values of -1 are set 
    int leftHeight = -1;
    int rightHeight = -1;

    // Checks if node has a left child
    if (node->getLeft() != nullptr) {
        // Adjusts track of left nodes height to childs height
        leftHeight = node->getLeft()->getHeight();
    }

    // Checks if node has a right child
    if (node->getRight() != nullptr) {
        // Adjusts track of right nodes height to childs height
        rightHeight = node->getRight()->getHeight();
    }

    // Checks if left or right node has larger height
    // and makes the higher the height of the node.
    if (leftHeight > rightHeight) {
        node->setHeight(leftHeight + 1);
    } else {
        node->setHeight(rightHeight + 1);
    }
}

// Name: leftRotate
// Desc: Function that rotates a node to the left
// Preconditions: Tree exists and passed node not null
// Postconditions: Nodes succesfully rotated
Sat* SatNet::leftRotate(Sat* nodeToBeRotated){
    // Creates pointers to right child and the 
    // right childs left left child
    Sat* rightChild = nodeToBeRotated->getRight();
    Sat* rightChildsLeft = rightChild->getLeft();

    // Performs the rotation
    rightChild->setLeft(nodeToBeRotated);
    nodeToBeRotated->setRight(rightChildsLeft);

    // Update the heights
    updateHeight(nodeToBeRotated);
    updateHeight(rightChild);

    // Return new root
    return rightChild;
}

// Name: rightRotate
// Desc: Function that rotates a node to the right
// Preconditions: Tree exists and passed node not null
// Postconditions: Nodes succesfully rotated
Sat* SatNet::rightRotate(Sat* nodeToBeRotated){
    Sat* leftChild = nodeToBeRotated->getLeft();
    Sat* leftChildsRight = leftChild->getRight();

    // Perform rotation
    leftChild->setRight(nodeToBeRotated);
    nodeToBeRotated->setLeft(leftChildsRight);

    // Updates heights
    updateHeight(nodeToBeRotated);
    updateHeight(leftChild);

    // Return new root
    return leftChild;
}

// Name: getBalanceFactor
// Desc: Function that calculates the balance factor of node
// Preconditions: tree exists and node is apart of it
// Postconditions: Returns the balance factor of the node.
int SatNet::getBalanceFactor(Sat* node) {
    // Checks if node is leaf node
    if (node == nullptr) {
        // returns 0 as they have no children
        return 0;
    }
    
    // Declares needed variables
    int leftHeight;
    int rightHeight;

    // Checks if left child exists
    if (node->m_left != nullptr) {
        // Updates track of its left childs height to actual value
        leftHeight = node->m_left->m_height;
    } 
    else{
        // Updates height to 0 as child is leaf node
        leftHeight = 0;
    }

    // Checks if left child exists
    if (node->m_right != nullptr) {
        // Updates track of its right childs height to actual value
        rightHeight = node->m_right->m_height;
    } 
    else{
        // Updates height to 0 as child is leaf node
        rightHeight = 0;
    }
    
    // Return the difference of nodes as this is the balance factor.
    return leftHeight - rightHeight;
}

// Name: insertRec
// Desc: Recursive function that inserts element to AVL tree
// Preconditions: Tree exists
// Postconditions: Inserts node to tree, balances and returns root
//                 and returns root just in case it was changed
Sat* SatNet::insertRec(Sat* node, const Sat& satellite) {
    // Performs regular BST insertion
    // Checks if at leaf node so the base case
    if (node == nullptr){
        // Allocates and returns new satellite
        Sat* newSatellite = new Sat(satellite.getID(), satellite.getAlt(), satellite.getInclin(), satellite.getState());
        return newSatellite;
    }

    // Checks if satellite ID is smaller than current node
    if (satellite.getID() < node->getID()){
        // Moves to the left of tree
        node->setLeft(insertRec(node->getLeft(), satellite));
    } 

    // Checks if satellite ID is greater than current node
    else if (satellite.getID() > node->getID()){
        // Moves to the right of tree
        node->setRight(insertRec(node->getRight(), satellite));
    }

    // Runs for alternative case i.e they are the same 
    else{
        // Equal IDs are not allowed so just ends there
        return node;
    }

    // Updates the height of the current node
    updateHeight(node);

    // Gets the balance factor to check if it became unbalanced
    int balance = getBalanceFactor(node);

    // Runs through one of the following cases if unbalanced
    // Left Left Case
    if (balance > 1 and satellite.getID() < node->getLeft()->getID()){
        // Peforms right rotate
        return rightRotate(node);
    }

    // Right Right Case
    if (balance < -1 and satellite.getID() > node->getRight()->getID()){
        // Peforms left rotate
        return leftRotate(node);
    }

    // Left Right Case
    if (balance > 1 and satellite.getID() > node->getLeft()->getID()){
        // Peforms left right rotate
        node->setLeft(leftRotate(node->getLeft()));
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 and satellite.getID() < node->getRight()->getID()){
        // Peforms right left rotate
        node->setRight(rightRotate(node->getRight()));
        return leftRotate(node);
    }

    // Returns node pointer (could be unchanged)
    return node;
}

// Name: maxValueNode
// Desc: Node that moves down from node to find max node
// Preconditions: Tree exists and node is apart of it
// Postconditions: Max node from that point is returned
Sat* SatNet::maxValueNode(Sat* node){
    // Current node is defined
    Sat* current = node;

    // loop down to find rightmost/largest node
    while (current->getRight() != nullptr){
        current = current->getRight();
    }

    // Return largest node from point
    return current;
}

// Name: removeRec
// Desc: Function that removes satellite from AVL tree
// Preconditions: Tree exists and passed node not null
// Postconditions: Node is removed and tree rebalanced
Sat* SatNet::removeRec(Sat* root, int id){
    // Starts with standard BST removal

    // Base case where root is equal to null ptr
    // So just returns
    if (root == nullptr){
        return root;
    }

    // Runs if id is smaller than roots id
    if (id < root->getID()){
        // Moves to the left
        root->m_left = removeRec(root->m_left, id);
    }

    // Runs if id is greater than roots
    else if (id > root->getID()){
        // Moves to the right
        root->m_right = removeRec(root->m_right, id);
    }

    // Runs if id is matches and starts deleting
    else {
        // Runs if node with one child or no child
        if ((root->m_left == nullptr) or (root->m_right == nullptr)) {
            Sat* temp = root->m_left ? root->m_left : root->m_right;

            // Runs if their is no child
            if (temp == nullptr){
                temp = root;
                root = nullptr;
            }

            // Runs if their is a child
            else{*root = *temp;}

            delete temp;
        }

        // Runs if there are two children
        else {
            // Gets the largest value from left subtree
            Sat* temp = maxValueNode(root->m_left);

            // Copies data to current node
            root->m_id = temp->getID();

            // Delete value
            root->m_left = removeRec(root->m_left, temp->getID());
        }
    }

    // If tree has only one node then returns stopping there
    if (root == nullptr){
        return root;
    }

    // Updates height of the current node
    updateHeight(root);

    // Gets balance factor to check if unbalanced
    int balance = getBalanceFactor(root);

    // Runs if Left Heavy
    if (balance > 1) {
        // Runs if right right case
        if (getBalanceFactor(root->m_left) >= 0){
            // Peforms right rotation
            return rightRotate(root);
        }
        // Runs if left right case
        else {
            // Peforms left right rotation
            root->m_left = leftRotate(root->m_left);
            return rightRotate(root);
        }
    }

    // Runs if right Heavy
    if (balance < -1) {
        // Runs if left left case
        if (getBalanceFactor(root->m_right) <= 0){
            // Peforms left rotation
            return leftRotate(root);
        }
        // Runs if right left case
        else {
            // Peforms right left rotation
            root->m_right = rightRotate(root->m_right);
            return leftRotate(root);
        }
    }

    return root;
}

// Name: listSatellitesRec
// Desc: Function that outputs all satellites in the tree
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: If values are in the tree they have been output
void SatNet::listSatellitesRec(Sat* currentNode) const{
    // Base case for when you have reached leaf node
    if (currentNode == nullptr){return;}

    // Traverse to the left
    listSatellitesRec(currentNode->getLeft());

    // Print the current satellite's information
    cout << "ID: " << currentNode->getID() << endl;
    cout << "State: " << currentNode->getStateStr() << endl;
    cout << "Inclination: " << currentNode->getInclinStr() << endl;
    cout << "Altitude: " << currentNode->getAltStr() << endl;
    cout << "------------------------" << endl;

    // Traverses to the right
    listSatellitesRec(currentNode->getRight());
}

// Name: findSatelliteRec
// Desc: Function that returns true if satellite exists and false if not
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Output true or false based on if satellite exists
bool SatNet::findSatelliteRec(Sat* currentNode, int id) const{
    // Runs base case when matching satellite id is not found returns false
    if (currentNode == nullptr){return false;}
    
    // Runs case where matching satellite id is found so returns true
    if (currentNode->getID() == id){return true;}

    // Checks if sattelite is smaller than current node
    else if (id < currentNode->getID()){
        // Moves to the left of the tree
        return findSatelliteRec(currentNode->getLeft(), id);
    } 

    // Runs if sattelite is larger than current node
    else{
        // Moves to the right of the tree
        return findSatelliteRec(currentNode->getRight(), id);
    }
}

// Name: setStateRec
// Desc: Function that changes state of satellite based on id
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Output true or false based on if satellite exists and has
//                 has had its state changed
bool SatNet::setStateRec(Sat* currentNode, int id, STATE state){
    // Runs base case when matching satellite id is not found 
    // so returns false signalling failure
    if (currentNode == nullptr){return false;}
    
    // Runs case where matching satellite id is found so 
    // makes the needed changes
    if (currentNode->getID() == id){
        currentNode->setState(state);

        // Returns true to end function signalling success
        return true;
    }

    // Checks if sattelite is smaller than current node
    else if (id < currentNode->getID()){
        // Moves to the left of the tree
        return setStateRec(currentNode->getLeft(), id, state);
    } 

    // Runs if sattelite is larger than current node
    else{
        // Moves to the right of the tree
        return setStateRec(currentNode->getRight(), id, state);
    }
}

// Name: removeDeorbitedRec
// Desc: Function that goes through tree removing all deorbited
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Any nodes that have been deorbited succesfully deallocated
void SatNet::removeDeorbitedRec(Sat* currentNode){
    // Base case for when you have reached leaf node
    if (currentNode == nullptr) return;

    // Traverse to the left
    removeDeorbitedRec(currentNode->getLeft());
    // Traverse to the right
    removeDeorbitedRec(currentNode->getRight());

    // Checks if the satellite is deorbited
    if (currentNode->getState() == DEORBITED){
        // Removes it if so
        remove(currentNode->getID());
        return;
    }
}

// Name: countSatellitesRec
// Desc: Function that goes through tree counting all satellites with specific INCLIN
// Preconditions: Tree exists to be acessed, even if empty
// Postconditions: Succesfully iterates the count passed through for each count
void SatNet::countSatellitesRec(Sat* currentNode, INCLIN degree, int& counter) const{
    // Base case for when you have reached leaf node
    if (currentNode == nullptr){return;}

    // Traverse to the left
    countSatellitesRec(currentNode->getLeft(), degree, counter);

    // Checks if the satellite has deorbited
    if (currentNode->getInclin() == degree){
        // Increments counter
        counter++;
    }

    // Traverses to the right
    countSatellitesRec(currentNode->getRight(), degree, counter);
}

// Name: recursiveClone
// Desc: Function that makes a deep copy of another tree
// Preconditions: Tree exists and can be acessed, even if empty
// Postconditions: Copy of tree succesfully created
void SatNet::recursiveClone(Sat* currentNode){
    // Base case at leaf node so stops by returning
    if (currentNode == nullptr){return;}

    // Creates new node based on current nodes data whilst
    // also adjusting root so it stays correct
    m_root = insertRec(m_root, *currentNode);

    // Recursively clones left and right nodes
    recursiveClone(currentNode->getLeft());
    recursiveClone(currentNode->getRight());
}

