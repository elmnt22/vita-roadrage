#ifndef GAME_EVENTLISTENER_H
#define GAME_EVENTLISTENER_H

// TODO(header): MSL C++ <tree>/<map>/<set>/<utility>/<functional>
// Minimal stand-ins reproducing the MSL red-black tree used by this game: a tree is
// { size, header (only left_ = root), compressed_pair<Compare, leftmost> }, nodes are
// { left_, right_, parent_ | color, value } with color bit 1 = red.

extern "C" int fprintf(void* stream, const char* format, ...);
extern "C" void abort();
inline void* operator new(unsigned long, void* p) { return p; }
struct __msl_FILE {
    unsigned char m_pad[0x48];
};
extern "C" __msl_FILE __files[];

namespace std {

template <class T1, class T2>
struct pair {
    pair(const T1& a, const T2& b) : first(a), second(b) {}
    template <class U1, class U2>
    pair(const pair<U1, U2>& p) : first(p.first), second(p.second) {}

    T1 first;
    T2 second;
};

template <class T>
struct less {
    bool operator()(const T& x, const T& y) const { return x < y; }
};

template <class T1, class T2>
class __tree_pair : public T1 {
public:
    __tree_pair(const T1& a) : T1(a), second_(0) {}
    T2 second_;
};

struct __tree_size {
    __tree_size(const unsigned int& n) : n_(n) {}
    unsigned int n_;
};

struct __tree_allocator {};

struct __tree_node_base {
    enum { black = 0, red = 1 };

    __tree_node_base* parent() const { return (__tree_node_base*)((unsigned int)parent_ & ~1); }
    void set_parent(__tree_node_base* p) {
        parent_ = (__tree_node_base*)((unsigned int)p | ((unsigned int)parent_ & 1));
    }
    bool color() const { return (unsigned int)parent_ & 1; }
    void set_red() { parent_ = (__tree_node_base*)((unsigned int)parent_ | 1); }
    void set_black() { parent_ = (__tree_node_base*)((unsigned int)parent_ & ~1); }
    void set_color(bool c) {
        if (c) {
            set_red();
        } else {
            set_black();
        }
    }

    static void increment(__tree_node_base*& x);
    static void rotate_left_(__tree_node_base* x, __tree_node_base*& root);
    static void rotate_right_(__tree_node_base* x, __tree_node_base*& root);

    __tree_node_base* left_;   // 0x0
    __tree_node_base* right_;  // 0x4
    __tree_node_base* parent_; // 0x8
};

struct __tree_header {
    __tree_node_base* left_; // root
};

template <class T, class Compare>
class __tree {
public:
    typedef unsigned int size_type;
    typedef __tree_node_base node_base;

    struct node : public node_base {
        node(); // never constructed as a whole
        T value_; // 0xc
    };

    class iterator {
    public:
        iterator(node_base* n) : node_(n) {}
        T& operator*() const { return ((node*)node_)->value_; }
        T* operator->() const { return &((node*)node_)->value_; }
        iterator& operator++() {
            node_base::increment(node_);
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            ++*this;
            return tmp;
        }
        bool operator==(const iterator& x) const { return node_ == x.node_; }
        bool operator!=(const iterator& x) const { return node_ != x.node_; }

        node_base* node_;
    };

    class const_iterator {
    public:
        const_iterator(node_base* n) : node_(n) {}
        const_iterator(const iterator& i) : node_(i.node_) {}
        const T& operator*() const { return ((node*)node_)->value_; }
        const T* operator->() const { return &((node*)node_)->value_; }
        const_iterator& operator++() {
            node_base::increment(node_);
            return *this;
        }
        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++*this;
            return tmp;
        }
        bool operator==(const const_iterator& x) const { return node_ == x.node_; }
        bool operator!=(const const_iterator& x) const { return node_ != x.node_; }

        node_base* node_;
    };

