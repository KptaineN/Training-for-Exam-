#include <stdio.h>
#include <malloc.h> // change this to <stdlib.h>
#include <ctype.h>

typedef struct node {
    enum {
        ADD,
        MULTI,
        VAL
    }   type;
    int val;
    struct node *l;
    struct node *r;
}   node;

node *n(**s);

node    *new_node(node n)
{
    node *ret = calloc(1, sizeof(n));
    if (!ret)
        return (NULL);
    *ret = n;
    return (ret);
}

void    destroy_tree(node *n)
{
    if (!n)
        return ;
    if (n->type != VAL)
    {
        destroy_tree(n->l);
        destroy_tree(n->r);
    }
    free(n);
}

void    unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of file\n");
}

int accept(char **s, char c)
{
    if (**s)
    {
        if (**s == c)
            (*s)++;
        else
            return (1);
    }
    return (0);
}

int expect(char **s, char c)
{
    if (accept(s, c))
        return (1);
    unexpected(**s);
    return (0);
}

node     *parse_these(char **s, t_subparser)
{
    const int value = **s - '0';

    if (isdigit(**s))
    {
        (*s)++;
        const node n = {VAL, value, NULL, NULL};
        node *resu = new_node(n);
        if (!resu)
            return (NULL);
        return (res);
    }
    if (accept(s, '('))
    {
        node *ret = parse_calcul_plus(s);
        if (!ret)
            return(NUL);
        if (!expect(s, ')'))
            return (destroy_tree(ret), NULL);
        return (ret);
    }
    unexpecte(**s ? **s : 0);
    return (NULL);
}


node    *parse_calcul_fois(char **s)
{
    node *left = parse_these(s):
    if (!left)
        return (NULL);
    while (accept(s, '*'))
    {
        node *right = parse_these(s);
        if (!right)
            return (destroy_tree(left), NULL);
        const node n = {MULTI, 0, left, right};
        node *temp = new_node(n);
        if (!temp)
        {
            destroy_tree(left);
            destroy_tree(right);
            return (NULL);
        }
        left = temp;
    }
    return left;
}

node    *parse_calcul_plus(char **s)
{
    node    *left = parse_calcul_fois(s);
    if (!left)
        return (NULL);
    while (accept(s, '+'))
    {
        node *right = parse_calcul_fois(s);
        if (!right)
        {
            destroy_tree(left);
            destroy_tree(right);
            return (NULL);
        }
        left = temp;
    }
    return (left);
}

node    *parse_expr(char *s)
{
    //...
    node ret = parse_calcul(&s);
    if (!ret)
        return (NULL);
    if (*s) 
    {
        unexpecte(*s);
        destroy_tree(ret);
        return (NULL);
    }
    return (ret);
}

int eval_tree(node *tree)
{
    if (!tree)
        return (1);
    switch (tree->type)
    {
        case ADD:
            return (eval_tree(tree->l) + eval_tree(tree->r));
        case MULTI:
            return (eval_tree(tree->l) * eval_tree(tree->r));
        case VAL:
            return (tree->val);
    }
    return (0);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (1);
    node *tree = parse_expr(argv[1]);
    if (!tree)
        return (1);
    printf("%d\n", eval_tree(tree));
    destroy_tree(tree);
    return (0);
}


/*
#include <stdio.h>
#include <malloc.h> // change this to <stdlib.h>
#include <ctype.h>

typedef struct node {
    enum {
        ADD,
        MULTI,
        VAL
    }   type;
    int val;
    struct node *l;
    struct node *r;
}   node;

//node *n(**s);

node    *new_node(node n)
{
    node *ret = calloc(1, sizeof(n));
    if (!ret)
        return (NULL);
    *ret = n;
    return (ret);
}

void    destroy_tree(node *n)
{
    if (!n)
        return ;
    if (n->type != VAL)
    {
        destroy_tree(n->l);
        destroy_tree(n->r);
    }
    free(n);
}

void    unexpected(char c)
{
    if (c)
        printf("Unexpected token '%c'\n", c);
    else
        printf("Unexpected end of file\n");
}

int accept(char **s, char c)
{
    if (**s)
    {
        if (**s == c)
            (*s)++;
        else
            return (1);
    }
    return (0);
}

int expect(char **s, char c)
{
    if (accept(s, c))
        return (1);
    unexpected(**s);
    return (0);
}

node    *parse_calcul_plus(char **s);


node     *parse_these(char **s)
{
    const int value = **s - '0';

    if (isdigit(**s))
    {
        (*s)++;
        const node n = {VAL, value, NULL, NULL};
        node *resu = new_node(n);
        if (!resu)
            return (NULL);
        return (resu);
    }
    if (accept(s, '('))
    {
        node *ret = parse_calcul_plus(s);
        if (!ret)
            return(NULL);
        if (!expect(s, ')'))
            return (destroy_tree(ret), NULL);
        return (ret);
    }
    unexpected(**s ? **s : 0);
    return (NULL);
}

node    *parse_calcul_fois(char **s)
{
    node *left = parse_these(s);
    if (!left)
        return (NULL);
    while (accept(s, '*'))
    {
        node *right = parse_these(s);
        if (!right)
            return (destroy_tree(left), NULL);
        const node n = {MULTI, 0, left, right};
        node *temp = new_node(n);
        if (!temp)
        {
            destroy_tree(left);
            destroy_tree(right);
            return (NULL);
        }
        left = temp;
    }
    return left;
}

node    *parse_calcul_plus(char **s)
{
    node    *left = parse_calcul_fois(s);
    if (!left)
        return (NULL);
    while (accept(s, '+'))
    {
        node *right = parse_calcul_fois(s);
        if (!right)
            return (destroy_tree(left), NULL);
        const node n = {ADD, 0, left, right};
        node *temp = new_node(n);
        if (!temp)
        {
            destroy_tree(left);
            destroy_tree(right);
            return (NULL);
        }
        left = temp;
    }
    return (left);
}

node    *parse_expr(char *s)
{
    node *ret = parse_calcul_plus(&s);
    if (!ret)
        return (NULL);
    if (*s) 
    {
        unexpected(*s);
        destroy_tree(ret);
        return (NULL);
    }
    return (ret);
}

int eval_tree(node *tree)
{
    if (!tree)
        return (1);
    switch (tree->type)
    {
        case ADD:
            return (eval_tree(tree->l) + eval_tree(tree->r));
        case MULTI:
            return (eval_tree(tree->l) * eval_tree(tree->r));
        case VAL:
            return (tree->val);
    }
    return (0);
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return (1);
    node *tree = parse_expr(argv[1]);
    if (!tree)
        return (1);
    printf("%d\n", eval_tree(tree));
    destroy_tree(tree);
    return (0);
}
*/
