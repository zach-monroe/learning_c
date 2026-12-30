
struct node {
  int number;
  struct node *next;
};

typedef struct node node;

node *CreateLinkedList(const int *num);
// might be unnecessary

int AppendNode(node **head, const int *add);
// pass an integer into the linked list

void WalkLinkedList(struct node *head);
// for navigating a linked list to find a specific value/node

int PopNode(struct node **head, const int search);
// reemoves a node by search value

int FreeList(struct node *head);
