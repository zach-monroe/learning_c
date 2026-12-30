#include "list.h"
#include <stdio.h>
#include <stdlib.h>

node *CreateLinkedList(const int *num) {

  struct node *head = malloc(sizeof *head);
  if (head == NULL) {
    return NULL;
  }
  head->next = NULL;
  head->number = *num;
  return head;
}
// might be unnecessary

int AppendNode(node **head, const int *add) {
  // initialize the new node
  node *new_node = malloc(sizeof *new_node);
  if (new_node == NULL) {
    return -1;
  }

  new_node->number = *add;
  new_node->next = NULL;

  node **link = head;
  while (*link != NULL) {
    link = &(*link)->next;
  }
  *link = new_node;
  return 0;
}
// pass an integer into the linked list

void WalkLinkedList(struct node *head) {
  int counter = 0;
  for (struct node *curr = head; curr != NULL; curr = curr->next) {
    printf("node %d has a value of %d", counter, curr->number);
    counter++;
  }
}
// for navigating a linked list to find a specific value/node

int PopNode(struct node **head, const int search) {
  for (struct node **curr = head; curr != NULL; curr = &(*curr)->next) {
    if (&(*curr)->next != NULL) {
      node **nxt = &(*curr)->next;
      if ((*nxt)->number == search) {
        node *nxt_addr = *nxt;
        (*curr)->next = (*curr)->next->next;
        free(nxt_addr);
      }
    }
  }
  return 0;
}
// removes a node and places the value in node ans

int FreeList(struct node *head) { return 0; }
