#include "Stack.h"

// 入栈
void StackPush(Stack* Stack, StackDataType x)
{
	assert(Stack);
	// 判断空间是否足够
	if (Stack->capacity == Stack->top)
	{
		int newCapacity = Stack->capacity == 0 ? 4 : 2 * Stack->capacity;
		StackDataType* newArr = (StackDataType*)realloc(Stack->arr, newCapacity * sizeof(StackDataType));
		if (newArr == NULL)
		{
			perror("realloc failed");
			exit(1);
		}
		Stack->arr = newArr;
		Stack->capacity = newCapacity;
	}
	Stack->arr[Stack->top] = x;
	Stack->top++;
}

// 出栈
void StackPop(Stack* Stack)
{
	assert(Stack && Stack->arr && Stack->top);
	Stack->top--;
}

// 取栈顶元素
StackDataType StackTop(Stack* Stack)
{
	assert(Stack && Stack->arr && Stack->top);
	return Stack->arr[Stack->top - 1];
}

// 销毁
void StackDestroy(Stack* Stack)
{
	assert(Stack);
	if (Stack->arr)
	{
		free(Stack->arr);
		Stack->arr = NULL;
	}
	Stack->top = Stack->capacity = 0;
}

// 判断栈是否为空
bool StackEmpty(Stack* Stack)
{
	if (Stack->top)
		return false;
	else
		return true;
}