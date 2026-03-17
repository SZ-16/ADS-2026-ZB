#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RED 1
#define BLACK 0
#define MAX_NODES 200000

typedef struct RBNode {
    int value, count, size, color;
    struct RBNode *left, *right, *parent;
} RBNode;

static RBNode pool[MAX_NODES];
static int pool_top = 0;
static RBNode NIL_NODE = {.color=BLACK,.size=0,.count=0};
static RBNode *NIL = &NIL_NODE;
static RBNode *root;

static RBNode *new_node(int v){
    RBNode*n=&pool[pool_top++];
    n->value=v;n->count=1;n->size=1;n->color=RED;
    n->left=NIL;n->right=NIL;n->parent=NIL;
    return n;
}
static void update_size(RBNode*n){
    if(n!=NIL) n->size=n->left->size+n->count+n->right->size;
}
static void fix_sizes_up(RBNode*n){
    while(n!=NIL){update_size(n);n=n->parent;}
}

static void left_rotate(RBNode**r,RBNode*x){
    RBNode*y=x->right;x->right=y->left;
    if(y->left!=NIL)y->left->parent=x;
    y->parent=x->parent;
    if(x->parent==NIL)*r=y;
    else if(x==x->parent->left)x->parent->left=y;
    else x->parent->right=y;
    y->left=x;x->parent=y;
    update_size(x);update_size(y);
}
static void right_rotate(RBNode**r,RBNode*x){
    RBNode*y=x->left;x->left=y->right;
    if(y->right!=NIL)y->right->parent=x;
    y->parent=x->parent;
    if(x->parent==NIL)*r=y;
    else if(x==x->parent->right)x->parent->right=y;
    else x->parent->left=y;
    y->right=x;x->parent=y;
    update_size(x);update_size(y);
}

static void insert_fixup(RBNode**r,RBNode*z){
    while(z->parent->color==RED){
        if(z->parent==z->parent->parent->left){
            RBNode*y=z->parent->parent->right;
            if(y->color==RED){z->parent->color=BLACK;y->color=BLACK;z->parent->parent->color=RED;z=z->parent->parent;}
            else{if(z==z->parent->right){z=z->parent;left_rotate(r,z);}
                z->parent->color=BLACK;z->parent->parent->color=RED;right_rotate(r,z->parent->parent);}
        }else{
            RBNode*y=z->parent->parent->left;
            if(y->color==RED){z->parent->color=BLACK;y->color=BLACK;z->parent->parent->color=RED;z=z->parent->parent;}
            else{if(z==z->parent->left){z=z->parent;right_rotate(r,z);}
                z->parent->color=BLACK;z->parent->parent->color=RED;left_rotate(r,z->parent->parent);}
        }
    }
    (*r)->color=BLACK;
}

static RBNode *rbt_find(int v){
    RBNode*x=root;
    while(x!=NIL){
        if(v<x->value)x=x->left;
        else if(v>x->value)x=x->right;
        else return x;
    }
    return NULL;
}

static void rbt_insert(int value){
    RBNode*existing=rbt_find(value);
    if(existing){existing->count++;fix_sizes_up(existing);return;}
    RBNode*z=new_node(value);
    RBNode*y=NIL,*x=root;
    while(x!=NIL){y=x;x=(z->value<x->value)?x->left:x->right;}
    z->parent=y;
    if(y==NIL)root=z;
    else if(z->value<y->value)y->left=z;
    else y->right=z;
    fix_sizes_up(z);
    insert_fixup(&root,z);
    fix_sizes_up(z);
}

static void delete_fixup(RBNode**r,RBNode*x){
    while(x!=*r&&x->color==BLACK){
        if(x==x->parent->left){
            RBNode*w=x->parent->right;
            if(w->color==RED){w->color=BLACK;x->parent->color=RED;left_rotate(r,x->parent);w=x->parent->right;}
            if(w->left->color==BLACK&&w->right->color==BLACK){w->color=RED;x=x->parent;}
            else{if(w->right->color==BLACK){w->left->color=BLACK;w->color=RED;right_rotate(r,w);w=x->parent->right;}
                w->color=x->parent->color;x->parent->color=BLACK;w->right->color=BLACK;left_rotate(r,x->parent);x=*r;}
        }else{
            RBNode*w=x->parent->left;
            if(w->color==RED){w->color=BLACK;x->parent->color=RED;right_rotate(r,x->parent);w=x->parent->left;}
            if(w->right->color==BLACK&&w->left->color==BLACK){w->color=RED;x=x->parent;}
            else{if(w->left->color==BLACK){w->right->color=BLACK;w->color=RED;left_rotate(r,w);w=x->parent->left;}
                w->color=x->parent->color;x->parent->color=BLACK;w->left->color=BLACK;right_rotate(r,x->parent);x=*r;}
        }
    }
    x->color=BLACK;
}

static RBNode*tree_min(RBNode*x){while(x->left!=NIL)x=x->left;return x;}

static void transplant(RBNode**r,RBNode*u,RBNode*v){
    if(u->parent==NIL)*r=v;
    else if(u==u->parent->left)u->parent->left=v;
    else u->parent->right=v;
    v->parent=u->parent;
}

static void rbt_delete_node(RBNode*z){
    RBNode*y=z,*x;
    RBNode*fix_start;
    int orig=y->color;

    if(z->left==NIL){
        x=z->right;
        fix_start=(x!=NIL)?x:z->parent;
        transplant(&root,z,z->right);
    } else if(z->right==NIL){
        x=z->left;
        fix_start=(x!=NIL)?x:z->parent;
        transplant(&root,z,z->left);
    } else {
        y=tree_min(z->right); orig=y->color; x=y->right;
        if(y->parent==z){
            x->parent=y;
            fix_start=y;
        } else {
            fix_start=(x!=NIL)?x:y->parent;
            transplant(&root,y,y->right);
            y->right=z->right; y->right->parent=y;
        }
        transplant(&root,z,y);
        y->left=z->left; y->left->parent=y;
        y->color=z->color;
    }
    if(orig==BLACK) delete_fixup(&root,x);
    fix_sizes_up(fix_start);
}

static void rbt_remove(int value){
    RBNode*n=rbt_find(value);
    if(!n)return;
    if(n->count>1){n->count--;fix_sizes_up(n);}
    else rbt_delete_node(n);
}

static int kth(RBNode*node,int k){
    int ls=node->left->size;
    if(k<ls)return kth(node->left,k);
    else if(k<ls+node->count)return node->value;
    else return kth(node->right,k-ls-node->count);
}

static void op_median(void){
    if(root==NIL){printf("(empty)\n");return;}
    int total=root->size;
    int mid=(total-1)/2;
    printf("%d\n",kth(root,mid));
}

int main(void){
    root=NIL;
    char line[128];
    while(fgets(line,sizeof(line),stdin)){
        line[strcspn(line,"\r\n")]='\0';
        if(!line[0])continue;
        char op[16]={0};
        sscanf(line,"%15s",op);
        if(!strcmp(op,"ADD")){int x=0;if(sscanf(line,"%*s %d",&x)==1)rbt_insert(x);}
        else if(!strcmp(op,"REMOVE")){int x=0;if(sscanf(line,"%*s %d",&x)==1)rbt_remove(x);}
        else if(!strcmp(op,"MEDIAN"))op_median();
    }
    return 0;
}