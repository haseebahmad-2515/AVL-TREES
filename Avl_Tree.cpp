#include <iostream>
#include <algorithm>
using namespace std;

class avlnode
{
    friend class AVL;
    int data;
    int height;
    avlnode *left;
    avlnode *right;

public:
    avlnode(int val = 0)
    {
        data = val;
        height = 1;
        left = right = nullptr;
    }
};

class AVL
{
private:
    avlnode *root;

    int getHeight(avlnode *node)
    {
        return node ? node->height : 0;
    }

    void updateHeight(avlnode *node)
    {
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }

    int getBalance(avlnode *node)
    {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    avlnode *rightRotate(avlnode *y)
    {
        avlnode *x = y->left;
        avlnode *T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    avlnode *leftRotate(avlnode *x)
    {
        avlnode *y = x->right;
        avlnode *T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // used by both insert and remove
    avlnode *rebalance(avlnode *node)
    {
        updateHeight(node);
        int balance = getBalance(node);

        // left-heavy
        if (balance > 1 && getBalance(node->left) >= 0)      // LL
        {
            return rightRotate(node);
        }
        if (balance > 1 && getBalance(node->left) < 0)       // LR
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // right-heavy
        if (balance < -1 && getBalance(node->right) <= 0)    // RR
        {
            return leftRotate(node);
        }
        if (balance < -1 && getBalance(node->right) > 0)     // RL
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    avlnode *insert(avlnode *curr, int val)
    {
        if (curr == nullptr)
        {
            return new avlnode(val);
        }
        if (val < curr->data)
        {
            curr->left = insert(curr->left, val);
        }
        else if (val > curr->data)
        {
            curr->right = insert(curr->right, val);
        }
        else
        {
            return curr; // no duplicates
        }
        return rebalance(curr);
    }

    avlnode *remove(avlnode *curr, int val)
    {
        if (curr == nullptr)
        {
            return nullptr;
        }

        if (val < curr->data)
        {
            curr->left = remove(curr->left, val);
        }
        else if (val > curr->data)
        {
            curr->right = remove(curr->right, val);
        }
        else
        {
            // degree 0 or 1
            if (curr->left == nullptr || curr->right == nullptr)
            {
                avlnode *ch = (curr->left != nullptr) ? curr->left : curr->right;
                delete curr;
                return ch; // may be nullptr for a leaf
            }

            // degree 2: copy inorder predecessor (max of left subtree)
            avlnode *pred = curr->left;
            while (pred->right != nullptr)
            {
                pred = pred->right;
            }
            curr->data = pred->data;
            curr->left = remove(curr->left, pred->data);
        }

        return rebalance(curr);
    }

    void inorder(avlnode *node)
    {
        if (node == nullptr)
        {
            return;
        }
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void destroy(avlnode *node)
    {
        if (node == nullptr)
        {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVL()
    {
        root = nullptr;
    }

    void insert(int val)
    {
        root = insert(root, val);
    }

    void remove(int val)
    {
        root = remove(root, val);
    }

    void inorder()
    {
        inorder(root);
        cout << endl;
    }

    int getHeight()
    {
        return getHeight(root);
    }

    ~AVL()
    {
        destroy(root);
    }
};

int main()
{
    AVL avl;

    avl.insert(10);
    avl.insert(20);
    avl.insert(30);
    avl.insert(40);
    avl.insert(50);
    avl.insert(25);

    avl.inorder();                    // 10 20 25 30 40 50
    cout << "Height: " << avl.getHeight() << endl;

    avl.remove(40);                   // degree 1
    avl.inorder();                    // 10 20 25 30 50
    cout << "Height: " << avl.getHeight() << endl;

    avl.remove(20);                   // degree 2
    avl.inorder();                    // 10 25 30 50
    cout << "Height: " << avl.getHeight() << endl;

    avl.remove(10);                   // degree 0 (leaf)
    avl.inorder();                    // 25 30 50
    cout << "Height: " << avl.getHeight() << endl;

    return 0;
}