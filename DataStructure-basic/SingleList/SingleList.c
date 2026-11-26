#include "SingleList.h"

// 创建结点
SLTNode* SLTBuyNode(SLTDataType x)
{
	SLTNode* newNode = (SLTNode*)malloc(sizeof(SLTNode));
	if (newNode == NULL)
	{
		perror("malloc failed");
		exit(1);
	}
	newNode->data = x;
	newNode->next = NULL;
	return newNode;
}

// 打印链表
void SLTPrint(SLTNode* plist)
{
	assert(plist);
	while (plist)
	{
		printf("%d -> ", plist->data);
		plist = plist->next;
	}
	printf("NULL\n");
}

// 尾插
void SLTPushBack(SLTNode** pplist, SLTDataType x)
{
	assert(pplist);
	// 创建结点
	SLTNode* newNode = SLTBuyNode(x);
	// 插入数据
	// 判断链表是否为空
	if (*pplist == NULL) // 为空
	{
		*pplist = newNode;
	}
	else // 不为空
	{
		SLTNode* pcur = *pplist;
		while (pcur->next)
		{
			pcur = pcur->next;
		}
		pcur->next = newNode;
	}
	
}

// 头插
void SLTPushFront(SLTNode** pplist, SLTDataType x)
{
	assert(pplist);
	// 创建结点
	SLTNode* newNode = SLTBuyNode(x);
	// 插入数据
	newNode->next = *pplist;
	*pplist = newNode;
}

// 尾删
//void SLTPopBack(SLTNode** pplist)
//{
//	assert(pplist && *pplist);
//	// 当只有一个结点时
//	if ((*pplist)->next == NULL)
//	{
//		free(*pplist);
//		*pplist = NULL;
//	}
//	else // 不只有一个结点时
//	{
//		SLTNode* pre = NULL;
//		SLTNode* plist = *pplist;
//		while (plist->next)
//		{
//			pre = plist;
//			plist = (plist)->next;
//		}
//		pre->next = NULL;
//		free(plist);
//		plist = NULL;
//	}
//}

// 尾删2
void SLTPopBack(SLTNode** pplist)
{
	assert(pplist && *pplist);
	// 当只有一个结点时
	if ((*pplist)->next == NULL)
	{
		free(*pplist);
		*pplist = NULL;
	}
	else // 不只有一个结点时
	{
		SLTNode* plist = *pplist;
		while ((plist->next)->next)
		{
			plist = plist->next;
		}
		free(plist->next);
		plist->next = NULL;
	}
}

// 头删
void SLTPopFront(SLTNode** pplist)
{
	assert(pplist && *pplist);
	//删除数据
	SLTNode* next = (*pplist)->next;
	free(*pplist);
	*pplist = next;
}

// 查找
SLTNode* SLTFind(SLTNode* plist, SLTDataType x)
{
	assert(plist);
	while (plist)
	{
		if (plist->data == x)
		{
			return plist;
		}
		plist = plist->next;
	}
	return NULL;
}

// 指定位置前插入
void SLTInsert(SLTNode** pplist, SLTNode* pst, SLTDataType x)
{
	assert(pst && pplist);
	SLTNode* newNode = SLTBuyNode(x);
	// 当pst指向第一个结点时(头插)
	if (pst == *pplist)
	{
		newNode->next = *pplist;
		*pplist = newNode;
		// SLTPushFront(pplist, x);
	}
	// pst指向其他结点时
	else {
		SLTNode* pre = *pplist;
		// 让pre走到pst的前一个结点
		while (pre->next != pst)
		{
			pre = pre->next;
		}
		newNode->next = pst;
		pre->next = newNode;
	}
}

// 指定位置后插入
void SLTInsertAfter(SLTNode* pst, SLTDataType x)
{
	assert(pst);
	SLTNode* newNode = SLTBuyNode(x);
	newNode->next = pst->next;
	pst->next = newNode;
}

// 删除pst位置结点
void SLTErase(SLTNode** pplist, SLTNode* pst)
{
	assert(pplist && pst);
	// pst为第一个结点(头删)
	if (pst == *pplist)
	{
		*pplist = (*pplist)->next;
		free(pst);
		pst = NULL;
	}
	else {
		SLTNode* pre = *pplist;
		while (pre->next != pst)
		{
			pre = pre->next;
		}
		pre->next = pst->next;
		free(pst);
		pst = NULL;
	}
}

// 删除pst位置后的结点
void SLTEraseAfter(SLTNode* pst)
{
	assert(pst && pst->next);
	SLTNode* del = pst->next;
	pst->next = del->next;
	free(del);
	del = NULL;
}

// 销毁链表
void SLTDestroy(SLTNode** pplist)
{
	assert(pplist);
	SLTNode* pre = *pplist;
	SLTNode* pcur = *pplist;
	while (pcur)
	{
		pcur = pcur->next;
		free(pre);
		pre = pcur;
	}
	*pplist = NULL;
}