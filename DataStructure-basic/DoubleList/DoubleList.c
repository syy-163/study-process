#include"DoubleList.h"

//创建结点
ListNode* BuyNode(ListNodeDataType x)
{
	ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
	if (newNode == NULL)
	{
		perror("malloc failed");
		exit(1);
	}
	newNode->data = x;
	newNode->next = NULL;
	newNode->prev = NULL;
	return newNode;
}

//初始化链表
void ListInit(ListNode** phead)
{
	assert(*phead && phead);
	*phead = BuyNode(-1);
	(*phead)->next = *phead;
	(*phead)->prev = *phead;
}

//打印链表
void ListPrint(ListNode* head)
{
	assert(head);
	ListNode* pcur = head->next;
	printf("head <-> ");
	while (pcur != head)
	{
		printf("%d <-> ", pcur->data);
		pcur = pcur->next;
	}
	printf("head\n");
}

//判断链表是否为空
bool IsEmpty(ListNode* head)
{
	assert(head);
	if (head->next == head)
	{
		return true;
	}
	else
	{
		return false;
	}
}

//尾插
void ListPushBack(ListNode* head, ListNodeDataType x)
{
	assert(head);
	ListNode* tail = head->prev;
	ListNode* newNode = BuyNode(x);
	newNode->next = head;
	newNode->prev = tail;
	head->prev = newNode;
	tail->next = newNode;
}

//头插
void ListPushFront(ListNode* head, ListNodeDataType x)
{
	assert(head);
	ListNode* next = head->next;
	ListNode* newNode = BuyNode(x);
	newNode->next = next;
	newNode->prev = head;
	next->prev = newNode;
	head->next = newNode;
}

//尾删
void ListPopBack(ListNode* head)
{
	assert(head);
	ListNode* del = head->prev;
	head->prev = del->prev;
	del->prev->next = head;
	free(del);
	del = NULL;
}

//头删
void ListPopFront(ListNode* head)
{
	assert(head);
	ListNode* del = head->next;
	head->next = del->next;
	del->next->prev = head;
	free(del);
	del = NULL;
}

//查找
ListNode* ListFind(ListNode* head, ListNodeDataType x)
{
	assert(head);
	ListNode* pcur = head->next;
	while (pcur != head)
	{
		if (pcur->data == x)
		{
			return pcur;
		}
		pcur = pcur->next;
	}
	return NULL;
}

//任意位置的后面插入
void ListInsert(ListNode* pst, ListNodeDataType x)
{
	assert(pst);
	ListNode* newNode = BuyNode(x);
	newNode->next = pst->next;
	newNode->prev = pst;
	pst->next = newNode;
	newNode->next->prev = newNode;
}

//任意位置的删除
void ListErase(ListNode* pst)
{
	assert(pst);
	pst->prev->next = pst->next;
	pst->next->prev = pst->prev;
	free(pst);
	pst = NULL;
}

//销毁链表
void ListDestroy(ListNode** phead)
{
	assert(phead && *phead);
	ListNode* pcur = (*phead)->next;
	while (pcur != *phead)
	{
		pcur = pcur->next;
		free(pcur->prev);
	}
	free(pcur);
	*phead = NULL;
}