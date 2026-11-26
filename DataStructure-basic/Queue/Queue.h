#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

typedef int QueueDataType;
// 队列结点结构
typedef struct QueueNode
{
	QueueDataType data;
	struct QueueNode* next;
}QueueNode;
// 队列结构
typedef struct Queue
{
	QueueNode* head;
	QueueNode* tail;
}Queue;

// 入队
void QueuePush(Queue* queue, QueueDataType x);

// 出队
void QueuePop(Queue* queue, QueueDataType x);

// 销毁队列
void QueueDestroy(Queue* queue);

// 取队首元素
QueueDataType QueueFront(Queue* queue);

// 取队尾元素
QueueDataType QueueBack(Queue* queue);

bool QueueEmpty(Queue* queue);