#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef int listdatatype;

typedef struct listNode
{
    struct listNode* prev;
    struct listNode* next;
    listdatatype data;
} listNode;

listNode* buylistnode(listdatatype x)
{
    listNode* newnode = (listNode*)malloc(sizeof(listNode));
    if(newnode == NULL)
    {
        perror("malloc failed");
        exit(-1);
    }

    newnode->data = x;
    newnode->prev = NULL;
    newnode->next = NULL;
    return newnode;
}

void listinit(listNode** pphead)
{
    assert(pphead != NULL);

    *pphead = buylistnode(0);
    (*pphead)->next = *pphead;
    (*pphead)->prev = *pphead;
}

void listprint(listNode* phead)
{
    assert(phead != NULL);

    listNode* cur = phead->next;
    while(cur != phead)
    {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}

void listinsert(listNode* pos, listdatatype x)
{
    assert(pos != NULL);

    listNode* prev = pos->prev;
    listNode* newnode = buylistnode(x);

    prev->next = newnode;
    newnode->prev = prev;
    newnode->next = pos;
    pos->prev = newnode;
}

void listerase(listNode* pos)
{
    assert(pos != NULL);

    listNode* prev = pos->prev;
    listNode* next = pos->next;

    prev->next = next;
    next->prev = prev;
    free(pos);
}

void listpushback(listNode* phead, listdatatype x)
{
    assert(phead != NULL);
    listinsert(phead, x);
}

void listpushfront(listNode* phead, listdatatype x)
{
    assert(phead != NULL);
    listinsert(phead->next, x);
}

void listpopback(listNode* phead)
{
    assert(phead != NULL);
    if(phead->prev == phead)
        return;

    listerase(phead->prev);
}

void listpopfront(listNode* phead)
{
    assert(phead != NULL);
    if(phead->next == phead)
        return;

    listerase(phead->next);
}

listNode* listfind(listNode* phead, listdatatype x)
{
    assert(phead != NULL);

    listNode* cur = phead->next;
    while(cur != phead)
    {
        if(cur->data == x)
            return cur;
        cur = cur->next;
    }
    return NULL;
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