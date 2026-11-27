#include <iostream>
using namespace std;

enum Color
{
    RED,
    BLACK
};

template<class T>
struct RBTreeNode
{
    RBTreeNode(const T& data = T())
    :_left(nullptr)
    ,_right(nullptr)
    ,_parent(nullptr)
    ,_color(RED)
    ,_key(data)
    {}

    RBTreeNode<T>* _left;
    RBTreeNode<T>* _right;
    RBTreeNode<T>* _parent;
    Color _color;
    T _key;
};

template<class T>
class RBTree
{
public:
    typedef RBTreeNode<T> Node;

    RBTree()
    :_root(nullptr)
    {}

    void InOrder()
    {
        _InOrder(_root);
        cout << endl;
    }

    size_t Size()
    {
        return _Size(_root);
    }

    bool Insert(const T& key)
    {
        if (_root == nullptr)
        {
            _root = new Node(key);
            _root->_color = BLACK;
            return true;
        }

        Node* root = _root;
        Node* tmp = root;
        while (root != nullptr)
        {
            if (key > root->_key)
            {
                tmp = root;
                root = root->_right;
            }
            else if (key < root->_key)
            {
                tmp = root;
                root = root->_left;
            }
            else
            {
                return false;
            }
        }

        Node* cur = new Node(key);
        if (key < tmp->_key)
        {
            tmp->_left = cur;
        }
        else if (key > tmp->_key)
        {
            tmp->_right = cur;
        }
        cur->_parent = tmp;
        Node* parent = tmp;

        while(parent && parent->_color == RED)
        {
            Node* grandparent = parent->_parent;
            if(parent == grandparent->_left) // parent is on the left
            {
                Node* uncle = grandparent->_right;
                if(uncle && uncle->_color == RED) // uncle exists and the color of uncle is red
                {
                    grandparent->_color = RED;
                    parent->_color = uncle->_color = BLACK;
                    cur = grandparent;
                    parent = cur->_parent;
                }
                else // uncle doesn't exist or exists but the color of uncle is black
                {
                    if(cur == parent->_left) // cur is parent's left
                    {
                        RotateR(grandparent);
                        parent->_color = BLACK;
                        grandparent->_color = RED;
                    }
                    else // cur is parent's right
                    {
                        RotateLR(grandparent);
                        cur->_color = BLACK;
                        grandparent->_color = RED;
                    }
                }
            }
            else // parent is on the right
            {
                Node* uncle = grandparent->_left;
                if(uncle && uncle->_color == RED) // uncle exists and the color of uncle is red
                {
                    grandparent->_color = RED;
                    parent->_color = uncle->_color = BLACK;
                    cur = grandparent;
                    parent = cur->_parent;
                }
                else // uncle doesn't exist or exists but the color of uncle is black
                {
                    if(cur == parent->_right) // cur is parent's right
                    {
                        RotateL(grandparent);
                        parent->_color = BLACK;
                        grandparent->_color = RED;
                    }
                    else // cur is parent's left
                    {
                        RotateRL(grandparent);
                        cur->_color = BLACK;
                        grandparent->_color = RED;
                    }
                }
            }
        }

        _root->_color = BLACK;

        return true;
    }

private:

    void _InOrder(Node* root)
    {
        if (root == nullptr) return;
        _InOrder(root->_left);
        cout << root->_key << " ";
        _InOrder(root->_right);
    }

    size_t _Size(Node* root)
    {
        if(root == nullptr) return 0;

        return _Size(root->_left) + _Size(root->_right) + 1;
    }

    // 右单旋
	void RotateR(Node* Parent)
    {
        Node* curL = Parent->_left;
        Node* Parentparent = Parent->_parent;

        curL->_parent = Parentparent;
        if(Parentparent != nullptr) 
        {
            if(Parent == Parentparent->_left) Parentparent->_left = curL;
            if(Parent == Parentparent->_right) Parentparent->_right = curL;
        }
        else
        {
            _root = curL;
        }
        Parent->_left = curL->_right;
        if(curL->_right != nullptr) curL->_right->_parent = Parent;
        curL->_right = Parent;
        Parent->_parent = curL;

    }

    // 左单旋
	void RotateL(Node* Parent)
    {
        Node* curR = Parent->_right;
        Node* Parentparent = Parent->_parent;

        curR->_parent = Parentparent;
        if(Parentparent != nullptr)
        {
            if(Parentparent->_left == Parent) Parentparent->_left = curR;
            if(Parentparent->_right == Parent) Parentparent->_right = curR;
        }
        else
        {
            _root = curR;
        }
        Parent->_right = curR->_left;
        if(curR->_left != nullptr) curR->_left->_parent = Parent;
        curR->_left = Parent;
        Parent->_parent = curR;

    }

    // 左右双旋
	void RotateLR(Node* Parent)
    {
        Node* curL = Parent->_left;

        RotateL(curL);
        RotateR(Parent);

    }

    // 右左双旋
	void RotateRL(Node* Parent)
    {
        Node* curR = Parent->_right;

        RotateR(curR);
        RotateL(Parent);

    }

public:
    // 验证红黑树的性质
    bool IsBalance()
    {
        if (_root && _root->_color == RED) return false;

        int refNum = -1; // 用于记录最左路径的黑色节点数作为基准
        return _CheckBlackCount(_root, 0, refNum) && _IsBalance(_root);
    }

private:
    // 检查是否连续红节点，以及每条路径的黑节点数是否一致
    bool _IsBalance(Node* root)
    {
        if (root == nullptr) return true;
        
        // 1. 不能有连续的红节点
        if (root->_color == RED)
        {
            if (root->_left && root->_left->_color == RED) return false;
            if (root->_right && root->_right->_color == RED) return false;
        }
        
        return _IsBalance(root->_left) && _IsBalance(root->_right);
    }

    // 统计每条路径的黑节点数量
    bool _CheckBlackCount(Node* root, int curNum, int& refNum)
    {
        if (root == nullptr)
        {
            if (refNum == -1) {
                refNum = curNum; // 记录第一条路径的黑节点数
            } else if (curNum != refNum) {
                return false; // 其他路径和基准不一致
            }
            return true;
        }

        if (root->_color == BLACK) curNum++;

        return _CheckBlackCount(root->_left, curNum, refNum) 
            && _CheckBlackCount(root->_right, curNum, refNum);
    }

    RBTreeNode<T>* _root;
};

int main()
{
    RBTree<int> t;
    // 插入大量的随机数据，或者递增/递减的极端数据
    int arr[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15, 1, 2, 3, 4, 5, 100, 99, 88 };
    
    for (auto e : arr)
    {
        t.Insert(e);
    }

    t.InOrder();
    cout << "是否是合法的红黑树: " << (t.IsBalance() ? "是" : "否") << endl;

    return 0;
}