    __tree(const Compare& comp, const __tree_allocator& a);
    __tree(const __tree& x);
    ~__tree() { clear(); }
    void clear() {
        if (root()) {
            destroy((node*)root());
        }
    }
    node_base* root() const { return header_.left_; }

    
    node_base* leftmost() const { return leftmost_.second_; }
    iterator begin() { return iterator(leftmost()); }
    iterator end() { return iterator((node_base*)&header_); }
    const_iterator begin() const { return const_iterator(leftmost()); }
    const_iterator end() const { return const_iterator((node_base*)&header_); }

    template <class K>
    iterator find(const K& k);
    template <class K>
    const_iterator find(const K& k) const;
    pair<iterator, bool> insert(const T& v);
    void erase(iterator i);
    template <class K>
    size_type erase(const K& k);

    void destroy(node* x);
    node* copy(const node* x);
    node* create_node(node_base* parent, bool left, bool leftmost, const T& v);

    __tree_size size_;                           // 0x0
    __tree_header header_;                       // 0x4
    __tree_pair<Compare, node_base*> leftmost_;  // 0x8
};

template <class Key, class Compare = less<Key> >
class set {
public:
    typedef Key value_type;
    typedef __tree<Key, Compare> tree_type;
    typedef typename tree_type::iterator iterator;
    typedef typename tree_type::const_iterator const_iterator;

    set(const Compare& comp = Compare(), const __tree_allocator& a = __tree_allocator()) : tree_(comp, a) {}

    // (the extra forwarding layers reproduce the original inlining depth)
    iterator end() { return end1(); }
    const_iterator begin() const { return const_iterator(leftmost1()); }
    const_iterator end() const { return end1(); }
    iterator find(const Key& k) { return tree_.find(k); }
    const_iterator find(const Key& k) const { return tree_.find(k); }

    iterator end1() { return tree_.end(); }
    const_iterator end1() const { return tree_.end(); }
    __tree_node_base* leftmost1() const { return tree_.leftmost(); }
    pair<iterator, bool> insert(const Key& k) { return tree_.insert(k); }
    unsigned int erase(const Key& k) { return tree_.erase(k); }

    tree_type tree_; // 0x0
};

template <class Key, class T, class Compare = less<Key> >
class map {
public:
    typedef Key key_type;
    typedef T mapped_type;
    typedef pair<const Key, T> value_type;

    class value_compare {
    public:
        value_compare(Compare c) : comp(c) {}
        bool operator()(const value_type& x, const value_type& y) const { return comp(x.first, y.first); }
        template <class K>
        bool operator()(const K& x, const value_type& y) const { return comp(x.first, y.first); }
        template <class K>
        bool operator()(const value_type& x, const K& y) const { return comp(x.first, y.first); }
        Compare comp;
    };

    typedef __tree<value_type, value_compare> tree_type;
    typedef typename tree_type::iterator iterator;
    typedef typename tree_type::const_iterator const_iterator;

    // The lookup key: the key plus a dummy word (the dummy is bound to a literal, hence
    // the .sdata constant).
    struct key_holder {
        key_holder(const Key& k, const int& d) : first(k), second(d) {}
        Key first;
        int second;
    };

    map(const Compare& comp = Compare(), const __tree_allocator& a = __tree_allocator()) : tree_(value_compare(comp), a) {}

    iterator begin() { return tree_.begin(); }
    iterator end() { return tree_.end(); }
    const_iterator begin() const { return tree_.begin(); }
    const_iterator end() const { return tree_.end(); }
    iterator find(const Key& k) { return tree_.find(key_holder(k, 0)); }
    const_iterator find(const Key& k) const { return tree_.find(key_holder(k, 0)); }
    pair<iterator, bool> insert(const value_type& v) { return tree_.insert(v); }

    tree_type tree_; // 0x0
};

inline void __tree_node_base::increment(__tree_node_base*& x) {
    __tree_node_base* y = x->right_;
    if (y) {
        while (y->left_) {
            y = y->left_;
        }
        x = y;
        return;
    }
    while (x != x->parent()->left_) {
        x = x->parent();
    }
    x = x->parent();
}

