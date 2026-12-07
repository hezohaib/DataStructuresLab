#include <iostream>
#include <algorithm>
using namespace std;
struct AVLNode
{
int key;
int ht;
AVLNode *left;
AVLNode *right;
};
int getHeight(AVLNode *p)
{
if (p == NULL)
return 0;
return p->ht;
}
int balanceFactor(AVLNode *p)
{
if (p == NULL)
return 0;
return getHeight(p->left) - getHeight(p->right);
}void updateHeight(AVLNode *p)
{
p->ht = 1 + max(getHeight(p->left), getHeight(p->right));
}
AVLNode *makeNode(int value)
{
AVLNode *p = new AVLNode;
p->key = value;
p->ht = 1;
p->left = NULL;
p->right = NULL;
return p;
}
// Perform right rotation
AVLNode *rotateRight(AVLNode *y)
{
AVLNode *x = y->left;
AVLNode *temp = x->right;
x->right = y;
y->left = temp;
updateHeight(y);
updateHeight(x);
return x;
}
// Perform left rotation
AVLNode *rotateLeft(AVLNode *x)
{
AVLNode *y = x->right;AVLNode *temp = y->left;
y->left = x;
x->right = temp;
updateHeight(x);
updateHeight(y);
return y;
}
AVLNode *insertNode(AVLNode *root, int value)
{
if (root == NULL)
return makeNode(value);
if (value < root->key)
root->left = insertNode(root->left, value);
else if (value > root->key)
root->right = insertNode(root->right, value);
else
return root;
updateHeight(root);
int bf = balanceFactor(root);
// Left Left case
if (bf > 1 && value < root->left->key)
return rotateRight(root);
// Right Right case
if (bf < -1 && value > root->right->key)
return rotateLeft(root);
// Left Right case
if (bf > 1 && value > root->left->key)
{
root->left = rotateLeft(root->left);return rotateRight(root);
}
// Right Left case
if (bf < -1 && value < root->right->key)
{
root->right = rotateRight(root->right);
return rotateLeft(root);
}
return root;
}
void showPreorder(AVLNode *root)
{
if (root == NULL)
return;
cout << root->key << " ";
showPreorder(root->left);
showPreorder(root->right);
}
void showInorder(AVLNode *root)
{
if (root == NULL)
return;
showInorder(root->left);
cout << root->key << " ";
showInorder(root->right);
}
// Print the tree sideways
void displayTree(AVLNode *root, int indent = 0)
{if (root == NULL)
return;
indent += 7;
displayTree(root->right, indent);
cout << endl;
for (int i = 7; i < indent; i++)
cout << " ";
cout << root->key << endl;
displayTree(root->left, indent);
}
int main()
{
AVLNode *tree = NULL;
int data[] = {
110, 10, 20, 120, 100, 40,
60, 50, 70, 80, 30, 90};
int size = sizeof(data) / sizeof(data[0]);
for (int i = 0; i < size; i++)
{
tree = insertNode(tree, data[i]);
}
cout << "Preorder: ";
showPreorder(tree);
cout << "\nInorder: ";
showInorder(tree);
cout << "\nRoot: " << tree->key;
cout << "\nRoot Balance Factor: "
<< balanceFactor(tree);cout << "\n\nFinal AVL Tree:\n";
displayTree(tree);
return 0;
}