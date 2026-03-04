#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

typedef int hpdatatype;
typedef struct heap
{
  hpdatatype* data;
  size_t size;
  size_t capacity;
}heap;

void adjustdown(hpdatatype* a, int n, int root)
{
  int parent = root;
  int child = parent* 2 + 1;
  while(child < n)
  {
    if(a[child + 1] < a[child])
    {
      ++child;
    }
    
    if(child < n && a[child] < a[parent]) // child必须<n
    {
      int temp = a[child];
      a[child] = a[child + 1];
      a[child] = temp;
    
      parent = child;
      child = parent*2 + 1;
    }
    else 
    {
      break;
    }
  }
}

void heapinit(heap* php, hpdatatype* a, int n)
{
  php->data = (hpdatatype*)malloc(sizeof(hpdatatype) * n);
  memcpy(php->data, a, sizeof(hpdatatype) * n); 

  php->size = n;
  php->capacity = n;

  // 构建堆
  for(int i = (n-1-1)/2; i >= 0; i--)
  {
    adjustdown(php->data,n,i);
  }
}

void heapdestory(heap* php)
{

}

void heappush(heap* php, hpdatatype x)
{

}

void heappop(heap* php)
{

}

hpdatatype heaptop(heap* php)
{

}


int main()
{







  return 0;
}
