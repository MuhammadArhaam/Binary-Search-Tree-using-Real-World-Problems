#include <iostream>
#include<string>
using namespace std;
struct Node
{
    int id;
    string name;
    string course;
    float cgpa;
    string status;
    Node* left;
    Node* right;
    Node(int i, string n, string c, float g, string s) 
    {
        id = i;
        name = n;
        course = c;
        cgpa = g;
        status = s;
        left = right = NULL;
    }
};
struct LinkedListNode 
{
    int id;
    string name;
    string course;
    float cgpa;
    LinkedListNode* next;
    LinkedListNode(int i, string n, string c, float g)
    {
        id = i;
        name = n;
        course = c;
        cgpa = g;
        next = NULL;
    }
};
Node* insert(Node* root, int id, string name, string course, float cgpa, string status) 
{
    if (root == NULL) 
    {
        return new Node(id, name, course, cgpa, status);
    }
    if (id < root->id) 
    {
        root->left = insert(root->left, id, name, course, cgpa, status);
    }
    else if (id > root->id) 
    {
        root->right = insert(root->right, id, name, course, cgpa, status);
    }
    else
    {
        cout << "Duplicate ID not allowed!" << endl;
    }
    return root;
}
void inorder(Node* root)
{
    if (!root)
    {
        return;
    }
    inorder(root->left);
    cout << root->id << " " << root->name << " " << root->course
        << " " << root->cgpa << " " << root->status << endl;
    inorder(root->right);
}
void preorder(Node* root) 
{
    if (!root)
    {
        return;
    }
    cout << root->id << " " << root->name << " " << root->course
        << " " << root->cgpa << " " << root->status << endl;
    preorder(root->left);
    preorder(root->right);
}
void postorder(Node* root) 
{
    if (!root)
    {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->id << " " << root->name << " " << root->course
        << " " << root->cgpa << " " << root->status << endl;
}
Node* search(Node* root, int id) 
{
    if (!root || root->id == id)
    {
        return root;
    }
    if (id < root->id)
    {
        return search(root->left, id);
    }
    return search(root->right, id);
}
Node* findMin(Node* root) 
{
    while (root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

Node* deleteNode(Node* root, int id)
{
    if (!root)
    {
        return root;
    }
    if (id < root->id)
    {
        root->left = deleteNode(root->left, id);
    }
    else if (id > root->id)
    {
        root->right = deleteNode(root->right, id);
    }
    else 
    {
        if (!root->left && !root->right) // Case 1 - No Child
        {
            delete root;
            return NULL;
        }
        else if (!root->left) // Case 2 - One Child
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (!root->right) 
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->id = temp->id;
        root->name = temp->name;
        root->course = temp->course;
        root->cgpa = temp->cgpa;
        root->status = temp->status;
        root->right = deleteNode(root->right, temp->id);
    }
    return root;
}
void addList(LinkedListNode*& head, int id, string name, string course, float cgpa) 
{
    LinkedListNode* newNode = new LinkedListNode(id, name, course, cgpa);
    if (!head)
    {
        head = newNode;
        return;
    }
    LinkedListNode* temp = head;
    while (temp->next)
    {
        temp = temp->next;
    }
    temp->next = newNode;
}
void createWaitlist(Node* root, LinkedListNode*& head)
{
    if (!root)
    {
        return;
    }
    createWaitlist(root->left, head);
    if (root->status == "Waitlisted")
    {
        addList(head, root->id, root->name, root->course, root->cgpa);
    }
    createWaitlist(root->right, head);
}
void displayWaitlist(LinkedListNode* head)
{
    cout << endl;
    cout << "Waitlisted Students: " << endl;
    while (head) 
    {
        cout << head->id << " " << head->name << " "
            << head->course << " " << head->cgpa << endl;
        head = head->next;
    }
}
void displayHighCGPA(Node* root, float t)
{
    if (!root)
    {
        return;
    }
    displayHighCGPA(root->left, t);
    if (root->cgpa >= t)
    {
        cout << root->id << " " << root->name << " "
            << root->course << " " << root->cgpa << " " << root->status << endl;
    }
    displayHighCGPA(root->right, t);
}
int main() 
{
    Node* root = NULL;
    LinkedListNode* waitlist = NULL;
    root = insert(root, 101, "Ali", "DataStructures", 3.5, "Registered");
    root = insert(root, 205, "Sara", "AI", 3.9, "Waitlisted");
    root = insert(root, 150, "Ahmed", "Database", 3.2, "Registered");
    root = insert(root, 120, "Hina", "Networking", 3.8, "Waitlisted");
    cout << "------ INORDER ------" << endl;
    inorder(root);
    cout << endl;
    cout << "------ PREORDER ------" << endl;
    preorder(root);
    cout << endl;
    cout << "------ POSTORDER ------" << endl;
    postorder(root);
    int id;
    cout << endl;
    cout << "Enter ID to search: ";
    cin >> id;
    Node* res = search(root, id);
    if (res)
    {
        cout << "Found = " << res->name << " " << res->course << " "
            << res->cgpa << " " << res->status << endl;
    }
    else {
        cout << "Student record not found" << endl;;
    }
    int del;
    cout << endl;
    cout << "Enter ID to delete: ";
    cin >> del;
    root = deleteNode(root, del);
    cout << endl;
    cout << "Updated Inorder: " << endl;
    inorder(root);
    createWaitlist(root, waitlist);
    displayWaitlist(waitlist);
    float t;
    cout << endl;
    cout << "Enter CGPA threshold: ";
    cin >> t;
    cout << endl;
    cout << "Students above CGPA: " << endl;
    displayHighCGPA(root, t);
    return 0;
}