#ifndef SKIPLIST_H
#define SKIPLIST_H

typedef struct SkipNode
{
	int val;
	struct SkipNode *next[];
} SkipNode;

typedef struct SkipList
{
	SkipNode *head;
	int level;
	int max_level;
} SkipList;

int Init(SkipList *s, int n);
SkipNode *Search(const SkipList *s, int val);
void Insert(SkipList *s, int val);
void Delete(SkipList *s, int val);
void Destroy(SkipList *s);

#endif
