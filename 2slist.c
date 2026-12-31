#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef int slistdatatype;
typedef struct slistnode
{
  slistdatatype data;
  struct slistnode* next;
}slistnode;

void slistprint(slistnode* ps)
{
  slistnode* cur = ps;        // 迭代器
  while(cur != NULL)
  {
    printf("%d ", cur->data);
    cur = cur->next;         // 迭代
  }
  printf("\n");
}

slistnode* buyListNode(slistdatatype x)
{
  slistnode* newnode = (slistnode*)malloc(sizeof(slistnode));
  if(newnode == NULL)
  {
    perror("malloc failed");
    exit(-1);
  }
  newnode->data = x;
  newnode->next = NULL;
  return newnode;
}

void slistpushback(slistnode** ps, slistdatatype x)
{
  // 开一个节点存储数据
  assert(ps != NULL);
  slistnode* newnode = buyListNode(x);

  if((*ps) == NULL)
  {
    *ps = newnode;
  }
  else 
  {
    slistnode* cur = *ps;
    while(cur->next != NULL)
    {
        cur = cur->next;
    }
    cur->next = newnode;
  }
}

void slistpopback(slistnode** ps)
{
  assert(ps != NULL);
  if((*ps) == NULL)
  {
    return;
  }
  else if((*ps)->next == NULL)
  {
    free(*ps);
    *ps = NULL;
  }
  else 
  {
    slistnode* cur = *ps;
    slistnode* tail = NULL;
    while(cur->next != NULL)
    {
      tail = cur;
      cur = cur->next;
    }

    free(cur);
    tail->next = NULL;
  }
}

void slistpushfront(slistnode** ps, slistdatatype x)
{
  assert(ps != NULL); // 这里只是ps不是空的
  slistnode* newnode = buyListNode(x);
  newnode->next = *ps;
  *ps = newnode;
}


void slistpopfront(slistnode** ps)
{
  assert(ps != NULL);
  if((*ps) == NULL)
  {
    return;
  }
  else 
  {
    slistnode* second = (*ps)->next;
    free((*ps));
    (*ps) = second;
  }
}

slistnode* slistFind(slistnode* ps, slistdatatype x)
{ 
  slistnode* cur = ps;
  while(cur != NULL)
  {
    if(cur->data == x)
    {
      return cur;
    }

    cur = cur->next;
  }

  return NULL;
}

void slistInsertAfter(slistnode* pos, slistdatatype x)
{
  assert(pos != NULL); 
  slistnode* next = pos->next;
  slistnode* newnode = buyListNode(x);
  
  pos->next = newnode;
  newnode->next = next;

}

void slistDestroy(slistnode** ps)
{
    assert(ps != NULL);
    slistnode* cur = *ps;
    while(cur != NULL)
    {
        slistnode* next = cur->next;
        free(cur);
        cur = next;
    }
    *ps = NULL;
}


int main()
{
  slistnode* phead = NULL; // 指向第一个节点
  slistpushback(&phead, 1);
  slistpushback(&phead, 2);
  slistpushback(&phead, 3);
  slistpushback(&phead, 3);
  slistpushback(&phead, 5);
  slistprint(phead);
  slistpopback(&phead);
  slistpopback(&phead);
  slistpopback(&phead);
  slistpopback(&phead);
  slistpopback(&phead);
  slistpopback(&phead);
  slistpopback(&phead);
  slistprint(phead);

  slistpushfront(&phead, 1);
  slistpushfront(&phead, 2);
  slistpushfront(&phead, 3);
  slistpushfront(&phead, 4);
  slistpushfront(&phead, 5);
  slistprint(phead);
  slistpopfront(&phead);
  slistpopfront(&phead);
  slistpopfront(&phead);
  slistpopfront(&phead);
  slistpopfront(&phead);
  slistpopfront(&phead);
  slistprint(phead);


  slistpushback(&phead, 1);
  slistpushback(&phead, 2);
  slistpushback(&phead, 3);
  slistpushback(&phead, 3);
  slistpushback(&phead, 5);
  slistprint(phead);
  slistnode* node =  slistFind(phead, 5);
  if(node != NULL)
  {
    node->data = 777;
    slistInsertAfter(node, 8888); // 
  }
  slistprint(phead);


  slistprint(phead);
  
  node =  slistFind(phead, 1);
  slistInsertAfter(node, 8888);
  slistprint(phead);

  slistDestroy(&phead);
  return 0;
}
