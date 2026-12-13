#include <stdio.h>
#include <stdlib.h>

#define MAXLEVEL 32
#define P 0.5

typedef struct SkepListNode* SkepListNode;
struct SkepListNode{
    int val;
    int level;
    SkepListNode* forward;
};

typedef struct SkepList* SkepList;
struct SkepList{
    SkepListNode head;
    int level;
    int size;
};

SkepListNode create_node(int val, int level)
{
    SkepListNode new = malloc(sizeof(struct SkepListNode));
    new->val = val;
    new->level = level;
    new->forward = malloc(sizeof(SkepListNode)*(level+1));
    for(int i = 0;i<new->level+1;i++)
    {
        new->forward[i] = NULL ;
    }
    return new;
}

SkepList create_skeplist(void)
{
    SkepList new = malloc(sizeof(struct SkepList));
    new->head = create_node(0,MAXLEVEL-1);
    new->level = 0;
    new->size = 0;
    return new;
}

int random_level(void)
{
    int level = 0;
    double r = (double)rand() / (RAND_MAX + 1.0);
    while(level<MAXLEVEL-1&&r<P)
    {
        level++;
        r = (double)rand() / (RAND_MAX + 1.0);
    }
    return level;
}

SkepListNode skiplist_search(SkepList list, int goal)
{
    SkepListNode now = list->head;
    int cur_level = list->level;
    while(cur_level!=-1)
    {
        if(now->forward[cur_level]!=NULL&&now->forward[cur_level]->val<goal)
        {
            now = now->forward[cur_level];
        }
        else
        {
            cur_level--;
        }
    }
    if(now->forward[0]!=NULL&&now->forward[0]->val==goal)
    {
        return now->forward[0];
    }
    return NULL;
}

void skeplist_insert(SkepList list,int val)
{
    SkepListNode now = list->head;
    SkepListNode update[MAXLEVEL];
    int cur_level = list->level;
    while(cur_level!=-1)
    {
        if(now->forward[cur_level]!=NULL&&now->forward[cur_level]->val<val)
        {
            now = now->forward[cur_level];
        }
        else
        {
            update[cur_level] = now;
            cur_level--;
        }
    }
    if(now->forward[0]!=NULL&&now->forward[0]->val==val)
    {
        return;
    }
    int new_level = random_level();
    SkepListNode new_node = create_node(val, new_level);
    if(new_level>list->level)
    {
        for(int j = list->level+1;j<=new_level;j++)
        {
            update[j] = list->head;
        }
        list->level = new_level;
    }
    for(int j = 0;j<new_level+1;j++)
    {
        new_node->forward[j] = update[j]->forward[j];
        update[j]->forward[j] = new_node;
    }
    list->size ++;
}

void skiplist_delete(SkepList list, int val)
{
    SkepListNode now = list->head;
    int cur_level = list->level;
    SkepListNode update[MAXLEVEL];
    while(cur_level!=-1)
    {
        if(now->forward[cur_level]!=NULL&&now->forward[cur_level]->val<val)
        {
            now = now->forward[cur_level];
        }
        else
        {
            update[cur_level] = now;
            cur_level--;
        }
    }
    if(now->forward[0]!=NULL&&now->forward[0]->val==val)
    {
        SkepListNode target = now->forward[0];
        for(int j = 0;j<target->level+1;j++)
        {
            update[j]->forward[j] = target->forward[j];
        }
        free(target->forward);
        free(target);
        list->size--;
        while(list->level>0&&list->head->forward[list->level]==NULL)
        {
            list->level--;
        }
    }
}

void skiplist_kill(SkepList list)
{
    SkepListNode now = list->head;
    while(now!=NULL)
    {
        SkepListNode temp = now->forward[0];
        free(now->forward);
        free(now);
        now = temp;
    }
    free(list);
}

void skiplist_print(SkepList list)
{
    for(int i = list->level;i>=0;i--)
    {
        printf("level%d: ",i);
        SkepListNode now = list->head->forward[i];
        while(now!=NULL)
        {
            printf("%d ",now->val);
            now = now->forward[i];
        }
        printf("\n");
    }
    return ;
}

