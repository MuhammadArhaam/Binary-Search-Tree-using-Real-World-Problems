#include <iostream>
using namespace std;
class Node 
{
public:
    int data;
    Node* left;
    Node* right;
    Node(int val)
    {
        data = val;
        left = right = NULL;
    }
};
class Tree 
{
public:
    Node* root;
    Tree()
    {
        root = NULL;
    }
    Node* insert(Node* root, int val) 
    {
        if (root == NULL)
        {
            return new Node(val);
        }
        if (val < root->data)
        {
            root->left = insert(root->left, val);
        }
        else if (val > root->data)
        {
            root->right = insert(root->right, val);
        }
        return root;
    }
    void insert(int val)
    {
        root = insert(root, val);
    }
    void inorder(Node* root) 
    {
        if (!root)
        {
            return;
        }
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
    bool isBSTUtil(Node* root, int minVal, int maxVal)  // a) Valid BST Check
    {
        if (!root)
        {
            return true;
        }
        if (root->data <= minVal || root->data >= maxVal)
        {
            return false;
        }
        return isBSTUtil(root->left, minVal, root->data) &&
               isBSTUtil(root->right, root->data, maxVal);
    }
    bool isBST() 
    {
        return isBSTUtil(root, -100000, 100000);
    }
    Node* LCA(Node* root, int n1, int n2) // b) Distance between two Nodes
    {
        if (!root)
        {
            return NULL;
        }
        if (root->data > n1 && root->data > n2)
        {
            return LCA(root->left, n1, n2);
        }
        if (root->data < n1 && root->data < n2)
        {
            return LCA(root->right, n1, n2);
        }
        return root;
    }
    int distanceFromRoot(Node* root, int key) 
    {
        if (root->data == key)
        {
            return 0;
        }
        if (key < root->data)
        {
            return 1 + distanceFromRoot(root->left, key);
        }
        return 1 + distanceFromRoot(root->right, key);
    }
    int distanceBetweenNodes(int n1, int n2)
    {
        Node* lca = LCA(root, n1, n2);
        return distanceFromRoot(lca, n1) +
            distanceFromRoot(lca, n2);
    }
    bool isIdentical(Node* r1, Node* r2) // c) Check identical trees
    {
        if (!r1 && !r2)
        {
            return true;
        }
        if (!r1 || !r2)
        {
            return false;
        }
        return (r1->data == r2->data && isIdentical(r1->left, r2->left) && isIdentical(r1->right, r2->right));
    }
    int height(Node* root) // d) Check balanced tree
    {
        if (!root)
        {
            return 0;
        }
        return 1 + max(height(root->left), height(root->right));
    }
    bool isBalanced(Node* root)
    {
        if (!root)
        {
            return true;
        }
        int lh = height(root->left);
        int rh = height(root->right);
        if (abs(lh - rh) > 1)
        {
            return false;
        }
        return isBalanced(root->left) &&
            isBalanced(root->right);
    }
    int getHeight(Node* root) // e) Height of tree
    {
        if (!root)
        {
            return 0;
        }
        return 1 + max(getHeight(root->left),
            getHeight(root->right));
    }
};
int main() 
{
    Tree t1;
    t1.insert(50);
    t1.insert(30);
    t1.insert(70);
    t1.insert(20);
    t1.insert(40);
    t1.insert(60);
    t1.insert(80);
    cout << "Inorder: ";
    t1.inorder(t1.root);
    cout << endl;
    cout << "a) Is BST: " << t1.isBST() << endl;
    cout << "b) Distance (20 to 80): " << t1.distanceBetweenNodes(20, 80) << endl;
    Tree t2;
    t2.insert(50);
    t2.insert(30);
    t2.insert(70);
    t2.insert(20);
    t2.insert(40);
    t2.insert(60);
    t2.insert(80);
    cout << "c) Trees Identical: " << t1.isIdentical(t1.root, t2.root) << endl;
    cout << "d) Is Balanced: " << t1.isBalanced(t1.root) << endl;
    cout << "e) Height: " << t1.getHeight(t1.root) << endl;
    return 0;
}