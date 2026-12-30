#include "minunit.h"
#include <lcthw/list.h>
#include <lcthw/dbg.h>
#include <string.h>
#include <assert.h>

static List *list = NULL;
char *test1 = "test1 data";
char *test2 = "test2 data";
char *test3 = "test3 data";


static List *L1 = NULL;
static List *L2 = NULL;
char *l1n1 = NULL;
char *l1n2 = "L1 second";
char *l1n3 = "L1 third";
char *l1n4 = "L1 last";


char *l2n1 = "L2 first";
char *l2n2 = "L2 second";
char *l2n3 = "L2 third";
char *l2n4 = "L2 forth";
char *l2n5 = "L2 last";

static List *L3 = NULL;
char *test_create()
{
    list = List_create();
    mu_assert(list != NULL, "Failed to create list.");

    return NULL;
}


char* test_cpy()
{
    
    L1->first->value = calloc(30, sizeof(char));
    strcpy(L1->first->value, "old L1 first");
    List* new = List_cpy(L1);
    printf("\nthis is the info of L1\n");
    List_info(L1);
    printf("\n copy the info of L1 to \"new\", the new is:\n");
    List_info(new);
    printf("\n change the first node of L1, and see if new List is changed (the shallow copy):\n");
    
    strcpy(L1 -> first -> value, "new L1 first");
    printf("\nthis is the info of L1\n");
    List_info(L1);
    printf("\n this is the info of new\n");
    List_info(new);
    List_destroy(new);
    
    return NULL;
}

char* test_conn()
{
    L3 = List_conn(L1, L2);
    printf("\nthis is the info of the connected list (connecting L1 and L2)\n");
    printf("\nthere should be 9 nodes (4 in L1 and 5 in L2) in total\n");
    List_info(L3);
    
    return NULL;
}

char* test_sep()
{
    int num_stays = L3 -> count - 3;
    List* new = List_sep(L3, num_stays);
    printf("\nthis is the info of the separated list (separating L3)\n");
    printf("\nthere should be 3 nodes in the new list, which are the last 3 elements of the original L3\n");
    List_info(new);
    printf("\nthis is the info of the original list after separating\n");
    printf("\nthere should be 6 nodes in the original list, which are the first 6 elements of the original L3\n");
    List_info(L3);
    List_destroy(new);

    return NULL;
}

char *all_tests() {
    mu_suite_start();

    L1 = List_create();
    List_push(L1, l1n1);
    List_push(L1, l1n2);
    List_push(L1, l1n3);
    List_push(L1, l1n4);

    L2 = List_create();
    List_push(L2, l2n1);
    List_push(L2, l2n2);
    List_push(L2, l2n3);
    List_push(L2, l2n4);
    List_push(L2, l2n5);

    mu_run_test(test_cpy);
    /* L3 will be used in the test_conn*/ 
    mu_run_test(test_conn);

    mu_run_test(test_sep);

    List_destroy(L1);
    List_destroy(L2);
    List_destroy(L3);
    return NULL;
}

RUN_TESTS(all_tests);