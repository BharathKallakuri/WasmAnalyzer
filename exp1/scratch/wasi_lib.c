#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

Node *push(Node *head, int v) {
    Node *n = malloc(sizeof(Node));
    n->value = v;
    n->next = head;
    return n;
}

int sum(const Node *n) {
    int s = 0;
    for (; n; n = n->next) s += n->value;
    return s;
}

int main(int argc, char **argv) {
    Node *list = NULL;
    for (int i = 0; i < argc; i++)
        list = push(list, (int)strlen(argv[i]));

    printf("args=%d total_len=%d\n", argc, sum(list));

    FILE *f = fopen("out.txt", "w");
    if (f) { fprintf(f, "total=%d\n", sum(list)); fclose(f); }
    return 0;
}
