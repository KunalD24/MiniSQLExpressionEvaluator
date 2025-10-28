// Build a mini SQL expression evaluator that parses and executes arithmetic or logical expressions using AST traversal.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node 
{
    char value[50];
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(char* value) 
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->value, value);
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
        postorder(root->right);
        printf("%s ",root->value);
    }
}

int evaluate(struct Node* root, int age, int salary)
{
    if(root == NULL) 
    {
        return 0;
    }
    if(root->left == NULL && root->right == NULL)
    {
        if(strcmp(root->value,"age") == 0)    
        {
            return age;
        }
        if(strcmp(root->value,"salary") == 0) 
        {
            return salary;
        }
        return atoi(root->value);
    }

    int leftVal  = evaluate(root->left,  age, salary);
    int rightVal = evaluate(root->right, age, salary);

    if (strcmp(root->value, "+") == 0)  return leftVal + rightVal;
    if (strcmp(root->value, "-") == 0)  return leftVal - rightVal;
    if (strcmp(root->value, "*") == 0)  return leftVal * rightVal;
    if (strcmp(root->value, "/") == 0)  return rightVal != 0 ? leftVal / rightVal : 0;

    if (strcmp(root->value, ">")  == 0) return leftVal > rightVal;
    if (strcmp(root->value, "<")  == 0) return leftVal < rightVal;
    if (strcmp(root->value, ">=") == 0) return leftVal >= rightVal;
    if (strcmp(root->value, "<=") == 0) return leftVal <= rightVal;
    if (strcmp(root->value, "==") == 0) return leftVal == rightVal;
    if (strcmp(root->value, "!=") == 0) return leftVal != rightVal;
    if (strcmp(root->value, "AND")== 0) return leftVal && rightVal;
    if (strcmp(root->value, "OR") == 0) return leftVal || rightVal;

    return 0;
}

int main() {

    //( (age + 10) > (salary / 2000) ) AND ( (salary - 5000) < 45000 )
    printf("\nOriginal Expression : ( (age + 10) > (salary / 2000) ) AND ( (salary - 5000) < 45000 )\n");
    struct Node *root = createNode("AND");

    root->left = createNode(">");
    root->left->left = createNode("+");
    root->left->left->left  = createNode("age");
    root->left->left->right = createNode("10");
    root->left->right = createNode("/");
    root->left->right->left  = createNode("salary");
    root->left->right->right = createNode("2000");

    root->right = createNode("<");
    root->right->left = createNode("-");
    root->right->left->left  = createNode("salary");
    root->right->left->right = createNode("5000");
    root->right->right = createNode("45000");

    printf("Preorder: ");
    preorder(root);

    printf("\nPostorder: ");
    postorder(root);

    int result = evaluate(root, 35, 60000);
    if(result==0)
    {
        printf("\nExpression Evaluated Successfully\n");
    }
    else
    {
        printf("\nExpression Evaluated UnSuccessfully\n");
    }

    return 0;
}
