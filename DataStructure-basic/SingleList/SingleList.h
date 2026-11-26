#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// 数据类型
typedef int SLTDataType;

// 单链表
typedef struct SingleListNode
{
	SLTDataType data;
	struct SingleListNode* next;
}SLTNode;

// 创建结点
SLTNode* SLTBuyNode(SLTDataType x);

// 打印链表
void SLTPrint(SLTNode* plist);

// 尾插
void SLTPushBack(SLTNode** pplist, SLTDataType x);

// 头插
void SLTPushFront(SLTNode** pplist, SLTDataType x);

// 尾删
void SLTPopBack(SLTNode** pplist);

// 头删
void SLTPopFront(SLTNode** pplist);

// 查找
SLTNode* SLTFind(SLTNode* plist, SLTDataType x);

// 指定位置前插入
void SLTInsert(SLTNode** pplist, SLTNode* pst, SLTDataType x);

// 指定位置后插入
void SLTInsertAfter(SLTNode* pst, SLTDataType x);

// 删除pst位置的结点
void SLTErase(SLTNode** pplist, SLTNode* pst);

// 删除pst后面的结点
void SLTEraseAfter(SLTNode* pst);

// 销毁链表
void SLTDestroy(SLTNode** pplist);