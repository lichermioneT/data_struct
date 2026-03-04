/*
 *1.动态增长的数组
 *2.数据再数组中是连续的
 *缺点
 *1.头插头删 ON 
 *2.增容很浪费空间的
 *优点
 *1.随机访问的
 *2.缓存命中率比较高的，(缓冲区:类似的)
 */

/*
 *缓存会加载一段数据。因为顺序表是一段连续的空间的。
 */

/*
 *深入理解计算机系统
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef int seqListDataType;
#define N 10

// 静态顺序表存储数据的(固定大小的)
struct SeqList
{
    seqListDataType a[N];
    size_t size;
};

// 动态顺序表
typedef struct seqList
{
    seqListDataType* data; // 指针
    size_t size;           // 有效数据的个数
    size_t capacity;       // 指针的大小
}seqList;

// 初始化数据
void seqInit(seqList* ps)
{
    seqListDataType* temp = (seqListDataType*)malloc(sizeof(seqListDataType) * 4);
    if(temp == NULL)
    {
        printf("内存申请失败\n");
        exit(-1);
    }
    ps->data = temp;
    ps->size = 0;
    ps->capacity = 4;
}

void seqListCheckCapacity(seqList*ps)
{
    assert(ps != NULL);
    if(ps->size == ps->capacity)
    {   
        size_t newCapacity = ps->size == 0 ? 4 : ps->capacity*2;
        seqListDataType* temp = (seqListDataType*)realloc(ps->data, sizeof(seqListDataType) * newCapacity);
        if(temp == NULL)
        {
            printf("扩容失败\n");
            exit(-1);
        }

        ps->data = temp;
        ps->capacity = newCapacity;
    }
}

// 尾插尾删
// 头插头删
void seqListPushBack(seqList* ps, seqListDataType x)
{
    assert(ps != NULL);
    seqListCheckCapacity(ps);
    ps->data[ps->size] = x;
    ps->size++;
}

void seqListPopBack(seqList* ps)
{
    assert(ps != NULL);
    assert(ps->size > 0);
    ps->size--;
}

void seqListPushFront(seqList* ps, seqListDataType x)
{
    assert(ps != NULL);
    seqListCheckCapacity(ps);
    for(size_t i = ps->size; i > 0; i--)
    {
        ps->data[i] = ps->data[i-1];
    }
    ps->data[0] = x;
    ps->size++;
}

void seqListPopFront(seqList* ps)
{
    assert(ps != NULL);
    assert(ps->size > 0);
    for(size_t i = 0; i < ps->size-1; i++)
    {
        ps->data[i] = ps->data[i+1];
    }
    ps->size--;
}

void seqListInsert(seqList* ps, size_t pos, seqListDataType x)
{
  assert(ps != NULL);
  assert(pos < ps->size);
  assert(pos >= 0);

  seqListCheckCapacity(ps);
  for(size_t i = ps->size; i < pos; i--)
  {
    ps->data[i] = ps->data[i-1];
  }

  ps->data[pos] = x;
  ps->size++;
}

void seqListErase(seqList* ps, size_t pos)
{
  assert(pos >= 0);
  assert(ps != NULL);
  assert(ps->size > 0);
  for(size_t i = pos; i < ps->size-1; i++)
  {
    ps->data[i] = ps->data[i+1];
  }

  ps->size--;
}

int seqListFind(seqList* ps, seqListDataType x)
{
  assert(ps != NULL);
  assert(ps->size > 0);
  for(size_t i = 0; i < ps->size; i++)
  {
    if(ps->data[i] == x)
    {
      return i;
    }
  }
  return -1;
}


void seqListDestory(seqList* ps)
{
    assert(ps != NULL);
    free(ps->data);    //指针悬空了
    ps->data = NULL;

    ps->capacity = 0;
    ps->size = 0;
}


void seqListPrint(seqList* ps)
{
    for(size_t i = 0; i < ps->size; i++)
    {
        printf("%d ", ps->data[i]);
    }
    printf("\n");
}


int main()
{

    seqList s;
    // 写一个，测试一个。
    seqInit(&s);    // 这里需要传入指针。
    int arr[] = {1,3,4,5,6,7,2,5,5,6,7,77,234};
    int sz = sizeof(arr) / sizeof(arr[0]);
    for(int i = 0; i < sz; i++)
    {
        seqListPushBack(&s, arr[i]);
        seqListPrint(&s);
    }

    for(int i = 0; i < sz; i++)
    {
        seqListPopBack(&s);
        seqListPrint(&s);
    }

    for(int i = 0; i < sz; i++)
    {
        seqListPushFront(&s, arr[i]);
        seqListPrint(&s);
    }

    for(int i = 0; i < sz; i++)
    {
        seqListPopFront(&s);
        seqListPrint(&s);
    }

   int arr1[] = {1,2,3,4,5,6,7,8,9,10};
   for(size_t i = 0; i < sizeof(arr1) / sizeof(arr1[0]); i++)
   {
    seqListPushBack(&s, arr1[i]); 
   }
   seqListPrint(&s);
  
   seqListInsert(&s, 0, 111);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);

   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   seqListErase(&s, 0);
   seqListPrint(&s);
   return 0;
}
