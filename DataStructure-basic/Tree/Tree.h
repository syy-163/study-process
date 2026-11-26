#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef int BinaryTreeDataType;

// 遍历二叉树
typedef struct BinaryTreeNode
{
	BinaryTreeDataType data;
	struct BinaryTreeNode* left;
	struct BinaryTreeNode* right;
}BTNode;

// 创建结点
BTNode* BuyBTNode(BinaryTreeDataType val);

// 前序遍历
void preOrder(BTNode* root);

// 中序遍历
void inOrder(BTNode* root);

// 后序遍历
void postOrder(BTNode* root);

// 结点个数
size_t BinaryTreeSize(BTNode* root);

// 叶子结点个数
size_t BinaryTreeLeafSize(BTNode* root);

// 第K层的结点个数
size_t BinaryTreeLevelKSize(BTNode* root, size_t k);

// 二叉树的深度
size_t BinaryTreeDepth(BTNode* root);

// 二叉树查找
BTNode* BinaryTreeFind(BTNode* root, BinaryTreeDataType x);

// 二叉树销毁
void BinaryTreeDestroy(BTNode* root);

// 层序遍历
void LevelOrder(BTNode* root);