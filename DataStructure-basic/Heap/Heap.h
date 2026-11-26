#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

// 以大堆为例

typedef struct Heap
{
	int* arr;
	int size;
	int capacity;
}Heap;

// 初始化
void HeapInit(Heap* heap);

// 销毁
void HeapDestroy(Heap* heap);

// 交换
void Swap(int* a, int* b);

// 向上调整
void AdjustUp(int* arr, int child);

// 向下调整
void AdjustDown(int* arr, int parent, int n);

// 入堆
void HeapPush(Heap* heap, int x);

// 出堆
void HeapPop(Heap* heap);

// 判空
bool HeapEmpty(Heap* heap);

// 堆排序
void HeapSort(int* arr, int n);

// TOP-K 问题
void PrintTopK(int k);