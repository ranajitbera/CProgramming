#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
  int data;
  struct Node *right;
  struct Node *left;
} sNode;

sNode *createNode(int val)
{
  sNode *new_node = NULL;
  new_node = (sNode *)malloc(sizeof(sNode));
  if (new_node == NULL)
  {
    printf("Memory allocation failed!");
  }
  new_node->data = val;
  new_node->right = NULL;
  new_node->left = NULL;
  return new_node;
}

sNode *insert(sNode *root, int val)
{
  if (root == NULL)
  {
    root = createNode(val);
  }
  else if (val < root->data)
  {
    root->left = insert(root->left, val);
  }
  else if (val > root->data)
  {
    root->right = insert(root->right, val);
  }
  else
  {
    printf("Number not to be insert!\n");
  }

  return root;
}

void inorder(sNode *root)
{
  if (root != NULL)
  {
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
  }
}

sNode *search(sNode *root, int val)
{
  if (root->data == val)
  {
    return root;
  }
  else if (root->data < val)
  {
    return search(root->right, val);
  }
  else if (root->data > val)
  {
    return search(root->left, val);
  }
  else
  {
    return NULL;
  }
}

sNode *inOrderPredecessor(sNode *root)
{
  root = root->left;
  while (root->right != NULL)
  {
    root = root->right;
  }
  return root;
}

sNode *deleteNode(sNode *root, int val)
{
  sNode *iPre = NULL;
  if (root == NULL)
  {
    return NULL;
  }

  if (root->data < val)
  {
    root->right = deleteNode(root->right, val);
  }
  else if (root->data > val)
  {
    root->left = deleteNode(root->left, val);
  }
  else
  {
    if (root->left == NULL)
    {
      sNode *temp = root->right;
      printf("%d is deleted\n", root->data);
      free(root);
      return temp;
    }
    if (root->right == NULL)
    {
      sNode *temp = root->left;
      printf("%d is deleted\n", root->data);
      free(root);
      return temp;
    }
    printf("%d is deleted\n", root->data);
    iPre = inOrderPredecessor(root);
    root->data = iPre->data;
    root->left = deleteNode(root->left, iPre->data);
  }
  return root;
}

int main()
{
  sNode *root = NULL;
  int ch, val;
  printf("--- Tree Operation ---\n");
  printf("    1) Insert a node\n");
  printf("    2) Display the BST\n");
  printf("    3) Search\n");
  printf("    4) Delete\n");
  printf("    5) exit\n");
  printf("-------------------------\n");

  while (1)
  {
    printf("Enter your choice ");
    scanf("%d", &ch);

    switch (ch)
    {
    case 1:
      printf("Enter the value to insert ");
      scanf("%d", &val);
      root = insert(root, val);
      break;
    case 2:
      if (root == NULL)
      {
        printf("NULL\n");
      }
      else
      {
        inorder(root);
        printf("\n");
      }

      break;
    case 3:
      printf("Enter the value ");
      scanf("%d", &val);
      if (search(root, val) == NULL)
      {
        printf("Value not found!\n");
      }
      else
      {
        printf("Value found : %d\n", search(root, val)->data);
      }
      break;

    case 4:
      printf("Enter the value to delete ");
      scanf("%d", &val);
      root = deleteNode(root, val);
      break;
    case 5:
      printf("--------- End ---------");
      exit(0);

    default:
      printf("Please enter a number from the list.\n");
      break;
    }
  }

  return 0;
}