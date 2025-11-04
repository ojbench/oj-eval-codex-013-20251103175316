#ifndef SJTU_MAP_HPP
#define SJTU_MAP_HPP

#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {

template<class Key, class T, class Compare = std::less<Key>>
class map {
public:
    typedef pair<const Key, T> value_type;
    
private:
    enum Color { RED, BLACK };
    
    struct Node {
        value_type *data;
        Node *left;
        Node *right;
        Node *parent;
        Color color;
        
        Node(const value_type &val, Node *p = nullptr) 
            : left(nullptr), right(nullptr), parent(p), color(RED) {
            data = new value_type(val);
        }
        
        Node() : data(nullptr), left(nullptr), right(nullptr), parent(nullptr), color(BLACK) {}
        
        ~Node() {
            if (data) delete data;
        }
    };
    
    Node *root;
    Node *header;
    size_t node_count;
    Compare comp;
    
    void rotateLeft(Node *x) {
        Node *y = x->right;
        x->right = y->left;
        if (y->left != nullptr) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }
    
    void rotateRight(Node *x) {
        Node *y = x->left;
        x->left = y->right;
        if (y->right != nullptr) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }
    
    void fixInsert(Node *z) {
        while (z->parent != nullptr && z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node *y = z->parent->parent->right;
                if (y != nullptr && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateRight(z->parent->parent);
                }
            } else {
                Node *y = z->parent->parent->left;
                if (y != nullptr && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }
    
    void transplant(Node *u, Node *v) {
        if (u->parent == nullptr) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v != nullptr) v->parent = u->parent;
    }
    
    Node* minimum(Node *x) const {
        while (x->left != nullptr) x = x->left;
        return x;
    }
    
    Node* maximum(Node *x) const {
        while (x->right != nullptr) x = x->right;
        return x;
    }
    
    void fixDelete(Node *x, Node *x_parent) {
        while (x != root && (x == nullptr || x->color == BLACK)) {
            if (x == x_parent->left) {
                Node *w = x_parent->right;
                if (w && w->color == RED) {
                    w->color = BLACK;
                    x_parent->color = RED;
                    rotateLeft(x_parent);
                    w = x_parent->right;
                }
                if (w && (w->left == nullptr || w->left->color == BLACK) &&
                    (w->right == nullptr || w->right->color == BLACK)) {
                    w->color = RED;
                    x = x_parent;
                    x_parent = x->parent;
                } else if (w) {
                    if (w->right == nullptr || w->right->color == BLACK) {
                        if (w->left) w->left->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = x_parent->right;
                    }
                    w->color = x_parent->color;
                    x_parent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    rotateLeft(x_parent);
                    x = root;
                } else {
                    break;
                }
            } else {
                Node *w = x_parent->left;
                if (w && w->color == RED) {
                    w->color = BLACK;
                    x_parent->color = RED;
                    rotateRight(x_parent);
                    w = x_parent->left;
                }
                if (w && (w->right == nullptr || w->right->color == BLACK) &&
                    (w->left == nullptr || w->left->color == BLACK)) {
                    w->color = RED;
                    x = x_parent;
                    x_parent = x->parent;
                } else if (w) {
                    if (w->left == nullptr || w->left->color == BLACK) {
                        if (w->right) w->right->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = x_parent->left;
                    }
                    w->color = x_parent->color;
                    x_parent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rotateRight(x_parent);
                    x = root;
                } else {
                    break;
                }
            }
        }
        if (x != nullptr) x->color = BLACK;
    }
    
    void deleteNode(Node *z) {
        Node *y = z;
        Node *x;
        Node *x_parent;
        Color y_original_color = y->color;
        
        if (z->left == nullptr) {
            x = z->right;
            x_parent = z->parent;
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            x = z->left;
            x_parent = z->parent;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_original_color = y->color;
            x = y->right;
            if (y->parent == z) {
                x_parent = y;
            } else {
                x_parent = y->parent;
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        
        delete z;
        if (y_original_color == BLACK) {
            fixDelete(x, x_parent);
        }
    }
    
    Node* copyTree(Node *node, Node *parent) {
        if (node == nullptr) return nullptr;
        Node *newNode = new Node(*(node->data), parent);
        newNode->color = node->color;
        newNode->left = copyTree(node->left, newNode);
        newNode->right = copyTree(node->right, newNode);
        return newNode;
    }
    
    void clearTree(Node *node) {
        if (node == nullptr) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
    
    Node* findNode(const Key &key) const {
        Node *current = root;
        while (current != nullptr) {
            if (comp(key, current->data->first)) {
                current = current->left;
            } else if (comp(current->data->first, key)) {
                current = current->right;
            } else {
                return current;
            }
        }
        return nullptr;
    }
    
public:
    class const_iterator;
    class iterator {
        friend class map;
        friend class const_iterator;
    private:
        map *container;
        Node *node;
        
        iterator(map *m, Node *n) : container(m), node(n) {}
        
    public:
        iterator() : container(nullptr), node(nullptr) {}
        
        iterator(const iterator &other) : container(other.container), node(other.node) {}
        
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        iterator& operator++() {
            if (node == nullptr || node == container->header) {
                throw invalid_iterator();
            }
            
            if (node->right != nullptr) {
                node = container->minimum(node->right);
            } else {
                Node *p = node->parent;
                while (p != nullptr && node == p->right) {
                    node = p;
                    p = p->parent;
                }
                if (p == nullptr) {
                    node = container->header;
                } else {
                    node = p;
                }
            }
            return *this;
        }
        
        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }
        
        iterator& operator--() {
            if (node == nullptr) {
                throw invalid_iterator();
            }
            
            if (node == container->header) {
                if (container->root == nullptr) {
                    throw invalid_iterator();
                }
                node = container->maximum(container->root);
            } else if (node->left != nullptr) {
                node = container->maximum(node->left);
            } else {
                Node *p = node->parent;
                while (p != nullptr && node == p->left) {
                    node = p;
                    p = p->parent;
                }
                if (p == nullptr) {
                    throw invalid_iterator();
                }
                node = p;
            }
            return *this;
        }
        
        value_type& operator*() const {
            if (node == nullptr || node == container->header) {
                throw invalid_iterator();
            }
            return *(node->data);
        }
        
        bool operator==(const iterator &rhs) const {
            return container == rhs.container && node == rhs.node;
        }
        
        bool operator==(const const_iterator &rhs) const {
            return container == rhs.container && node == rhs.node;
        }
        
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
        
        value_type* operator->() const noexcept {
            return node->data;
        }
    };
    
    class const_iterator {
        friend class map;
        friend class iterator;
    private:
        const map *container;
        Node *node;
        
        const_iterator(const map *m, Node *n) : container(m), node(n) {}
        
    public:
        const_iterator() : container(nullptr), node(nullptr) {}
        
        const_iterator(const const_iterator &other) : container(other.container), node(other.node) {}
        
        const_iterator(const iterator &other) : container(other.container), node(other.node) {}
        
        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        const_iterator& operator++() {
            if (node == nullptr || node == container->header) {
                throw invalid_iterator();
            }
            
            if (node->right != nullptr) {
                node = container->minimum(node->right);
            } else {
                Node *p = node->parent;
                while (p != nullptr && node == p->right) {
                    node = p;
                    p = p->parent;
                }
                if (p == nullptr) {
                    node = const_cast<Node*>(container->header);
                } else {
                    node = p;
                }
            }
            return *this;
        }
        
        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --(*this);
            return tmp;
        }
        
        const_iterator& operator--() {
            if (node == nullptr) {
                throw invalid_iterator();
            }
            
            if (node == container->header) {
                if (container->root == nullptr) {
                    throw invalid_iterator();
                }
                node = container->maximum(container->root);
            } else if (node->left != nullptr) {
                node = container->maximum(node->left);
            } else {
                Node *p = node->parent;
                while (p != nullptr && node == p->left) {
                    node = p;
                    p = p->parent;
                }
                if (p == nullptr) {
                    throw invalid_iterator();
                }
                node = p;
            }
            return *this;
        }
        
        const value_type& operator*() const {
            if (node == nullptr || node == container->header) {
                throw invalid_iterator();
            }
            return *(node->data);
        }
        
        bool operator==(const iterator &rhs) const {
            return container == rhs.container && node == rhs.node;
        }
        
        bool operator==(const const_iterator &rhs) const {
            return container == rhs.container && node == rhs.node;
        }
        
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
        
        const value_type* operator->() const noexcept {
            return node->data;
        }
    };
    
    map() : root(nullptr), node_count(0) {
        header = new Node();
    }
    
    map(const map &other) : root(nullptr), node_count(other.node_count) {
        header = new Node();
        root = copyTree(other.root, nullptr);
    }
    
    map& operator=(const map &other) {
        if (this != &other) {
            clearTree(root);
            root = copyTree(other.root, nullptr);
            node_count = other.node_count;
        }
        return *this;
    }
    
    ~map() {
        clearTree(root);
        delete header;
    }
    
    T& at(const Key &key) {
        Node *node = findNode(key);
        if (node == nullptr) throw index_out_of_bound();
        return node->data->second;
    }
    
    const T& at(const Key &key) const {
        Node *node = findNode(key);
        if (node == nullptr) throw index_out_of_bound();
        return node->data->second;
    }
    
    T& operator[](const Key &key) {
        Node *node = findNode(key);
        if (node != nullptr) return node->data->second;
        
        value_type val(key, T());
        auto result = insert(val);
        return result.first->second;
    }
    
    const T& operator[](const Key &key) const {
        Node *node = findNode(key);
        if (node == nullptr) throw index_out_of_bound();
        return node->data->second;
    }
    
    iterator begin() {
        if (root == nullptr) return iterator(this, header);
        return iterator(this, minimum(root));
    }
    
    const_iterator cbegin() const {
        if (root == nullptr) return const_iterator(this, header);
        return const_iterator(this, minimum(root));
    }
    
    iterator end() {
        return iterator(this, header);
    }
    
    const_iterator cend() const {
        return const_iterator(this, header);
    }
    
    bool empty() const {
        return node_count == 0;
    }
    
    size_t size() const {
        return node_count;
    }
    
    void clear() {
        clearTree(root);
        root = nullptr;
        node_count = 0;
    }
    
    pair<iterator, bool> insert(const value_type &value) {
        Node *parent = nullptr;
        Node *current = root;
        
        while (current != nullptr) {
            parent = current;
            if (comp(value.first, current->data->first)) {
                current = current->left;
            } else if (comp(current->data->first, value.first)) {
                current = current->right;
            } else {
                return pair<iterator, bool>(iterator(this, current), false);
            }
        }
        
        Node *newNode = new Node(value, parent);
        node_count++;
        
        if (parent == nullptr) {
            root = newNode;
        } else if (comp(value.first, parent->data->first)) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        
        fixInsert(newNode);
        return pair<iterator, bool>(iterator(this, newNode), true);
    }
    
    void erase(iterator pos) {
        if (pos.node == nullptr || pos.node == header || pos.container != this) {
            throw invalid_iterator();
        }
        
        deleteNode(pos.node);
        node_count--;
    }
    
    size_t count(const Key &key) const {
        return findNode(key) != nullptr ? 1 : 0;
    }
    
    iterator find(const Key &key) {
        Node *node = findNode(key);
        if (node == nullptr) return end();
        return iterator(this, node);
    }
    
    const_iterator find(const Key &key) const {
        Node *node = findNode(key);
        if (node == nullptr) return cend();
        return const_iterator(this, node);
    }
};

}

#endif
