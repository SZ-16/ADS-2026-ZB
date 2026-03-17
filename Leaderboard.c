#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RED   1
#define BLACK 0

#define MAX_NAME    64
#define MAX_PLAYERS 10000
#define HASH_SIZE   1024

typedef struct RBNode {
    char          name[MAX_NAME];
    long long     score;
    int           color;
    struct RBNode *left, *right, *parent;
} RBNode;

static RBNode  node_pool[MAX_PLAYERS];
static int     node_pool_top = 0;

static RBNode NIL_NODE = {.color = BLACK};
static RBNode *NIL = &NIL_NODE;
static RBNode *root = &NIL_NODE;

static RBNode *new_node(const char *name, long long score) {
    RBNode *n = &node_pool[node_pool_top++];
    strncpy(n->name, name, MAX_NAME-1);
    n->score  = score;
    n->color  = RED;
    n->left   = NIL;
    n->right  = NIL;
    n->parent = NIL;
    return n;
}

static int cmp_node(long long sa, const char *na, long long sb, const char *nb) {
    if (sa != sb) return (sa > sb) ? -1 : 1;
    return strcmp(na, nb);
}

static void left_rotate(RBNode **root_ref, RBNode *x) {
    RBNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)       *root_ref = y;
    else if (x == x->parent->left) x->parent->left  = y;
    else                           x->parent->right = y;
    y->left   = x;
    x->parent = y;
}

static void right_rotate(RBNode **root_ref, RBNode *x) {
    RBNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL) y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)        *root_ref = y;
    else if (x == x->parent->right) x->parent->right = y;
    else                            x->parent->left  = y;
    y->right  = x;
    x->parent = y;
}

static void insert_fixup(RBNode **root_ref, RBNode *z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            RBNode *y = z->parent->parent->right;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    left_rotate(root_ref, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(root_ref, z->parent->parent);
            }
        } else {
            RBNode *y = z->parent->parent->left;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    right_rotate(root_ref, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(root_ref, z->parent->parent);
            }
        }
    }
    (*root_ref)->color = BLACK;
}

static void rbt_insert(RBNode **root_ref, RBNode *z) {
    RBNode *y = NIL, *x = *root_ref;
    while (x != NIL) {
        y = x;
        if (cmp_node(z->score, z->name, x->score, x->name) < 0)
            x = x->left;
        else
            x = x->right;
    }
    z->parent = y;
    if (y == NIL)                                              *root_ref = z;
    else if (cmp_node(z->score, z->name, y->score, y->name) < 0) y->left  = z;
    else                                                           y->right = z;
    insert_fixup(root_ref, z);
}

static void delete_fixup(RBNode **root_ref, RBNode *x) {
    while (x != *root_ref && x->color == BLACK) {
        if (x == x->parent->left) {
            RBNode *w = x->parent->right;
            if (w->color == RED) {
                w->color = BLACK; x->parent->color = RED;
                left_rotate(root_ref, x->parent); w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED; x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK; w->color = RED;
                    right_rotate(root_ref, w); w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK; w->right->color = BLACK;
                left_rotate(root_ref, x->parent); x = *root_ref;
            }
        } else {
            RBNode *w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK; x->parent->color = RED;
                right_rotate(root_ref, x->parent); w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED; x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK; w->color = RED;
                    left_rotate(root_ref, w); w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK; w->left->color = BLACK;
                right_rotate(root_ref, x->parent); x = *root_ref;
            }
        }
    }
    x->color = BLACK;
}

static RBNode *tree_minimum(RBNode *x) {
    while (x->left != NIL) x = x->left;
    return x;
}

static void transplant(RBNode **root_ref, RBNode *u, RBNode *v) {
    if (u->parent == NIL)          *root_ref = v;
    else if (u == u->parent->left) u->parent->left  = v;
    else                           u->parent->right = v;
    v->parent = u->parent;
}

static void rbt_delete(RBNode **root_ref, RBNode *z) {
    RBNode *y = z, *x;
    int y_orig_color = y->color;
    if (z->left == NIL) {
        x = z->right; transplant(root_ref, z, z->right);
    } else if (z->right == NIL) {
        x = z->left; transplant(root_ref, z, z->left);
    } else {
        y = tree_minimum(z->right); y_orig_color = y->color;
        x = y->right;
        if (y->parent == z) x->parent = y;
        else { transplant(root_ref, y, y->right); y->right = z->right; y->right->parent = y; }
        transplant(root_ref, z, y);
        y->left = z->left; y->left->parent = y; y->color = z->color;
    }
    if (y_orig_color == BLACK) delete_fixup(root_ref, x);
}

typedef struct HEntry { char name[MAX_NAME]; RBNode *node; struct HEntry *next; } HEntry;
static HEntry  he_pool[MAX_PLAYERS];
static int     he_top = 0;
static HEntry *htable[HASH_SIZE];

static unsigned int myhash(const char *s) {
    unsigned int h = 5381;
    while (*s) h = ((h<<5)+h)^(unsigned char)*s++;
    return h & (HASH_SIZE-1);
}

static RBNode *ht_find(const char *name) {
    HEntry *e = htable[myhash(name)];
    while (e) { if (!strcmp(e->name, name)) return e->node; e=e->next; }
    return NULL;
}

static void ht_insert(const char *name, RBNode *node) {
    unsigned int h = myhash(name);
    HEntry *e = &he_pool[he_top++];
    strncpy(e->name, name, MAX_NAME-1);
    e->node = node; e->next = htable[h]; htable[h] = e;
}

static void ht_update(const char *name, RBNode *node) {
    HEntry *e = htable[myhash(name)];
    while (e) { if (!strcmp(e->name, name)) { e->node = node; return; } e=e->next; }
}

static void op_add(const char *name, long long score) {
    if (ht_find(name)) return;
    RBNode *n = new_node(name, score);
    rbt_insert(&root, n);
    ht_insert(name, n);
}

static void op_update(const char *name, long long delta) {
    RBNode *n = ht_find(name);
    if (!n) return;
    rbt_delete(&root, n);
    n->score += delta;
    n->color  = RED;
    n->left = n->right = n->parent = NIL;
    rbt_insert(&root, n);
    ht_update(name, n);
}

static void op_remove(const char *name) {
    RBNode *n = ht_find(name);
    if (!n) return;
    rbt_delete(&root, n);
    ht_update(name, NULL);
}

static int top_remaining;
static void inorder_top(RBNode *node) {
    if (node == NIL || top_remaining == 0) return;
    inorder_top(node->left);
    if (top_remaining > 0) {
        printf("%s %lld\n", node->name, node->score);
        top_remaining--;
    }
    inorder_top(node->right);
}

static void op_top(int k) {
    top_remaining = k;
    inorder_top(root);
}

int main(void) {
    char line[256];
    while (fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (!line[0]) continue;
        char op[16] = {0};
        sscanf(line, "%15s", op);
        if (!strcmp(op, "ADD")) {
            char name[MAX_NAME]; long long score = 0;
            if (sscanf(line, "%*s %63s %lld", name, &score) == 2) op_add(name, score);
        } else if (!strcmp(op, "UPDATE")) {
            char name[MAX_NAME]; long long delta = 0;
            if (sscanf(line, "%*s %63s %lld", name, &delta) == 2) op_update(name, delta);
        } else if (!strcmp(op, "REMOVE")) {
            char name[MAX_NAME];
            if (sscanf(line, "%*s %63s", name) == 1) op_remove(name);
        } else if (!strcmp(op, "TOP")) {
            int k = 0;
            if (sscanf(line, "%*s %d", &k) == 1) op_top(k);
        }
    }
    return 0;
}