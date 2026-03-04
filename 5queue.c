#include <stdio.h>
#include <stdlib.h>
#include <assert.h>


typedef int qdatatype;
typedef struct quenenode
{
  struct quenenode* next;
  qdatatype data;
}quenenode;

typedef struct queue
{
  quenenode* _head;
  quenenode* _tail;
}queue;

void queueinit(queue* pq)
{
  assert(pq);
  pq->_head = pq->_tail = NULL;
}

void queuedestory(queue* pq)
{
  assert(pq);
  quenenode* cur = pq->_head;
  // 错误代码
  while(cur != pq->_tail)
  {
    quenenode* next = cur->next;
    free(cur);
    cur = next;
  }
  pq->_head = pq->_tail = NULL;
}

void queuepush(queue*pq, qdatatype x)
{
  assert(pq);
  quenenode* newnode = (quenenode*)malloc(sizeof(quenenode));
  if(newnode == NULL)
  {
    perror("malloc failed");
    exit(-1);
  }

  newnode->data = x;
  newnode->next = NULL;

  if(pq->_head == NULL)
  {
    pq->_head = pq->_tail = newnode;
  }
  else 
  {
    pq->_tail->next = newnode;
    pq->_tail = newnode;
  }
}

void queuepop(queue*pq)
{
  assert(pq);
  if(pq->_head == NULL)
  {
    return;
  }
  else if(pq->_head->next == NULL)
  {
    free(pq->_head);
    pq->_head = pq->_tail = NULL;
  }
  else 
  {
    quenenode* next = pq->_head->next;
    free(pq->_head);
    pq->_head = next;
  }

}

qdatatype queuefront(queue* pq)
{
  assert(pq);
  assert(pq->_head);
  return pq->_head->data;
}

qdatatype queueback(queue* pq)
{
  assert(pq);
  assert(pq->_head);
  return pq->_tail->data;
}

int queueempty(queue* pq)
{
  assert(pq);
  return pq->_head == NULL ? 1 : 0;
}

int queuesize(queue* pq)
{
  assert(pq);
  int ret = 0;
  quenenode* cur = pq->_head;
  while(cur != NULL)
  {
    ret++;
    cur = cur->next;
  }
  return ret;
}

int main()
{

// 先进先出
// 队尾入，队头出
  queue q;
  queueinit(&q);
  queuepush(&q, 1);
  queuepush(&q, 2);
  queuepush(&q, 3);
  queuepush(&q, 4);
  queuepush(&q, 5);
  
  while(!queueempty(&q))
  {
    printf("%d ", queuefront(&q));
    queuepop(&q);
  }
  printf("\n");
  queuedestory(&q);
  return 0;
}
