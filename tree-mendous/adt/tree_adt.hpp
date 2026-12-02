#ifndef TREE_ADT_HPP
#define TREE_ADT_HPP

#include <cassert>
#include <vector>

using namespace std;

#define ADT_MAX_NODES 2048

// Implementation 1: Fixed-array iterative unbalanced BST with free-slot recycling
class ArrayBST {
private:
    int keys[ADT_MAX_NODES];
    int leftChild[ADT_MAX_NODES];
    int rightChild[ADT_MAX_NODES];
    int freeStack[ADT_MAX_NODES];
    int root;
    int count;
    int poolUsed;
    int freeTop;

    int allocNode(int x) {
        int idx = -1;
        if (freeTop > 0) {
            idx = freeStack[--freeTop];
        } else {
            assert(poolUsed < ADT_MAX_NODES);
            idx = poolUsed++;
        }
        keys[idx] = x;
        leftChild[idx] = -1;
        rightChild[idx] = -1;
        return idx;
    }

    void freeNode(int idx) {
        freeStack[freeTop++] = idx;
    }

public:
    ArrayBST() {
        root = -1;
        count = 0;
        poolUsed = 0;
        freeTop = 0;
    }

    void insert(int x) {
        if (root == -1) {
            root = allocNode(x);
            count = 1;
            return;
        }
        int curr = root;
        int prev = -1;
        while (curr != -1) {
            prev = curr;
            if (x == keys[curr]) return;
            curr = (x < keys[curr]) ? leftChild[curr] : rightChild[curr];
        }
        int n = allocNode(x);
        if (x < keys[prev]) leftChild[prev] = n;
        else rightChild[prev] = n;
        count++;
    }

    bool remove(int x) {
        int curr = root;
        int parent = -1;
        while (curr != -1 && keys[curr] != x) {
            parent = curr;
            curr = (x < keys[curr]) ? leftChild[curr] : rightChild[curr];
        }
        if (curr == -1) return false;

        if (leftChild[curr] != -1 && rightChild[curr] != -1) {
            int succParent = curr;
            int succ = rightChild[curr];
            while (leftChild[succ] != -1) {
                succParent = succ;
                succ = leftChild[succ];
            }
            keys[curr] = keys[succ];
            curr = succ;
            parent = succParent;
        }

        int child = (leftChild[curr] != -1) ? leftChild[curr] : rightChild[curr];
        if (parent == -1) {
            root = child;
        } else if (leftChild[parent] == curr) {
            leftChild[parent] = child;
        } else {
            rightChild[parent] = child;
        }
        freeNode(curr);
        count--;
        return true;
    }

    bool search(int x) {
        int curr = root;
        while (curr != -1) {
            if (x == keys[curr]) return true;
            curr = (x < keys[curr]) ? leftChild[curr] : rightChild[curr];
        }
        return false;
    }

    int getMin() {
        assert(!isEmpty());
        int curr = root;
        while (leftChild[curr] != -1) curr = leftChild[curr];
        return keys[curr];
    }

    int getMax() {
        assert(!isEmpty());
        int curr = root;
        while (rightChild[curr] != -1) curr = rightChild[curr];
        return keys[curr];
    }

    int getSize() {
        return count;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool getFloor(int x, int &out) {
        int curr = root;
        bool found = false;
        while (curr != -1) {
            if (keys[curr] == x) {
                out = x;
                return true;
            }
            if (keys[curr] < x) {
                out = keys[curr];
                found = true;
                curr = rightChild[curr];
            } else {
                curr = leftChild[curr];
            }
        }
        return found;
    }

    bool getCeil(int x, int &out) {
        int curr = root;
        bool found = false;
        while (curr != -1) {
            if (keys[curr] == x) {
                out = x;
                return true;
            }
            if (keys[curr] > x) {
                out = keys[curr];
                found = true;
                curr = leftChild[curr];
            } else {
                curr = rightChild[curr];
            }
        }
        return found;
    }
};

struct AVLNode {
    int key;
    int left;
    int right;
    int height;
};

// Implementation 2: Self-balancing recursive AVL tree backed by an index pool
class BalancedAVL {
private:
    vector<AVLNode> pool;
    vector<int> freeList;
    int root;
    int count;

    int allocNode(int x) {
        if (!freeList.empty()) {
            int idx = freeList.back();
            freeList.pop_back();
            pool[idx] = {x, -1, -1, 1};
            return idx;
        }
        int idx = (int)pool.size();
        pool.push_back({x, -1, -1, 1});
        return idx;
    }

