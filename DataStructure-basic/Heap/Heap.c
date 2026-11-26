#define _CRT_SECURE_NO_WARNINGS 1
#include "Heap.h"

// 初始化
void HeapInit(Heap* heap)
{
	assert(heap);
	heap->arr = NULL;
	heap->size = heap->capacity = 0;
}

// 销毁
void HeapDestry(Heap* heap)
{
	assert(heap);
	if (heap->arr)
	{
		free(heap->arr);
		heap->arr = NULL;
	}
	heap->size = heap->capacity = 0;
}

// 交换
void Swap(int* a, int* b)
{
	int tmp = *a;
	*a = *b;
	*b = tmp;
}

// 向上调整
void AdjustUp(int* arr, int child)
{
	assert(arr);
	int parent = (child - 1) / 2;
	while (parent >= 0)
	{
		if (arr[child] > arr[parent])
		{
			Swap(&arr[child], &arr[parent]);
			child = parent;
			parent = (child - 1) / 2;
		}
		else
		{
			break;
		}
	}
}

// 向下调整
void AdjustDown(int* arr, int parent, int n)
{
	assert(arr);
	int child = parent * 2 + 1;
	while (child < n)
	{
		if (child + 1 < n && arr[child] < arr[child + 1])
		{
			child++;
		}
		if (arr[parent] < arr[child])
		{
			Swap(&arr[parent], &arr[child]);
			parent = child;
			child = parent * 2 + 1;
		}
		else
		{
			break;
		}
	}
}

// 入堆
void HeapPush(Heap* heap, int x)
{
	assert(heap);
	if (heap->size = heap->capacity)
	{
		int newCapacity = heap->capacity = 0 ? 4 : 2 * heap->capacity;
		int* tmp = (int*)realloc(heap->arr, sizeof(int) * newCapacity);
		if (tmp == NULL)
		{
			perror("realloc failed");
			exit(1);
		}
		heap->arr = tmp;
		heap->capacity = newCapacity;
	}
	heap->arr[heap->size] = x;
	heap->size++;
	AdjustUp(heap->arr, heap->size - 1);
}

// 出堆
void HeapPop(Heap* heap)
{
	assert(heap && heap->arr);
	Swap(&heap->arr[0], &heap->arr[heap->size - 1]);
	heap->size--;
	AdjustDown(heap->arr, 0, heap->size);
}

// 判空
bool HeapEmpty(Heap* heap)
{
	assert(heap);
	return heap->size;
}

// 堆排序
// 这里是大堆--升序
void HeapSort(int* arr, int n)
{
	assert(arr);
	int parent = (n - 1 - 1) / 2;
	// 建堆
	while (parent >= 0)
	{
		AdjustDown(arr, parent, n);
		parent--;
	}
	while (n > 0)
	{
		Swap(&arr[0], &arr[n - 1]);
		n--;
		AdjustDown(arr, 0, n);
	}
}

//void CreateNDate()
//{
//	// 造数据
//	int n = 10000;
//	srand(time(0));
//	const char* file = "data.txt";
//	FILE* fin = fopen(file, "w");
//	if (fin == NULL)
//	{
//		perror("fopen error");
//		return;
//	}
//
//	for (size_t i = 0; i < n; ++i)
//	{
//		int x = rand() % 1000000;
//		fprintf(fin, "%d\n", x);
//	}
//
//	fclose(fin);
//}

// TOP-K 问题
// 求前K个最大的数据
void PrintTopK(int k)
{
	FILE* data = fopen("data.txt", "r");
	if (data == NULL)
	{
		perror("fopen failed");
		exit(1);
	}
	int* topHeap = (int*)malloc(sizeof(int) * k);
	if (topHeap == NULL)
	{
		perror("malloc failed");
		exit(1);
	}
	for (int i = 0;i < k;i++)
	{
		fscanf(data, "%d", &topHeap[i]);
	}
	for (int i = 1;i < k;i++)
	{
		AdjustUp(topHeap, i);
	}
	int x = 0;
	while (fscanf(data, "%d", &x) != EOF)
	{
		if (x < topHeap[0])
		{
			topHeap[0] = x;
			AdjustDown(topHeap, 0, k);
		}
	}
	for (int i = 0;i < k;i++)
	{
		printf("%d\n", topHeap[i]);
	}
}