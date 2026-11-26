#pragma once
#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#include<stdbool.h>

// 栈的结构
typedef int StackDataType;
typedef struct Stack
{
	StackDataType* arr;
	int top;
	int capacity;
}Stack;

// 入栈
void StackPush(Stack* Stack, StackDataType x);

// 出栈
void StackPop(Stack* Stack);

// 取栈顶元素
StackDataType StackTop(Stack* Stack);

// 销毁
void StackDestroy(Stack* Stack);

// 判断栈是否为空
bool StackEmpty(Stack* Stack);