#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef int stackdatatype;
typedef struct stack
{
  stackdatatype*  data;
  size_t top;
  size_t capacity; 
}stack;


void stackinit(stack* pst)
{
  assert(pst != NULL);
  pst->data = (stackdatatype*)malloc(sizeof(stackdatatype) * 4);
  pst->top = 0;
  pst->capacity = 4;
}

void stackdestory(stack* pst)
{
  assert(pst != NULL);
  free(pst->data);
  pst->data = NULL;
  pst->top = 0;
  pst->capacity = 0;
}

void stackpush(stack* pst, stackdatatype x)
{
  assert(pst != NULL);
  if(pst->top == pst->capacity)
  {
    size_t newcapacity = pst->capacity == 0 ? 4 : pst->capacity * 2;
    stackdatatype* temp = (stackdatatype*)realloc(pst->data, newcapacity);
    if(temp == NULL)
    {
      perror("realloc failed");
      exit(-1);
    }

    pst->data = temp;
    pst->capacity = newcapacity;
  }

  pst->data[pst->top] = x;
  pst->top++;
}

void stackpop(stack* pst)
{
  assert(pst);
  assert(pst->top > 0);
  pst->top--;
}

int  stacksize(stack * pst)
{
  assert(pst);
  return pst->top;
}

int stackempty(stack* pst)
{
  assert(pst);
  return  pst->top == 0 ? 1 : 0;
}

stackdatatype stacktop(stack* pst)
{
  assert(pst);
  assert(pst->top > 0);
  return pst->data[pst->top-1];
}

void test1()
{
  stack s;
  stackinit(&s);
  stackpush(&s, 1);
  stackpush(&s, 2);
  stackpush(&s, 3);
  stackpush(&s, 4);
  stackpush(&s, 4);
  while(!stackempty(&s))
  {
    printf("%d ", stacktop(&s));
    stackpop(&s);
  }
  printf("\n");
  stackdestory(&s);
}
//1.迷宫
//2.递归改非递归

int main()
{

// 后进先出
// 一端入和端出
//
  test1();
  return 0;
}
