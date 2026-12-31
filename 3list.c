#include <stdio.h>
#include <stdlib.h>
#include <assert.h>


// 带头双向循环链表
typedef int listdatatype;
typedef struct listNode 
{
  struct listNode* prev;
  struct listNode* next;
  listdatatype data;
}listNode;

listNode* buylistnode(listdatatype x)
{
  listNode* newnode = (listNode*)malloc(sizeof(listNode));
  if(newnode == NULL)
  {
    return NULL;
  }

  newnode->data = x;
  newnode->next = NULL;
  newnode->prev = NULL;
  
  return  newnode;
}

void listprint(listNode* ps)
{
  listNode* cur = ps->next;
  while(cur != ps)
  {
    printf("%d ", cur->data);
    cur = cur->next;
  }
  printf("\n");
}

void listinit(listNode** phead)
{
  (*phead) = buylistnode(0);
  (*phead)->next = *phead;
  (*phead)->prev= *phead;
}

void listpushback(listNode* phead, listdatatype x)
{
  listNode* newnode = buylistnode(x);
  listNode* tail = phead->prev;

  tail->next = newnode;
  newnode->prev = tail;

  newnode->next = phead;
  phead->prev = newnode;
}

void listpopback(listNode* phead)
{
  listNode* tail = phead->prev;
  if(tail == phead)
  {
    return;
  }
  else 
  {
    listNode* second = tail->prev;
    
    free(tail);
    
    second->next = phead;
    phead->prev = second;
  }
}

void listpushfront(listNode* phead, listdatatype x)
{
  listNode* second = phead->next;
  listNode* newnode =  buylistnode(x);

  phead->next = newnode;
  newnode->prev = phead;

  second->prev = newnode;
  newnode->next = second;
}


void listpopfront(listNode* phead)
{
  assert(phead != NULL);
  listNode* first = phead->next;
  if(first != phead)
  {
    listNode* second = first->next;

    free(first);
    first = NULL;
    phead->next = second;
    second->prev = phead;
  }
}
listNode* listfind(listNode* phead, listdatatype x)
{
  assert(phead != NULL);
  listNode* cur = phead->next;
  while(cur != phead)
  {
    if(cur->data == x)
    {
      return cur;
    }
    cur = cur->next;
  }
  return NULL;
}

void listinsert(listNode* pos, listdatatype x)
{
  assert(pos != NULL);
  listNode* posPrev = pos->prev;
  listNode* newnode = buylistnode(x);
   
  posPrev->next = newnode;
  newnode->prev = posPrev;

  newnode->next = pos;
  pos->prev = newnode;
}


void listdestroy(listNode** pphead)
{
    assert(pphead != NULL);
    assert(*pphead != NULL);

    listNode* phead = *pphead;
    listNode* cur = phead->next;

    while(cur != phead)
    {
        listNode* next = cur->next;
        free(cur);
        cur = next;
    }

    free(phead);
    *pphead = NULL;
}


int main()
{

  // 空链表自己指向自己
  listNode* phead = NULL;
  listinit(&phead);
  listpushback(phead, 1);
  listpushback(phead, 1);
  listpushback(phead, 1);
  listpushback(phead, 1);
  listpushback(phead, 1);
  listprint(phead);
  listpopback(phead);
  listpopback(phead);
  listprint(phead);
  listpopback(phead);
  listpopback(phead);
  listpopback(phead);
  listprint(phead);
  listpopback(phead);
  listpopback(phead);

  listpushfront(phead, 1);
  listpushfront(phead, 2);
  listpushfront(phead, 3);
  listpushfront(phead, 4);

  listprint(phead);
  listpopfront(phead);
  listprint(phead);
  listpopfront(phead);
  listprint(phead);
  listpopfront(phead);
  listprint(phead);
  listpopfront(phead);
  listpopfront(phead);
  listpopfront(phead);
  listpopfront(phead);

  listprint(phead);

  listpushfront(phead, 1);
  listpushfront(phead, 2);
  listpushfront(phead, 3);
  listpushfront(phead, 4);
  listNode* newnode =  listfind(phead, 1);
  newnode->data = 77777;
  listinsert(newnode, 888);
  listprint(phead);
  return 0;
}

