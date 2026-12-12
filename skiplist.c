#include <math.h>
#include <stdlib.h>
#include "skiplist.h"
#define P 0.5

static SkipNode *CreateNode (int val, int level)
{
	SkipNode *node = malloc(sizeof(SkipNode) + level * sizeof(SkipNode *));
	if (node == NULL)
	{
		return NULL;
	}
	node->val = val;
	for (int i = 0; i < level; i++)
	{
		node->next[i] = NULL;
	}
	return node;
}

int Init(SkipList *s, int n)
{
	s->level = 1;
	s->max_level = (int)(log(n) / log(1.0 / P)) + 1;
	s->head = CreateNode(0, s->max_level);
	return s->head != NULL;
}

static int RandomLevel(int max_level)
{
	int level = 1;
	while (level < max_level && rand() < P * (RAND_MAX + 1))
	{
		level++;
	}
	return level;
}

SkipNode *Search(const SkipList *s, int val)
{
	int i;
	SkipNode *cur = s->head;
	for (i = s->level - 1; i >= 0; i--)
	{
		SkipNode *next = cur->next[i];
		while (next && next->val < val)
		{
			cur = next;
			next = cur->next[i];
		}
		if (next && next->val == val)
		{
			return next;
		}
	}
	return NULL;
}

void Insert(SkipList *s, int val)
{
	if (Search(s, val))
	{
		return;
	}
	int level = RandomLevel(s->max_level);
	SkipNode *node = CreateNode(val, level);
	if (node == NULL)
	{
		return;
	}
	if (s->level < level)
	{
		s->level = level;
	}
	SkipNode *cur = s->head;
	for (int i = s->level - 1; i >= 0; i--)
	{
		while (cur->next[i] && cur->next[i]->val < val)
		{
			cur = cur->next[i];
		}
		if (i < level)
		{
			node->next[i] = cur->next[i];
			cur->next[i] = node;
		}
	}
}

void Delete(SkipList *s, int val)
{
	SkipNode *cur = s->head;
	for (int i = s->level - 1; i >= 0; i--)
	{
		SkipNode *next = cur->next[i];
		while (next && next->val < val)
		{
			cur = next;
			next = cur->next[i];
		}
		if (next && next->val == val)
		{
			cur->next[i] = next->next[i];
			if (i == 0)
			{
				free(next);
			}
		}
	}
	while (s->level > 1 && !s->head->next[s->level - 1])
	{
		s->level--;
	}
}

void Destroy(SkipList *s)
{
	SkipNode *cur = s->head;
	while (cur)
	{
		SkipNode *next = cur->next[0];
		free(cur);
		cur = next;
	}
	s->head = NULL;
	s->level = 0;
	s->max_level = 0;
}
