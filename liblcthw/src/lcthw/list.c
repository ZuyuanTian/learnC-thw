#include <lcthw/list.h>
#include <lcthw/dbg.h>
#include <assert.h>
#include <string.h>
List *List_create()
{
    return calloc(1, sizeof(List));
}

void List_destroy(List *list)
{
    assert(list != NULL);
    LIST_FOREACH(list, first, next, cur) {
        if(cur->prev) {
            free(cur->prev);
        }
    }

    free(list->last);
    free(list);
}


void List_clear(List *list)
{
    assert(list != NULL);
    LIST_FOREACH(list, first, next, cur) {
        free(cur->value);
    }
}


void List_clear_destroy(List *list)
{
    assert(list != NULL);
    LIST_FOREACH(list, first, next, cur){
        free(cur->value);
        if(cur->prev)
        {
            free(cur->prev);
        }
    }
    free(list->last);
    free(list);
}


void List_push(List *list, void *value)
{
    assert(list != NULL);
    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);

    node->value = value;

    if(list->last == NULL) {
        list->first = node;
        list->last = node;
    } else {
        list->last->next = node;
        node->prev = list->last;
        list->last = node;
    }

    list->count++;

    assert(list->last->value == value);
error:
    return;
}

void *List_pop(List *list)
{
    assert(list != NULL);
    ListNode *node = list->last;
    return node != NULL ? List_remove(list, node) : NULL;
}

void List_unshift(List *list, void *value)
{
    assert(list != NULL);
    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);

    node->value = value;

    if(list->first == NULL) {
        list->first = node;
        list->last = node;
    } else {
        node->next = list->first;
        list->first->prev = node;
        list->first = node;
    }

    list->count++;
    assert(list->first->value == value);

error:
    return;
}

void *List_shift(List *list)
{
    assert(list != NULL);
    ListNode *node = list->first;
    return node != NULL ? List_remove(list, node) : NULL;
}

void *List_remove(List *list, ListNode *node)
{
    assert(list != NULL);
    void *result = NULL;

    check(list->first && list->last, "List is empty.");
    check(node, "node can't be NULL");

    if(node == list->first && node == list->last) {
        list->first = NULL;
        list->last = NULL;
    } else if(node == list->first) {
        list->first = node->next;
        check(list->first != NULL, "Invalid list, somehow got a first that is NULL.");
        list->first->prev = NULL;
    } else if (node == list->last) {
        list->last = node->prev;
        check(list->last != NULL, "Invalid list, somehow got a next that is NULL.");
        list->last->next = NULL;
    } else {
        ListNode *after = node->next;
        ListNode *before = node->prev;
        after->prev = before;
        before->next = after;
    }

    list->count--;
    check(list -> count >= 0, "Number of nodes cannot below zero");
    result = node->value;
    free(node);

error:
    return result;
}

/* this is a deep copy of the original linklist */
List* List_cpy(List *list)
{
    assert(list != NULL);
    List *new_list = List_create();
    check_mem(new_list);

    LIST_FOREACH(list, first, next, cur)
    {  
        char *new_value = calloc(strlen(cur -> value) + 1, sizeof(char));
        strcpy(new_value, (char *)cur->value);
        List_push(new_list, new_value);
    }
    assert(new_list != NULL);
    return new_list;

error:
    return NULL;
}

List* List_conn(List *first_list, List *second_list)
{
    if(first_list == NULL && second_list != NULL)
        return List_cpy(second_list);
    
    if(first_list != NULL && second_list == NULL)
        return List_cpy(first_list);
    
    if(first_list == NULL && second_list == NULL)
        return NULL;
     
    List* new_first_list = List_cpy(first_list);
    List* new_second_list = List_cpy(second_list);

    new_first_list->last->next = new_second_list->first;
    new_second_list->first->prev = new_first_list->last;
    
    new_first_list->last = new_second_list -> last;
    new_first_list -> count = (new_first_list -> count) + (new_second_list -> count); 
    free(new_second_list);
    
    assert(new_first_list != NULL);
    return new_first_list;
}

int count_list(List *list)
{   
    int count = 0;
    LIST_FOREACH(list, first, next, cur)
    {
        count++;
    }
    return count;
}
List* List_sep(List *list, int num_stays)
{
    if(num_stays >= list->count)
        return NULL;

    List* sub_list = List_create();
    
    sub_list -> last = list -> last;
    sub_list -> count = list -> count - num_stays;

    ListNode* new_first = list -> first;
    int count = 0;
    while(count < num_stays){
        new_first = new_first -> next;
        count++;
    }
    sub_list -> first = new_first;
    assert(sub_list->count == count_list(sub_list));

    list -> last =  new_first -> prev;
    new_first -> prev = NULL;
    list -> last -> next = NULL;
    list -> count = count_list(list);

    return sub_list;
}

void List_info(List *list)
{
    printf("---------Link List Info----------");
    printf("\nnumber of nodes in linklist is:%d\n", list ->count);
    int i = 0;
    LIST_FOREACH(list, first, next, cur)
    {
        printf("node:%d, valus: %s\n", i++, (char *)cur->value);
    }
    printf("---------Info END----------");
}