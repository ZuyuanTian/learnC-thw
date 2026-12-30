#ifndef lcthw_List_h
#define lcthw_List_h

#include <stdlib.h>

/*Node struct for double linklist*/
struct ListNode;

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
    void *value;
} ListNode;

/*List struct to store terminal node pointers and number of nodes*/
typedef struct List {
    int count;
    ListNode *first;
    ListNode *last;
} List;

/*creat the pointer for Link struct*/
List *List_create();

/*free memory for each node*/
/*should not be used independently, make induce lekage of *value*/ 
void List_destroy(List *list);
/*free memory for each value in each node*/
void List_clear(List *list);
/*free memory for each value and memory for each node*/
void List_clear_destroy(List *list);

/*macro to obtain the count/first/last of a double linklist*/
#define List_count(A) ((A)->count)
#define List_first(A) ((A)->first != NULL ? (A)->first->value : NULL)
#define List_last(A) ((A)->last != NULL ? (A)->last->value : NULL)

/*add a node at last*/
void List_push(List *list, void *value);
/*remove node from last*/
void *List_pop(List *list);

/*add a node at first*/
void List_unshift(List *list, void *value);
/*remove a node from first*/
void *List_shift(List *list);

/*remove a node*/
void *List_remove(List *list, ListNode *node);


List* List_cpy(List *list);
List* List_conn(List *first_list, List *second_list);
List* List_sep(List *list, int num_stays);
void List_info(List *list);


#define LIST_FOREACH(L, S, M, V) ListNode *_node = NULL;\
    ListNode *V = NULL;\
    for(V = _node = L->S; _node != NULL; V = _node = _node->M)

#endif