inline void __tree_node_base::rotate_left_(__tree_node_base* x, __tree_node_base*& root) {
    __tree_node_base* y = x->right_;
    if (root == x) {
        root = y;
    }
    x->right_ = y->left_;
    if (x->right_) {
        x->right_->set_parent(x);
    }
    y->set_parent(x->parent());
    if (x == x->parent()->left_) {
        x->parent()->left_ = y;
    } else {
        x->parent()->right_ = y;
    }
    y->left_ = x;
    x->set_parent(y);
}

inline void __tree_node_base::rotate_right_(__tree_node_base* x, __tree_node_base*& root) {
    __tree_node_base* y = x->left_;
    if (root == x) {
        root = y;
    }
    x->left_ = y->right_;
    if (x->left_) {
        x->left_->set_parent(x);
    }
    y->set_parent(x->parent());
    if (x == x->parent()->left_) {
        x->parent()->left_ = y;
    } else {
        x->parent()->right_ = y;
    }
    y->right_ = x;
    x->set_parent(y);
}

// Out-of-line (weak) red-black tree algorithms shared by every tree.
template <class Dummy>
struct __tree_algo {
    enum { black = 0, red = 1 };
    static void rotate_left(__tree_node_base* x, __tree_node_base*& root);
    static void rotate_right(__tree_node_base* x, __tree_node_base*& root);
    static void balance_insert(__tree_node_base* x, __tree_node_base* root);
    static void balance_erase(__tree_node_base* z, __tree_node_base* root);
};

template <class Dummy>
void __tree_algo<Dummy>::rotate_left(__tree_node_base* x, __tree_node_base*& root) {
    __tree_node_base::rotate_left_(x, root);
}

template <class Dummy>
void __tree_algo<Dummy>::rotate_right(__tree_node_base* x, __tree_node_base*& root) {
    __tree_node_base::rotate_right_(x, root);
}

template <class Dummy>
void __tree_algo<Dummy>::balance_insert(__tree_node_base* x, __tree_node_base* root) {
    x->set_red();
    while (x != root && x->parent()->color() == red) {
        if (x->parent() == x->parent()->parent()->left_) {
            __tree_node_base* y = x->parent()->parent()->right_;
            if (y && y->color() == red) {
                x->parent()->set_black();
                y->set_black();
                x = x->parent()->parent();
                x->set_red();
            } else {
                if (x == x->parent()->right_) {
                    x = x->parent();
                    rotate_left(x, root);
                }
                x->parent()->set_black();
                x->parent()->parent()->set_red();
                rotate_right(x->parent()->parent(), root);
            }
        } else {
            __tree_node_base* y = x->parent()->parent()->left_;
            if (y && y->color() == red) {
                x->parent()->set_black();
                y->set_black();
                x = x->parent()->parent();
                x->set_red();
            } else {
                if (x == x->parent()->left_) {
                    x = x->parent();
                    rotate_right(x, root);
                }
                x->parent()->set_black();
                x->parent()->parent()->set_red();
                rotate_left(x->parent()->parent(), root);
            }
        }
    }
    root->set_black();
}

