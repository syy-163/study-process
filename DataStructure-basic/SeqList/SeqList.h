#pragma once

//顺序表
typedef int SLDataType;	//顺序表元素类型

#define N 10
typedef struct StaticSeqList	//静态顺序表
{
	SLDataType data[N];
	int size;
}SSL;

typedef struct DynamicSeqList	//动态顺序表
{
	SLDataType* data;
	int size;
	int capacity;
}DSL;


//动态顺序表的实现
void SLInit(DSL* dsl);	//初始化
void SLPrint(DSL* dsl);	//打印顺序表
void SLCheckCapacity(DSL* dsl);	//判断空间是否已满，并进行扩容
void SLPushBack(DSL* dsl, SLDataType x);	//尾插
void SLPushFront(DSL* dsl, SLDataType x);	//头插
void SLPopBack(DSL* dsl);	//尾删
void SLPopFront(DSL* dsl);	//头删
void SLInsert(DSL* dsl, int pst, SLDataType x);	//任意位置插入
void SLErase(DSL* dsl, int pst);	//任意位置删除
int SLFind(DSL* dsl, SLDataType x);	//查找元素
void SLDestroy(DSL* dsl);	//销毁顺序表
