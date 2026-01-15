#include <iostream>
#include <string>
#include <queue>
using namespace std;

/**
 * Definition for a binary tree node, including left and right children
 */
template<typename T>
struct node
{
    T data;
    node* left;
    node* right;

    node(T val)
    {
        left = right = nullptr;
        data = val;
    }
};

typedef node<int> inode;
typedef node<string> snode;

/**
 * root->left->right depth-first traversal
 */
template<typename T>
void preorder(node<T>* root)
{
    if (!root) return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

/**
 * left->root->right depth-first traversal
 */
template<typename T>
void inorder(node<T>* root)
{
    if (!root) return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

/**
 * left->right->root depth-first traversal
 */
template<typename T>
void postorder(node<T>* root)
{
    if (!root) return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

/**
 * Check if there is a node with 'key' in the tree starting with 'root'.
 * Any traversal works; this implementation uses preorder
 */
template<typename T>
bool contains(node<T>* root, T key)
{
    if (!root) return false;

    if (root->data == key) return true;

    return contains(root->left, key) || contains(root->right, key);
}

/**
 * Breadth-first traversal
 * 
 * Requires a queue, very similar to binary generator algorithm
 */
template<typename T>
void levelorder(node<T>* root)
{
    if (!root) return;
    
    queue<node<T>*> q;

    q.push(root); // start with root

    while (!q.empty()) // go until we run out of nodes
    {
        node<T>* curr = q.front(); // front of queue is next node to visit
        q.pop();
        if (curr) 
        {
            cout << curr->data << " ";

            // add children to queue; they will be visited only after other
            // nodes on same level are visited
            q.push(curr->left);
            q.push(curr->right);
        }
    }

}

/**
 * Inserts a new node with 'key' into the binary tree. We will
 * find an empty slot using level-order traversal algorithm.
 */
template<typename T>
node<T>* insert(node<T>* root, T key)
{
    if (!root) 
    {
        root = new node(key);
        return root;
    }
    
    queue<node<T>*> q;
    q.push(root);

    while (!q.empty())
    {
        node<T>* curr = q.front();
        q.pop();

        // if left node exists, must keep searching
        if (curr->left)
            q.push(curr->left);
        else // otherwise good place to insert
        {
            curr->left = new node(key);
            return root;
        }
        
        // if right node exists, must keep searching
        if (curr->right)
            q.push(curr->right);
        else // otherwise good place to insert
        {
            curr->right = new node(key);
            return root;
        }
    }

    return root;
}


/**
 * Helper function for deleting node 'bye' from the tree beginnning with
 * 'root'. Uses level order traversal and deletes the node once the parent
 * is found since we need to set the pointer to nullptr.
 */
template<typename T>
void free(node<T>* root, node<T>* bye)
{
    queue<node<T>*> q;
    q.push(root);

    while (!q.empty())
    {
        node<T>* curr = q.front();
        q.pop();
        if (curr->left)
        {
            // if left child is bye node, null the pointer and delete
            if (curr->left == bye)
            {
                node<T>* temp = curr->left;
                curr->left = nullptr;
                delete temp;
                return;
            }
            q.push(curr->left);
        }

        if (curr->right)
        {
            // if right child is bye node, null the pointer and delete
            if (curr->right == bye)
            {
                node<T>* temp = curr->right;
                curr->right = nullptr;
                delete temp;
                return;
            }
            q.push(curr->right);
        }
    }
}

/**
 * Deletes a node from a binary tree. If the node is a leaf, we will
 * simply delete that node. If the node has children, we will replace
 * it with the deepest and rightmost node by performing a full level
 * order search and saving the last visited node in 'curr'.
 */
template<typename T>
node<T>* remove(node<T>* root, T key)
{
    if (!root) return root;

    // if we only have root to delete, do that and return nullptr
    if (!(root->left) && !(root->right) && root->data == key)
    {
        delete root;
        return nullptr;
    }

    queue<node<T>*> q;
    q.push(root);

    node<T>* curr; // current visited node
    node<T>* keyNode = nullptr; // node to delete
    while (!q.empty())
    {
        curr = q.front();
        q.pop();
        if (curr->data == key)
        {
            keyNode = curr;
            // if keyNode has no children, no need to traverse anymore
            if (!(keyNode->left) && !(keyNode->right))
            {
                break;
            }
        }

        // continue traversal
        if (curr->left)
            q.push(curr->left);
        if (curr->right)
            q.push(curr->right);
    }

    // if node found, let's delete a node
    if (keyNode)
    {
        // if 'keyNode' is different from 'curr', then we are deleting deepest
        if (keyNode != curr)
        {
            keyNode->data = curr->data;
        }
        free(root, curr);
    }
    
    return root;

}

/**
 * Searches for a node in a binary search tree
 * 
 * Use binary search - only visit the subtree where the value could be!
 */
template<typename T>
bool BSTcontains(node<T>* root, T key)
{
    if (!root) return false;

    if (root->data == key) 
        return true;
    else if (root->data < key) 
        return BSTcontains(root->right, key);
    else 
        return BSTcontains(root->left, key);
}

/**
 * Inserts a node into a binary search tree
 * 
 * Use binary search until you find an empty slot that would satisfy
 * BST properties
 * 
 * If duplicate is found, return the tree unmodified
 */
template<typename T>
node<T>* BSTinsert(node<T>* root, T key)
{
    // YOUR CODE HERE
}

/**
 * Removes a node from a binary search tree and maintains BST properties
 * 
 * There are three cases to handle if the node to delete ('keyNode') exists 
 * in the tree:
 * 
 * 1. 'keyNode' is a leaf, and can be deleted outright
 * 
 * 2. 'keyNode' has one child. In this case, we should delete the keyNode
 *    and reassign keyNode's parent pointer to point to keyNode's child
 * 
 * 3. 'keyNode' has two children. In this case, the node's value must be
 *    replaced and a different node must be deleted. To maintain BST, we
 *    will find the inorder successor (remember inorder is sorted order of
 *    a BST) and swap the data, then remove that node. The inorder succesor
 *    may have a child, so we should remove it recursively. How can we find 
 *    the inorder successor?
 */
template<typename T>
node<T>* BSTremove(node<T>* root, T key)
{
    // YOUR CODE HERE
}

/**
 * Balances a binary search tree such that it maintains BST properties and
 * has the fewest number of levels. 
 * 
 * Hint: Inorder traversal yields the sorted order of a BST. We can reassign
 *       the pointers after determining the correct order of the nodes!
 */
template<typename T>
node<T>* BSTbalance(node<T>* root, T key)
{
    // YOUR CODE HERE
}

int main()
{
    // Binary tree example

    // inode* root = new node(1);
    // root->left = new node(2);
    // root->right = new node(3);
    // root->left->left = new node(4);
    // root->right->left = new node(5);
    // root->right->right = new node(6);

    // root = insert(root, 8);
    // root = remove(root, 8);
    // root = remove(root, 1);
    // root = remove(root, 2);
    // root = remove(root, 5);
    // root = remove(root, 8);
    // root = remove(root, 3);
    // root = remove(root, 6);
    // root = remove(root, 4);
    
    // levelorder(root);

    // BST example
    inode* root = new node(12);
    root->left = new node(8);
    root->right = new node(15);
    root->left->left = new node(5);
    root->left->right = new node(9);
    root->left->left->left = new node(2);
    root->left->left->right = new node(7);
    root->right->left = new node(13);
    root->right->right = new node(17);
    root->right->left->right = new node(14);
    root->right->right->right = new node(21);

    inorder(root);
    cout << endl;
    cout << BSTcontains(root, 13) << endl;
}