template <class Dummy>
void __tree_algo<Dummy>::balance_erase(__tree_node_base* z, __tree_node_base* root) {
    __tree_node_base* y = z;
    if (y->left_ && y->right_) {
        __tree_node_base::increment(y);
    }
    __tree_node_base* x = y->left_;
    if (x == 0) {
        x = y->right_;
    }
    __tree_node_base* x_parent = y->parent();
    if (x) {
        x->set_parent(x_parent);
    }
    bool x_is_left;
    if (y == y->parent()->left_) {
        y->parent()->left_ = x;
        x_is_left = true;
    } else {
        y->parent()->right_ = x;
        x_is_left = false;
    }
    bool rebalance = y->color() == black;
    if (y != z) {
        y->set_parent(z->parent());
        if (y->parent()->left_ == z) {
            y->parent()->left_ = y;
        } else {
            y->parent()->right_ = y;
        }
        y->left_ = z->left_;
        if (y->left_) {
            y->left_->set_parent(y);
        } else {
            x_parent = y;
        }
        y->right_ = z->right_;
        if (y->right_) {
            y->right_->set_parent(y);
        } else {
            x_parent = y;
        }
        y->set_color(z->color());
        if (root == z) {
            root = y;
        }
    } else if (x == 0 && z == root) {
        rebalance = false;
    }
    if (!rebalance) {
        return;
    }
    while (x != root && (x == 0 || x->color() == black)) {
        if (x_is_left) {
            __tree_node_base* w = x_parent->right_;
            if (w->color() == red) {
                w->set_black();
                x_parent->set_red();
                __tree_node_base::rotate_left_(x_parent, root);
                w = x_parent->right_;
            }
            if ((w->left_ == 0 || w->left_->color() == black) &&
                (w->right_ == 0 || w->right_->color() == black)) {
                w->set_red();
                x = x_parent;
                x_parent = x_parent->parent();
                x_is_left = x == x_parent->left_;
            } else {
                if (w->right_ == 0 || w->right_->color() == black) {
                    w->left_->set_black();
                    w->set_red();
                    __tree_node_base::rotate_right_(w, root);
                    w = x_parent->right_;
                }
                w->set_color(x_parent->color());
                x_parent->set_black();
                w->right_->set_black();
                __tree_node_base::rotate_left_(x_parent, root);
                x = root;
            }
        } else {
            __tree_node_base* w = x_parent->left_;
            if (w->color() == red) {
                w->set_black();
                x_parent->set_red();
                __tree_node_base::rotate_right_(x_parent, root);
                w = x_parent->left_;
            }
            if ((w->right_ == 0 || w->right_->color() == black) &&
                (w->left_ == 0 || w->left_->color() == black)) {
                w->set_red();
                x = x_parent;
                x_parent = x_parent->parent();
                x_is_left = x == x_parent->left_;
            } else {
                if (w->left_ == 0 || w->left_->color() == black) {
                    w->right_->set_black();
                    w->set_red();
                    __tree_node_base::rotate_left_(w, root);
                    w = x_parent->left_;
                }
                w->set_color(x_parent->color());
                x_parent->set_black();
                w->left_->set_black();
                __tree_node_base::rotate_right_(x_parent, root);
                x = root;
            }
        }
    }
    if (x) {
        x->set_black();
    }
}

template <class T, class Compare>
__tree<T, Compare>::__tree(const Compare& comp, const __tree_allocator&) : size_(0), leftmost_(comp) {
    header_.left_ = 0;
    leftmost_.second_ = (node_base*)&header_;
}

template <class T, class Compare>
__tree<T, Compare>::__tree(const __tree& x) : size_(x.size_), header_(x.header_), leftmost_(x.leftmost_) {
    if (x.header_.left_) {
        header_.left_ = copy((const node*)x.header_.left_);
        header_.left_->set_parent((node_base*)&header_);
        node_base* p = header_.left_;
        while (p->left_) {
            p = p->left_;
        }
        leftmost_.second_ = p;
    } else {
        leftmost_.second_ = (node_base*)&header_;
    }
}

template <class T, class Compare>
template <class K>
typename __tree<T, Compare>::iterator __tree<T, Compare>::find(const K& k) {
    const Compare& comp = leftmost_;
    node_base* y = 0;
    node_base* x = header_.left_;
    while (x) {
        if (comp(k, ((node*)x)->value_)) {
            x = x->left_;
        } else {
            y = x;
            x = x->right_;
        }
    }
    if (y == 0 || comp(((node*)y)->value_, k)) {
        return end();
    }
    return iterator(y);
}

template <class T, class Compare>
template <class K>
typename __tree<T, Compare>::const_iterator __tree<T, Compare>::find(const K& k) const {
    const Compare& comp = leftmost_;
    node_base* y = 0;
    node_base* x = header_.left_;
    while (x) {
        if (comp(k, ((node*)x)->value_)) {
            x = x->left_;
        } else {
            y = x;
            x = x->right_;
        }
    }
    if (y == 0 || comp(((node*)y)->value_, k)) {
        return end();
    }
    return const_iterator(y);
}

