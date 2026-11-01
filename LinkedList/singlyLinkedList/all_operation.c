#include <stdio.h>
#include <stdlib.h>

int count = 0;
typedef struct Node
{
  int data;
  struct Node *next;
} sNode;

void display(sNode *head);
int node_number();

// Insertion operation
sNode *insert_at_beg(sNode *head, int val);
void insert_at_end(sNode *head, int val);
void insert_after_node(sNode *head, int node_val, int val);
sNode *insert_before_node(sNode *head, int node_val, int val);

// Deletion operation
sNode *delete_from_beg(sNode *head);
sNode *delete_from_end(sNode *head);
void delete_after_node(sNode *head, int node_val);
sNode *delete_before_node(sNode *head, int node_val);

int main()
{
  int val, node_val, n, ch;
  sNode *head = NULL;
  printf("---Linked List Operation ---\n");
  printf("   1) Display\n");
  printf("   2) Insert at the begening\n");
  printf("   3) Insert at the end\n");
  printf("   4) Insert after a given node\n");
  printf("   5) Insert before a given node\n");
  printf("   6) Delete from the begening\n");
  printf("   7) Delete from the end\n");
  printf("   8) Delete after a given node\n");
  printf("   9) Delete before a given node\n");
  printf("   10) Count the number of the node\n");
  printf("   11) Exit\n");

  while (1)
  {
    printf("Enter your choice ");
    scanf("%d", &ch);

    if (ch == 2 || ch == 3 || ch == 4 || ch == 5)
    {
      printf("Enter the value to insert ");
      scanf("%d", &val);
    }
    if (ch == 4 || ch == 5 || ch == 8 || ch == 9)
    {
      printf("Enter the node value ");
      scanf("%d", &node_val);
    }

    switch (ch)
    {
    case 1:
      display(head);
      break;
    case 2:
      head = insert_at_beg(head, val);
      break;
    case 3:
      insert_at_end(head, val);
      break;
    case 4:
      insert_after_node(head, node_val, val);
      break;
    case 5:
      head = insert_before_node(head, node_val, val);
      break;
    case 6:
      head = delete_from_beg(head);
      break;
    case 7:
      head = delete_from_end(head);
      break;
    case 8:
      delete_after_node(head, node_val);
      break;
    case 9:
      head = delete_before_node(head, node_val);
      break;
    case 10:
      printf("The number of the node is %d.\n", node_number());
      break;
    case 11:
      printf("---Operation is terminated---");
      exit(0);
      break;
    default:
      printf("Please enter a valid choice!\n");
      break;
    }
  }

  return 0;
}

void display(sNode *head)
{
  sNode *p = head;
  while (p != NULL)
  {
    printf("[%d|-]-->", p->data);
    p = p->next;
  }
  printf("NULL\n");
}

sNode *insert_at_beg(sNode *head, int val)
{
  sNode *temp = (sNode *)malloc(sizeof(sNode));
  if (temp == NULL)
  {
    printf("Memory allocation failed.\n");
  }
  temp->data = val;
  temp->next = head;
  count++;
  return temp;
}

void insert_at_end(sNode *head, int val)
{
  sNode *p = head;
  if (p == NULL)
  {
    printf("List is empty!\n");
    return;
  }
  sNode *temp = (sNode *)malloc(sizeof(sNode));
  if (temp == NULL)
  {
    printf("Memory allocation failed.\n");
  }
  temp->data = val;

  while (p->next != NULL)
  {
    p = p->next;
  }
  p->next = temp;
  temp->next = NULL;
  count++;
}

void insert_after_node(sNode *head, int node_val, int val)
{
  sNode *p = head;
  if (p == NULL)
  {
    printf("List is empty!");
    return;
  }

  sNode *temp = (sNode *)malloc(sizeof(sNode));
  if (temp == NULL)
  {
    printf("Memory allocation failed.\n");
  }
  temp->data = val;

  while (p->next != NULL && p->data != node_val)
  {
    p = p->next;
  }
  if (p->next == NULL && p->data != node_val)
  {
    printf("Value not found!\n");
    return;
  }
  temp->next = p->next;
  p->next = temp;
  count++;
}

sNode *insert_before_node(sNode *head, int node_val, int val)
{
  sNode *pre_ptr = head;
  if (pre_ptr == NULL)
  {
    printf("List is empty!\n");
    return head;
  }
  if (pre_ptr->data == node_val)
  {
    return insert_at_beg(head, val);
  }

  sNode *ptr = head->next;
  sNode *temp = (sNode *)malloc(sizeof(sNode));

  if (temp == NULL)
  {
    printf("Memory allocation failed.\n");
  }
  temp->data = val;

  while (ptr->next != NULL && ptr->data != node_val)
  {
    ptr = ptr->next;
    pre_ptr = pre_ptr->next;
  }
  if (ptr->next == NULL && ptr->data != node_val)
  {
    printf("Value not found!\n");
    return head;
  }
  temp->next = ptr;
  pre_ptr->next = temp;
  count++;
  return head;
}

sNode *delete_from_beg(sNode *head)
{
  sNode *p = head;
  if (p == NULL)
  {
    printf("The list is empty!\n");
    return head;
  }
  p = p->next;
  free(head);
  count--;
  return p;
}

sNode *delete_from_end(sNode *head)
{
  sNode *ptr = head;
  if (ptr == NULL)
  {
    printf("The list is empty!\n");
    return head;
  }
  if (ptr->next == NULL)
  {
    count--;
    return delete_from_beg(head);
  }

  sNode *post_ptr = head->next;
  while (post_ptr->next != NULL)
  {
    ptr = ptr->next;
    post_ptr = post_ptr->next;
  }
  ptr->next = NULL;
  free(post_ptr);
  count--;
  return head;
}

void delete_after_node(sNode *head, int node_val)
{
  sNode *pre_ptr = head;
  if (pre_ptr == NULL)
  {
    printf("The list is empty!\n");
    return;
  }
  sNode *ptr = head->next;
  while (pre_ptr->data != node_val && ptr != NULL)
  {
    pre_ptr = pre_ptr->next;
    ptr = ptr->next;
  }
  if (ptr == NULL)
  {
    printf("Nothing to be delete!\n");
    return;
  }
  pre_ptr->next = ptr->next;
  free(ptr);
}

sNode *delete_before_node(sNode *head, int node_val)
{
  sNode *pre_ptr = head;
  if (pre_ptr == NULL)
  {
    printf("The list is empty!\n");
    return head;
  }
  if (pre_ptr->next == NULL)
  {
    printf("Nothing to be delete!\n");
    return head;
  }
  if (pre_ptr->next->data == node_val)
  {
    return delete_from_beg(head);
  }

  sNode *ptr = head->next;
  while (ptr->next->data != node_val && ptr != NULL)
  {
    pre_ptr = pre_ptr->next;
    ptr = ptr->next;
  }

  pre_ptr->next = ptr->next;
  free(ptr);
  count--;
  return head;
}

int node_number()
{
  return count;
}