#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Node
{
    char value[20];
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(char *value)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->value,value);
    newNode->left = newNode->right = NULL;
    return newNode;

}
void preorder(struct Node* root)
{
    if(root!=NULL)
    {
        printf("%s ",root->value);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct Node* root)
{
    if(root!=NULL)
    {
       
        postorder(root->left);
        printf("%s ",root->value);
        postorder(root->right);
    }
}

int evaluate(struct Node* root)
{
    if(root == NULL)return 0;
    if(!root->left && !root->right)
    {
        return atoi(root->value);
    }
    int leftVal = evaluate(root->left);
    int rightVal = evaluate(root->right);

    //Arithmetic expressions
    if(strcmp(root->value,"+") == 0)
    return leftVal + rightVal;
    if(strcmp(root->value,"-") == 0)
    return leftVal - rightVal;
    if(strcmp(root->value,"*") == 0)
    return leftVal * rightVal;
    if(strcmp(root->value,"/") == 0)
    return leftVal / rightVal;

    // Relational operations
    if (strcmp(root->value, ">") == 0) return leftVal > rightVal;
    if (strcmp(root->value, "<") == 0) return leftVal < rightVal;
    if (strcmp(root->value, ">=") == 0) return leftVal >= rightVal;
    if (strcmp(root->value, "<=") == 0) return leftVal <= rightVal;
    if (strcmp(root->value, "==") == 0) return leftVal == rightVal;
    if (strcmp(root->value, "!=") == 0) return leftVal != rightVal;

    // Logical operations
    if (strcmp(root->value, "AND") == 0) return leftVal && rightVal;
    if (strcmp(root->value, "OR") == 0) return leftVal || rightVal;
   
}
int main()
{
     printf("\nEx1: Evaluate Arithmetic Expression ( (5 + 3) * (2 - 6))\n");

    // AST for (5 + 3) * (2-6)
    struct Node* root = createNode("*");
    root->left = createNode("+");
    root->left->left = createNode("5");
    root->left->right = createNode("3");
    root->right = createNode("-");
    root->right->left = createNode("2");
    root->right->right = createNode("6");

    printf("\nPreorder Traversal (Prefix): ");
    preorder(root);
    printf("\nPostorder Traversal (Postfix): ");
    postorder(root);
    printf("\nResult = %d\n", evaluate(root));


    printf("\n\nEx 2: Evaluate Logical Expression (5 > 10 AND 6 < 9)\n");

    // AST for (5 > 10 AND 6 < 9)
    struct Node* root1 = createNode("AND");
    root1->left = createNode(">");
   root1->left->left = createNode("5");
   root1->left->right = createNode("10");

   root1->right = createNode("<");
   root1->right->left = createNode("6");
   root1->right->right = createNode("9");

    printf("\nPreorder Traversal (Prefix): ");
    preorder(root1);
    printf("\nPostorder Traversal (Postfix): ");
    postorder(root1);
    if(evaluate(root1) == 0)
    {
         printf("\nResult = FALSE\n");
    }
    else
    {
        printf("\nResult = TRUE\n");
    }

    return 0;

}
