#pragma once
#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#include<stdbool.h>

#define ListNodeDataType int

typedef struct ListNode
{
	ListNodeDataType data;
	struct ListNode* next;
	struct ListNode* prev;
}ListNode;

//创建结点
ListNode* BuyNode(ListNodeDataType x);

//初始化链表
void ListInit(ListNode** phead);

//打印链表
void ListPrint(ListNode* head);

//判断链表是否为空
bool IsEmpty(ListNode* head);

//尾插
void ListPushBack(ListNode* head, ListNodeDataType x);

//头插
void ListPushFront(ListNode* head, ListNodeDataType x);

//尾删
void ListPopBack(ListNode* head);

//头删
void ListPopFront(ListNode* head);

//查找
ListNode* ListFind(ListNode* head, ListNodeDataType x);

//任意位置的后面插入
void ListInsert(ListNode* pst, ListNodeDataType x);

//任意位置的删除
void ListErase(ListNode* pst);

//销毁链表
void ListDestroy(ListNode** phead);