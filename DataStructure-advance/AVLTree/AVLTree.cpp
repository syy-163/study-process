#include <iostream>
#include <assert.h>
using namespace std;

template<class T>
struct AVLNode
{
    AVLNode(const T& data = T())
    :_left(nullptr)
    ,_right(nullptr)
    ,_parent(nullptr)
    ,_key(data)
    ,_bf(0)
    {}

    AVLNode<T>* _left;
    AVLNode<T>* _right;
    AVLNode<T>* _parent;
    T _key;
    int _bf;
};

template<class T>
class AVLTree
{
    typedef AVLNode<T> Node;
public:
    AVLTree()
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

        while(parent)
        {
            if(cur == parent->_left) parent->_bf -= 1;
            else parent->_bf += 1;

            if(parent->_bf == 0)
                break;
            else if(parent->_bf == 1 || parent->_bf == -1)
            {
                cur = parent;
                parent = parent->_parent;
            }
            else if(parent->_bf == 2 || parent->_bf == -2)
            {
                if(parent->_bf == 2 && cur->_bf == 1) RotateL(parent);
                else if(parent->_bf == -2 && cur->_bf == -1) RotateR(parent);
                else if(parent->_bf == 2 && cur->_bf == -1) RotateRL(parent);
                else if(parent->_bf == -2 && cur->_bf == 1) RotateLR(parent);
                else assert(false);

                break;
            }
            else
            {
                assert(false);
            }
        }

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

        curL->_bf = Parent->_bf = 0;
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

        curR->_bf = Parent->_bf = 0;
    }

    // 左右双旋
	void RotateLR(Node* Parent)
    {
        Node* curL = Parent->_left;
        Node* curLR = curL->_right;
        int bf = curLR->_bf;

        RotateL(curL);
        RotateR(Parent);

        if(bf == 1)
        {
            curLR->_bf = 0;
            curL->_bf = -1;
            Parent->_bf = 0;
        }
        else if(bf == -1)
        {
            curLR->_bf = 0;
            curL->_bf = 0;
            Parent->_bf = 1;
        }
        else if(bf == 0)
        {
            curLR->_bf = 0;
            curL->_bf = 0;
            Parent->_bf = 0;
        }
        else
        {
            assert(false);
        }
    }

    // 右左双旋
	void RotateRL(Node* Parent)
    {
        Node* curR = Parent->_right;
        Node* curRL = curR->_left;
        int bf = curRL->_bf;

        RotateR(curR);
        RotateL(Parent);

        if(bf == 1)
        {
            curRL->_bf = 0;
            curR->_bf = 0;
            Parent->_bf = -1;
        }
        else if(bf == -1)
        {
            curRL->_bf = 0;
            curR->_bf = 1;
            Parent->_bf = 0;
        }
        else if(bf == 0)
        {
            curRL->_bf = 0;
            curR->_bf = 0;
            Parent->_bf = 0;
        }
        else
        {
            assert(false);
        }
    }


private:
    Node* _root;
};


int main()
{
    // 测试用例 1：普通的随机插入
    // int arr[] = { 16, 3, 7, 11, 9, 26, 18, 14, 15 };
    
    // 测试用例 2：极端测试（一直插入递增数据，看它是否会疯狂左旋）
    // int arr[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    
    // 测试用例 3：极端测试（先降序后升序）
    int arr[] = { 30, 29, 28, 27, 26, 15, 35, 33, 40, 10, 5 };
    
    AVLTree<int> t;
    for (auto e : arr)
    {
        t.Insert(e);
    }

    cout << "中序遍历结果：";
    t.InOrder();

    cout << "节点总数：" << t.Size() << endl;
    // cout << "树的高度：" << t.Height() << endl;
    // cout << "是否是平衡树：" << (t.IsBalance() ? "是" : "否") << endl;

    return 0;
}