template <class T, class Compare>
pair<typename __tree<T, Compare>::iterator, bool> __tree<T, Compare>::insert(const T& v) {
    const Compare& comp = leftmost_;
    node_base* y = (node_base*)&header_;
    node_base* found = 0;
    bool left = true;
    bool leftmost = true;
    node_base* x = header_.left_;
    while (x) {
        y = x;
        if (comp(v, ((node*)x)->value_)) {
            x = x->left_;
            left = true;
        } else {
            found = x;
            x = x->right_;
            left = false;
            leftmost = false;
        }
    }
    if (found == 0 || comp(((node*)found)->value_, v)) {
        return pair<iterator, bool>(iterator(create_node(y, left, leftmost, v)), true);
    }
    return pair<iterator, bool>(iterator(found), false);
}

template <class T, class Compare>
void __tree<T, Compare>::destroy(node* x) {
    if (x->left_) {
        destroy((node*)x->left_);
    }
    if (x->right_) {
        destroy((node*)x->right_);
    }
    ::operator delete(x);
}

template <class T, class Compare>
typename __tree<T, Compare>::node* __tree<T, Compare>::create_node(node_base* parent, bool left, bool leftmost,
                                                                   const T& v) {
    if (size_.n_ > 0xFFFFFFFE) {
        fprintf(&__files[2], "tree::insert length error\n");
        abort();
    }
    node* n = (node*)::operator new(sizeof(node));
    if (n == 0) {
        fprintf(&__files[2], "Memory allocation failure");
        abort();
    }
    new (&n->value_) T(v);
    n->left_ = n->right_ = 0;
    n->set_parent(parent);
    if (left) {
        parent->left_ = n;
    } else {
        parent->right_ = n;
    }
    size_.n_++;
    __tree_algo<int>::balance_insert(n, header_.left_);
    if (leftmost) {
        leftmost_.second_ = n;
    }
    return n;
}

template <class T, class Compare>
typename __tree<T, Compare>::node* __tree<T, Compare>::copy(const node* x) {
    node* y = (node*)::operator new(sizeof(node));
    if (y == 0) {
        fprintf(&__files[2], "Memory allocation failure");
        abort();
    }
    y->left_ = y->right_ = 0;
    if (x->left_) {
        y->left_ = copy((const node*)x->left_);
        y->left_->set_parent(y);
    }
    if (x->right_) {
        y->right_ = copy((const node*)x->right_);
        y->right_->set_parent(y);
    }
    new (&y->value_) T(x->value_);
    y->set_color(x->color());
    return y;
}

template <class T, class Compare>
void __tree<T, Compare>::erase(iterator i) {
    node_base* n = i.node_;
    if (n == leftmost_.second_) {
        node_base::increment(i.node_);
        leftmost_.second_ = i.node_;
    }
    __tree_algo<int>::balance_erase(n, header_.left_);
    ::operator delete(n);
    size_.n_--;
}

template <class T, class Compare>
template <class K>
typename __tree<T, Compare>::size_type __tree<T, Compare>::erase(const K& k) {
    iterator i = find(k);
    if (i == end()) {
        return 0;
    }
    erase(i);
    return 1;
}

} // namespace std

class EventManager;

class EventListener {
public:
    EventListener();
    virtual ~EventListener();
    virtual void HandleEvent(int id, void* data, unsigned int userData) = 0;

    EventManager* m_manager; // 0x4
};

struct EventListenerEntry {
    EventListenerEntry(EventListener* l, unsigned int d) : listener(l), userData(d) {}

    EventListener* listener; // 0x0
    unsigned int userData;   // 0x4
};

inline bool operator<(const EventListenerEntry& a, const EventListenerEntry& b) {
    if (a.listener < b.listener) {
        return true;
    }
    return false;
}

typedef std::set<EventListenerEntry> EventListenerSet;
typedef std::map<int, EventListenerSet> EventListenerMap;

// size 0x14. The destructor is inline: it and the vtable are emitted in the TU that defines the
// global instance (lbl_80269D84, the CGameSettings TU).
class EventManager {
public:
    virtual ~EventManager() {}

    bool AddListener(EventListener* listener, int id, unsigned int userData);
    bool RemoveListener(EventListener* listener, int id);
    bool RemoveAll(EventListener* listener);
    int TriggerEvent(int id, void* data) const;

    EventListenerMap m_listeners; // 0x4
};

#endif
