#include "Tree.h"

// 创建结点
BTNode* BuyBTNode(BinaryTreeDataType val)
{
	BTNode* newNode = (BTNode*)malloc(sizeof(BTNode));
	if (newNode == NULL)
	{
		perror("malloc failed");
		exit(1);
	}
	newNode->data = val;
	newNode->left = newNode->right = NULL;
}

// 前序遍历
void preOrder(BTNode* root)
{
	if (root == NULL)
	{
		printf("NULL ");
		return;
	}
	printf("%d ", root->data);
	preOrder(root->left);
	preOrder(root->right);
}

// 中序遍历
void inOrder(BTNode* root)
{
	if (root == NULL)
	{
		printf("NULL ");
		return;
	}
	inOrder(root->left);
	printf("%d ", root->data);
	inOrder(root->right);
}

// 后序遍历
void postOrder(BTNode* root)
{
	if (root == NULL)
	{
		printf("NULL ");
		return;
	}
	postOrder(root->left);
	postOrder(root->right);
	printf("%d ", root->data);
}

// 结点个数
size_t BinaryTreeSize(BTNode* root)
{
	if (root == NULL)
		return 0;
	return 1 + BinaryTreeSize(root->left) + BinaryTreeSize(root->right);
}

// 叶子结点个数
size_t BinaryTreeLeafSize(BTNode* root)
{
	if (root == NULL)
	{
		return 0;
	}
	else if (root->left == NULL && root->right == NULL)
	{
		return 1;
	}
	return BinaryTreeLeafSize(root->left) + BinaryTreeLeafSize(root->right);
}

// 第K层的结点个数
size_t BinaryTreeLevelKSize(BTNode* root, size_t k)
{
	if (root == NULL)
		return 0;
	if (k == 1)
		return 1;
	return BinaryTreeLevelKSize(root->left, k - 1) + BinaryTreeLevelKSize(root->right, k - 1);
}

// 二叉树的深度
size_t BinaryTreeDepth(BTNode* root)
{
	if (root == NULL)
	{
		return 0;
	}
	
	return BinaryTreeDepth(root->left) < BinaryTreeDepth(root->right) ? (1 + BinaryTreeDepth(root->right)) : (1 + BinaryTreeDepth(root->left));
}

// 二叉树查找
BTNode* BinaryTreeFind(BTNode* root, BinaryTreeDataType x)
{
	if (root == NULL)
	{
		return NULL;
	}
	if (root->data == x)
	{
		return root;
	}
	return BinaryTreeFind(root->left, x) == NULL ? BinaryTreeFind(root->right, x) : BinaryTreeFind(root->left, x);
}

// 二叉树销毁
void BinaryTreeDestroy(BTNode* root)
{
	if (root == NULL)
	{
		return;
	}
	BinaryTreeDestroy(root->left);
	BinaryTreeDestroy(root->right);
	free(root);
}

// 层序遍历--需要借助队列
//void LevelOrder(BTNode* root)
//{
//	if (root == NULL)
//	{
//		printf("NULL ");
//		return;
//	}
//	printf("%d ", root->data);
//	if (root->left)
//		QueuePush(queue, root->left);
//	if (root->right)
//		QueuePush(queue, root->right);
//	BTNode* new = QueueFront(queue);
//}