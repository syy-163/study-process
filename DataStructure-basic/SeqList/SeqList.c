#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include "SeqList.h" 

//动态顺序表的实现
//初始化
void SLInit(DSL* dsl)
{
	dsl->data = NULL;
	dsl->size = 0;
	dsl->capacity = 0;
}

//打印顺序表
void SLPrint(DSL* dsl)
{
	assert(dsl);
	for (int i = 0;i < dsl->size;i++)
		printf("%d ", dsl->data[i]);
	printf("\n");
}

//判断空间是否已满,并扩容
void SLCheckCapacity(DSL* dsl)
{
	if (dsl->size == dsl->capacity)
	{
		//动态申请，双倍扩容
		int newcapacity = (dsl->capacity == 0) ? 4 : 2 * dsl->capacity;
		SLDataType* tmp = (SLDataType*)realloc(dsl->data, newcapacity * sizeof(SLDataType));
		if (tmp == NULL)
		{
			perror("realloc fail");
			exit(1);
		}
		dsl->data = tmp;
		dsl->capacity = newcapacity;
	}
}

//尾插
void SLPushBack(DSL* dsl, SLDataType x)
{
	assert(dsl);
	//判断空间是否已满
	SLCheckCapacity(dsl);
	//插入数据
	dsl->data[dsl->size++] = x;
}

//头插
void SLPushFront(DSL* dsl, SLDataType x)
{
	assert(dsl);
	//判断空间是否已满
	SLCheckCapacity(dsl);
	//插入数据
	for (int i = dsl->size;i > 0;i--)
	{
		dsl->data[i] = dsl->data[i - 1];
	}
	dsl->data[0] = x;
	//调整有效数据个数
	dsl->size++;
}

//尾删
void SLPopBack(DSL* dsl)
{
	assert(dsl && dsl->size);
	dsl->size--;
}

//头删
void SLPopFront(DSL* dsl)
{
	assert(dsl && dsl->size);
	for (int i = 1;i < dsl->size;i++)
	{
		dsl->data[i - 1] = dsl->data[i];
	}
	//更新有效数据个数
	dsl->size--;
}

//任意位置插入
void SLInsert(DSL* dsl, int pst, SLDataType x)
{
	assert(dsl && pst >= 0 && pst <= dsl->size);
	//判断是否需要增容
	SLCheckCapacity(dsl);
	//插入数据
	for (int i = dsl->size;i > pst;i--)
	{
		dsl->data[i] = dsl->data[i - 1];
	}
	dsl->data[pst] = x;
	//更新有效数据个数
	dsl->size++;
}

//任意位置删除
void SLErase(DSL* dsl, int pst)
{
	assert(dsl && pst >= 0 && pst < dsl->size);
	//删除数据
	for (int i = pst;i < dsl->size - 1;i++)
	{
		dsl->data[i] = dsl->data[i + 1];
	}
	//更新有效数据个数
	dsl->size--;
}

//查找数据
int SLFind(DSL* dsl, SLDataType x)
{
	for (int i = 0;i < dsl->size;i++)
	{
		if (x == dsl->data[i])
			return i;
	}
	return -1;
}

//销毁顺序表
void SLDestroy(DSL* dsl)
{
	assert(dsl);
	if (dsl->data)
	{
		free(dsl->data);
		dsl->data = NULL;
	}
	dsl->size = 0;
	dsl->capacity = 0;
}