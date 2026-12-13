#ifndef COMPLEMENT_H
#define COMPLEMENT_H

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

SkepListNode create_node(int val, int level);
SkepList create_skeplist(void);
int random_level(void);
SkepListNode skiplist_search(SkepList list, int goal);
void skeplist_insert(SkepList list, int val);
void skiplist_delete(SkepList list, int val);
void skiplist_kill(SkepList list);
void skiplist_print(SkepList list);

#endif /* COMPLEMENT_H */
