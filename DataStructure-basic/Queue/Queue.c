#include "Queue.h"

// 入队
void QueuePush(Queue* queue, QueueDataType x)
{
	assert(queue);
	QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
	if (newNode == NULL)
	{
		perror("malloc failed");
		exit(1);
	}
	newNode->data = x;
	newNode->next = NULL;
	if (queue->head == NULL)
	{
		queue->head = queue->tail = newNode;
	}
	else
	{
		queue->tail->next = newNode;
		queue->tail = newNode;
	}
}

// 出队
void QueuePop(Queue* queue)
{
	assert(queue && queue->head);
	if (queue->head == queue->tail)
	{
		free(queue->head);
		queue->head = queue->tail = NULL;
	}
	else
	{
		QueueNode* del = queue->head;
		queue->head = queue->head->next;
		free(del);
		del = NULL;
	}
}

// 销毁队列
void QueueDestroy(Queue* queue)
{
	assert(queue);
	QueueNode* del = queue->head;
	while (del)
	{
		queue->head = queue->head->next;
		free(del);
		del = queue->head;
	}
	queue->head = queue->tail = NULL;
}

// 取队首元素
QueueDataType QueueFront(Queue* queue)
{
	assert(queue && queue->head);
	return queue->head->data;
}

// 取队尾元素
QueueDataType QueueBack(Queue* queue)
{
	assert(queue && queue->head);
	return queue->tail->data;
}

// 判断队列是否为空
bool QueueEmpty(Queue* queue)
{
	if (queue->head == NULL)
		return true;
	else
		return false;
}