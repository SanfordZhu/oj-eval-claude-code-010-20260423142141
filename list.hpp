#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {

template<typename T>
class list {
protected:
    class node {
    public:
        node *prev, *next;
        T *val;
        node() : prev(nullptr), next(nullptr), val(nullptr) {}
        explicit node(const T &v) : prev(nullptr), next(nullptr), val(new T(v)) {}
        ~node() { if (val) delete val; }
    };

protected:
    node *head;
    size_t sz;

    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        return cur;
    }
    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        list *owner;
        node *cur;
        friend class list;
        friend class const_iterator;
    public:
        iterator() : owner(nullptr), cur(nullptr) {}
        iterator(list *o, node *c) : owner(o), cur(c) {}
        iterator operator++(int) {
            if (!owner || !cur || cur == owner->head) throw invalid_iterator();
            iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        iterator & operator++() {
            if (!owner || !cur || cur == owner->head) throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        iterator operator--(int) {
            if (!owner || !cur) throw invalid_iterator();
            iterator tmp = *this;
            if (cur == owner->head) {
                if (owner->sz == 0) throw invalid_iterator();
                cur = owner->head->prev;
            } else {
                cur = cur->prev;
            }
            return tmp;
        }
        iterator & operator--() {
            if (!owner || !cur) throw invalid_iterator();
            if (cur == owner->head) {
                if (owner->sz == 0) throw invalid_iterator();
                cur = owner->head->prev;
            } else {
                cur = cur->prev;
            }
            return *this;
        }
        T & operator *() const {
            if (!owner || !cur || cur == owner->head || !cur->val) throw invalid_iterator();
            return *(cur->val);
        }
        T * operator ->() const {
            if (!owner || !cur || cur == owner->head || !cur->val) throw invalid_iterator();
            return cur->val;
        }
        bool operator==(const iterator &rhs) const { return owner == rhs.owner && cur == rhs.cur; }
        bool operator==(const const_iterator &rhs) const;
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const;
    };

    class const_iterator {
    private:
        const list *owner;
        const node *cur;
        friend class list;
    public:
        const_iterator() : owner(nullptr), cur(nullptr) {}
        const_iterator(const list *o, const node *c) : owner(o), cur(c) {}
        const_iterator(const iterator &it) : owner(it.owner), cur(it.cur) {}
        const_iterator operator++(int) {
            if (!owner || !cur || cur == owner->head) throw invalid_iterator();
            const_iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        const_iterator & operator++() {
            if (!owner || !cur || cur == owner->head) throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        const_iterator operator--(int) {
            if (!owner || !cur) throw invalid_iterator();
            const_iterator tmp = *this;
            if (cur == owner->head) {
                if (owner->sz == 0) throw invalid_iterator();
                cur = owner->head->prev;
            } else {
                cur = cur->prev;
            }
            return tmp;
        }
        const_iterator & operator--() {
            if (!owner || !cur) throw invalid_iterator();
            if (cur == owner->head) {
                if (owner->sz == 0) throw invalid_iterator();
                cur = owner->head->prev;
            } else {
                cur = cur->prev;
            }
            return *this;
        }
        const T & operator *() const {
            if (!owner || !cur || cur == owner->head || !cur->val) throw invalid_iterator();
            return *(cur->val);
        }
        const T * operator ->() const {
            if (!owner || !cur || cur == owner->head || !cur->val) throw invalid_iterator();
            return cur->val;
        }
        bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && cur == rhs.cur; }
        bool operator==(const iterator &rhs) const { return owner == rhs.owner && cur == rhs.cur; }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
    };

    list() : head(new node()), sz(0) {
        head->next = head->prev = head;
    }
    list(const list &other) : list() {
        for (node *p = other.head->next; p != other.head; p = p->next) {
            push_back(*(p->val));
        }
    }
    virtual ~list() {
        clear();
        delete head;
    }
    list &operator=(const list &other) {
        if (this == &other) return *this;
        clear();
        for (node *p = other.head->next; p != other.head; p = p->next) {
            push_back(*(p->val));
        }
        return *this;
    }

    const T & front() const {
        if (sz == 0) throw container_is_empty();
        return *(head->next->val);
    }
    const T & back() const {
        if (sz == 0) throw container_is_empty();
        return *(head->prev->val);
    }

    iterator begin() { return iterator(this, head->next); }
    const_iterator cbegin() const { return const_iterator(this, head->next); }
    iterator end() { return iterator(this, head); }
    const_iterator cend() const { return const_iterator(this, head); }

    virtual bool empty() const { return sz == 0; }
    virtual size_t size() const { return sz; }

    virtual void clear() {
        node *p = head->next;
        while (p != head) {
            node *nxt = p->next;
            erase(p);
            delete p;
            p = nxt;
        }
        head->next = head->prev = head;
        sz = 0;
    }

    virtual iterator insert(iterator pos, const T &value) {
        if (pos.owner != this || !pos.cur) throw invalid_iterator();
        node *cur = new node(value);
        insert(pos.cur, cur);
        ++sz;
        return iterator(this, cur);
    }

    virtual iterator erase(iterator pos) {
        if (sz == 0) throw container_is_empty();
        if (pos.owner != this || !pos.cur || pos.cur == head) throw invalid_iterator();
        node *nxt = pos.cur->next;
        erase(pos.cur);
        delete pos.cur;
        --sz;
        return iterator(this, nxt);
    }

    void push_back(const T &value) { insert(end(), value); }
    void pop_back() {
        if (sz == 0) throw container_is_empty();
        iterator it(this, head->prev);
        erase(it);
    }
    void push_front(const T &value) { insert(begin(), value); }
    void pop_front() {
        if (sz == 0) throw container_is_empty();
        iterator it(this, head->next);
        erase(it);
    }

    void sort() {
        if (sz <= 1) return;
        node **arr = new node*[sz];
        size_t i = 0;
        for (node *p = head->next; p != head; p = p->next) arr[i++] = p;
        sjtu::sort<node*>(arr, arr + sz, std::function<bool(node* const&, node* const&)>(
            [](node* const &a, node* const &b){ return *(a->val) < *(b->val); }
        ));
        head->next = arr[0];
        arr[0]->prev = head;
        for (size_t k = 1; k < sz; ++k) {
            arr[k-1]->next = arr[k];
            arr[k]->prev = arr[k-1];
        }
        arr[sz-1]->next = head;
        head->prev = arr[sz-1];
        delete [] arr;
    }

    void merge(list &other) {
        if (this == &other || other.sz == 0) return;
        node *a = head->next;
        node *b = other.head->next;
        while (a != head && b != other.head) {
            if (*(b->val) < *(a->val)) {
                node *nextb = b->next;
                other.erase(b);
                insert(a, b);
                ++sz; --other.sz;
                b = nextb;
            } else {
                a = a->next;
            }
        }
        while (b != other.head) {
            node *nextb = b->next;
            other.erase(b);
            insert(head, b);
            ++sz; --other.sz;
            b = nextb;
        }
        other.head->next = other.head->prev = other.head;
    }

    void reverse() {
        if (sz <= 1) return;
        node *p = head;
        do {
            node *tmp = p->next;
            p->next = p->prev;
            p->prev = tmp;
            p = tmp;
        } while (p != head);
    }

    void unique() {
        if (sz <= 1) return;
        node *p = head->next;
        while (p != head) {
            node *q = p->next;
            while (q != head && *(p->val) == *(q->val)) {
                node *nxt = q->next;
                erase(q);
                delete q;
                --sz;
                q = nxt;
            }
            p = q;
        }
    }
};

// iterator/const_iterator cross equality
template<typename T>
bool list<T>::iterator::operator==(const const_iterator &rhs) const {
    return owner == rhs.owner && cur == rhs.cur;
}
template<typename T>
bool list<T>::iterator::operator!=(const const_iterator &rhs) const {
    return !( *this == rhs );
}

}

#endif //SJTU_LIST_HPP