    void freeNode(int idx) {
        freeList.push_back(idx);
    }

    int heightOf(int u) {
        return (u == -1) ? 0 : pool[u].height;
    }

    void updateHeight(int u) {
        if (u == -1) return;
        int lh = heightOf(pool[u].left);
        int rh = heightOf(pool[u].right);
        pool[u].height = 1 + (lh > rh ? lh : rh);
    }

    int balanceFactor(int u) {
        return (u == -1) ? 0 : heightOf(pool[u].left) - heightOf(pool[u].right);
    }

    int rotateRight(int y) {
        int x = pool[y].left;
        int t2 = pool[x].right;
        pool[x].right = y;
        pool[y].left = t2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    int rotateLeft(int x) {
        int y = pool[x].right;
        int t2 = pool[y].left;
        pool[y].left = x;
        pool[x].right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    int rebalance(int u) {
        updateHeight(u);
        int bf = balanceFactor(u);
        if (bf > 1) {
            if (balanceFactor(pool[u].left) < 0) {
                pool[u].left = rotateLeft(pool[u].left);
            }
            return rotateRight(u);
        }
        if (bf < -1) {
            if (balanceFactor(pool[u].right) > 0) {
                pool[u].right = rotateRight(pool[u].right);
            }
            return rotateLeft(u);
        }
        return u;
    }

    int minIndex(int u) {
        while (pool[u].left != -1) u = pool[u].left;
        return u;
    }

    int insertAt(int u, int x, bool &inserted) {
        if (u == -1) {
            inserted = true;
            return allocNode(x);
        }
        if (x < pool[u].key) {
            int child = insertAt(pool[u].left, x, inserted);
            pool[u].left = child;
        } else if (x > pool[u].key) {
            int child = insertAt(pool[u].right, x, inserted);
            pool[u].right = child;
        } else {
            return u;
        }
        return inserted ? rebalance(u) : u;
    }

    int removeAt(int u, int x, bool &removed) {
        if (u == -1) return -1;
        if (x < pool[u].key) {
            int child = removeAt(pool[u].left, x, removed);
            pool[u].left = child;
        } else if (x > pool[u].key) {
            int child = removeAt(pool[u].right, x, removed);
            pool[u].right = child;
        } else {
            removed = true;
            if (pool[u].left == -1 || pool[u].right == -1) {
                int child = (pool[u].left != -1) ? pool[u].left : pool[u].right;
                freeNode(u);
                return child;
            }
            int succ = minIndex(pool[u].right);
            int succKey = pool[succ].key;
            pool[u].key = succKey;
            bool dummy = false;
            int child = removeAt(pool[u].right, succKey, dummy);
            pool[u].right = child;
        }
        return removed ? rebalance(u) : u;
    }

public:
    BalancedAVL() {
        root = -1;
        count = 0;
    }

    void insert(int x) {
        bool inserted = false;
        root = insertAt(root, x, inserted);
        if (inserted) count++;
    }

    bool remove(int x) {
        bool removed = false;
        root = removeAt(root, x, removed);
        if (removed) count--;
        return removed;
    }

    bool search(int x) {
        int curr = root;
        while (curr != -1) {
            if (x == pool[curr].key) return true;
            curr = (x < pool[curr].key) ? pool[curr].left : pool[curr].right;
        }
        return false;
    }

    int getMin() {
        assert(!isEmpty());
        int curr = root;
        while (pool[curr].left != -1) curr = pool[curr].left;
        return pool[curr].key;
    }

    int getMax() {
        assert(!isEmpty());
        int curr = root;
        while (pool[curr].right != -1) curr = pool[curr].right;
        return pool[curr].key;
    }

    int getSize() {
        return count;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool getFloor(int x, int &out) {
        int curr = root;
        bool found = false;
        while (curr != -1) {
            if (pool[curr].key == x) {
                out = x;
                return true;
            }
            if (pool[curr].key < x) {
                out = pool[curr].key;
                found = true;
                curr = pool[curr].right;
            } else {
                curr = pool[curr].left;
            }
        }
        return found;
    }

    bool getCeil(int x, int &out) {
        int curr = root;
        bool found = false;
        while (curr != -1) {
            if (pool[curr].key == x) {
                out = x;
                return true;
            }
            if (pool[curr].key > x) {
                out = pool[curr].key;
                found = true;
                curr = pool[curr].left;
            } else {
                curr = pool[curr].right;
            }
        }
        return found;
    }
};

#endif
