// CampusLedger - Core DSA structures
// This header contains small teaching implementations used by the student database:
// DynamicArray, LinkedList, LinkedStack, CircularQueue, BinarySearchTree,
// HashTable, MinHeap, and Graph (with BFS/DFS).

#ifndef CAMPUSCORE_STRUCTURES_HPP
#define CAMPUSCORE_STRUCTURES_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <queue>
#include <stack>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class DynamicArray {
private:
    T* data_;
    std::size_t size_;
    std::size_t capacity_;

    void grow() {
        const std::size_t newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;
        T* next = new T[newCapacity];
        for (std::size_t i = 0; i < size_; ++i) next[i] = data_[i];
        delete[] data_;
        data_ = next;
        capacity_ = newCapacity;
    }

public:
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}
    ~DynamicArray() { delete[] data_; }

    DynamicArray(const DynamicArray& other)
        : data_(other.capacity_ ? new T[other.capacity_] : nullptr),
          size_(other.size_), capacity_(other.capacity_) {
        for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        T* next = other.capacity_ ? new T[other.capacity_] : nullptr;
        for (std::size_t i = 0; i < other.size_; ++i) next[i] = other.data_[i];
        delete[] data_;
        data_ = next;
        size_ = other.size_;
        capacity_ = other.capacity_;
        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr; other.size_ = 0; other.capacity_ = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) return *this;
        delete[] data_;
        data_ = other.data_; size_ = other.size_; capacity_ = other.capacity_;
        other.data_ = nullptr; other.size_ = 0; other.capacity_ = 0;
        return *this;
    }

    void pushBack(const T& value) {
        if (size_ == capacity_) grow();
        data_[size_++] = value;
    }

    bool eraseAt(std::size_t index) {
        if (index >= size_) return false;
        for (std::size_t i = index; i + 1 < size_; ++i) data_[i] = data_[i + 1];
        --size_;
        return true;
    }

    void clear() { size_ = 0; }
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }
};

template <typename T>
class LinkedList {
private:
    struct Node {
        T value;
        Node* next;
        explicit Node(const T& v) : value(v), next(nullptr) {}
    };
    Node* head_;
    std::size_t size_;

public:
    LinkedList() : head_(nullptr), size_(0) {}
    ~LinkedList() { clear(); }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void pushFront(const T& value) {
        Node* node = new Node(value);
        node->next = head_;
        head_ = node;
        ++size_;
    }

    bool contains(const T& value) const {
        for (Node* current = head_; current; current = current->next)
            if (current->value == value) return true;
        return false;
    }

    bool removeFirst(const T& value) {
        Node* current = head_; Node* previous = nullptr;
        while (current && !(current->value == value)) { previous = current; current = current->next; }
        if (!current) return false;
        if (previous) previous->next = current->next; else head_ = current->next;
        delete current; --size_; return true;
    }

    bool popFront(T& value) {
        if (!head_) return false;
        Node* old = head_; value = old->value; head_ = old->next;
        delete old; --size_; return true;
    }

    void forEach(const std::function<void(const T&)>& action) const {
        for (Node* current = head_; current; current = current->next) action(current->value);
    }

    void clear() {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        size_ = 0;
    }

    std::size_t size() const { return size_; }
};


template <typename T>
class LinkedStack {
private:
    struct Node { T value; Node* next; explicit Node(const T& v) : value(v), next(nullptr) {} };
    Node* top_;
public:
    LinkedStack() : top_(nullptr) {}
    ~LinkedStack() { while (top_) { Node* next = top_->next; delete top_; top_ = next; } }
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;
    void push(const T& value) { Node* node = new Node(value); node->next = top_; top_ = node; }
    bool empty() const { return top_ == nullptr; }
    T& top() { return top_->value; }
    const T& top() const { return top_->value; }
    bool pop() {
        if (!top_) return false;
        Node* old = top_; top_ = top_->next; delete old; return true;
    }
    void clear() { while (pop()) {} }
};

template <typename T>
class CircularQueue {
private:
    DynamicArray<T> items_;
    std::size_t front_;
    std::size_t count_;
    std::size_t capacity_;

public:
    explicit CircularQueue(std::size_t capacity = 32)
        : front_(0), count_(0), capacity_(capacity) {
        for (std::size_t i = 0; i < capacity_; ++i) items_.pushBack(T{});
    }

    bool enqueue(const T& value) {
        if (count_ == capacity_ || capacity_ == 0) return false;
        const std::size_t rear = (front_ + count_) % capacity_;
        items_[rear] = value;
        ++count_;
        return true;
    }

    bool dequeue(T& value) {
        if (count_ == 0) return false;
        value = items_[front_];
        front_ = (front_ + 1) % capacity_;
        --count_;
        return true;
    }

    bool empty() const { return count_ == 0; }
};

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;
        explicit Node(const T& v) : value(v), left(nullptr), right(nullptr) {}
    };
    Node* root_;

    static Node* insertNode(Node* node, const T& value) {
        if (!node) return new Node(value);
        if (value < node->value) node->left = insertNode(node->left, value);
        else if (node->value < value) node->right = insertNode(node->right, value);
        return node;
    }

    static bool containsNode(Node* node, const T& value) {
        if (!node) return false;
        if (value == node->value) return true;
        return value < node->value ? containsNode(node->left, value)
                                   : containsNode(node->right, value);
    }

    static void inorderNode(Node* node, const std::function<void(const T&)>& action) {
        if (!node) return;
        inorderNode(node->left, action);
        action(node->value);
        inorderNode(node->right, action);
    }

    static Node* eraseNode(Node* node, const T& value, bool& erased) {
        if (!node) return nullptr;
        if (value < node->value) node->left = eraseNode(node->left, value, erased);
        else if (node->value < value) node->right = eraseNode(node->right, value, erased);
        else {
            erased = true;
            if (!node->left) { Node* right = node->right; delete node; return right; }
            if (!node->right) { Node* left = node->left; delete node; return left; }
            Node* successor = node->right;
            while (successor->left) successor = successor->left;
            node->value = successor->value;
            bool ignored = false;
            node->right = eraseNode(node->right, successor->value, ignored);
        }
        return node;
    }

    static void destroy(Node* node) {
        if (!node) return;
        destroy(node->left); destroy(node->right); delete node;
    }

public:
    BinarySearchTree() : root_(nullptr) {}
    ~BinarySearchTree() { clear(); }
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insert(const T& value) { root_ = insertNode(root_, value); }
    bool contains(const T& value) const { return containsNode(root_, value); }
    bool erase(const T& value) { bool erased = false; root_ = eraseNode(root_, value, erased); return erased; }
    void inorder(const std::function<void(const T&)>& action) const {
        inorderNode(root_, action);
    }
    void clear() { destroy(root_); root_ = nullptr; }
};

template <typename Key, typename Value>
class HashTable {
private:
    struct Entry {
        Key key;
        Value value;
        bool occupied;
        Entry() : key(), value(), occupied(false) {}
    };
    std::vector<Entry> buckets_;
    std::size_t count_;

    std::size_t indexFor(const Key& key) const {
        return std::hash<Key>{}(key) % buckets_.size();
    }

public:
    explicit HashTable(std::size_t capacity = 101)
        : buckets_(capacity ? capacity : 101), count_(0) {}

    void clear() {
        for (auto& entry : buckets_) entry.occupied = false;
        count_ = 0;
    }

    bool insert(const Key& key, const Value& value) {
        std::size_t index = indexFor(key);
        for (std::size_t checked = 0; checked < buckets_.size(); ++checked) {
            Entry& entry = buckets_[index];
            if (!entry.occupied || entry.key == key) {
                if (!entry.occupied) ++count_;
                entry.key = key;
                entry.value = value;
                entry.occupied = true;
                return true;
            }
            index = (index + 1) % buckets_.size();
        }
        return false;
    }

    bool find(const Key& key, Value& value) const {
        std::size_t index = indexFor(key);
        for (std::size_t checked = 0; checked < buckets_.size(); ++checked) {
            const Entry& entry = buckets_[index];
            if (!entry.occupied) return false;
            if (entry.key == key) { value = entry.value; return true; }
            index = (index + 1) % buckets_.size();
        }
        return false;
    }

    bool erase(const Key& key) {
        // Rebuild the probe cluster so linear probing remains searchable after deletion.
        std::size_t index = indexFor(key), probes = 0;
        while (probes++ < buckets_.size() && buckets_[index].occupied) {
            if (buckets_[index].key == key) {
                buckets_[index].occupied = false; --count_;
                std::size_t next = (index + 1) % buckets_.size();
                for (std::size_t checked = 0; checked < buckets_.size() && buckets_[next].occupied; ++checked) {
                    Entry moved = buckets_[next]; buckets_[next].occupied = false; --count_;
                    insert(moved.key, moved.value); next = (next + 1) % buckets_.size();
                }
                return true;
            }
            index = (index + 1) % buckets_.size();
        }
        return false;
    }

    std::size_t size() const { return count_; }
};

template <typename T>
class MinHeap {
private:
    std::vector<T> data_;
    void siftUp(std::size_t index) {
        while (index > 0) {
            std::size_t parent = (index - 1) / 2;
            if (!(data_[index] < data_[parent])) break;
            std::swap(data_[index], data_[parent]);
            index = parent;
        }
    }
    void siftDown(std::size_t index) {
        while (true) {
            std::size_t left = index * 2 + 1, right = left + 1, smallest = index;
            if (left < data_.size() && data_[left] < data_[smallest]) smallest = left;
            if (right < data_.size() && data_[right] < data_[smallest]) smallest = right;
            if (smallest == index) break;
            std::swap(data_[index], data_[smallest]);
            index = smallest;
        }
    }
public:
    void push(const T& value) { data_.push_back(value); siftUp(data_.size() - 1); }
    bool pop(T& value) {
        if (data_.empty()) return false;
        value = data_.front();
        data_.front() = data_.back();
        data_.pop_back();
        if (!data_.empty()) siftDown(0);
        return true;
    }
    bool empty() const { return data_.empty(); }
    bool contains(const T& value) const { return std::find(data_.begin(), data_.end(), value) != data_.end(); }
};

class Graph {
private:
    std::vector<std::vector<int>> adjacency_;
public:
    explicit Graph(std::size_t vertices = 0) : adjacency_(vertices) {}
    void reset(std::size_t vertices) { adjacency_.assign(vertices, {}); }
    std::size_t size() const { return adjacency_.size(); }
    void ensureSize(std::size_t vertices) { if (vertices > adjacency_.size()) adjacency_.resize(vertices); }
    bool addEdge(int from, int to) {
        if (from < 0 || to < 0 || static_cast<std::size_t>(from) >= size()
            || static_cast<std::size_t>(to) >= size() || from == to) return false;
        auto addUnique = [](std::vector<int>& list, int value) {
            for (int existing : list) if (existing == value) return;
            list.push_back(value);
        };
        addUnique(adjacency_[from], to);
        addUnique(adjacency_[to], from);
        return true;
    }
    std::vector<int> bfs(int start) const {
        std::vector<int> order;
        if (start < 0 || static_cast<std::size_t>(start) >= size()) return order;
        std::vector<bool> visited(size(), false);
        std::queue<int> pending;
        visited[start] = true; pending.push(start);
        while (!pending.empty()) {
            int current = pending.front(); pending.pop();
            order.push_back(current);
            for (int next : adjacency_[current]) if (!visited[next]) {
                visited[next] = true; pending.push(next);
            }
        }
        return order;
    }
    std::vector<int> dfs(int start) const {
        std::vector<int> order;
        if (start < 0 || static_cast<std::size_t>(start) >= size()) return order;
        std::vector<bool> visited(size(), false);
        dfsVisit(start, visited, order);
        return order;
    }
private:
    void dfsVisit(int current, std::vector<bool>& visited, std::vector<int>& order) const {
        visited[current] = true; order.push_back(current);
        for (int next : adjacency_[current]) if (!visited[next]) dfsVisit(next, visited, order);
    }
};


// Doubly linked list: each node points forward and backward.
template <typename T>
class DoublyLinkedList {
    struct Node { T value; Node* prev; Node* next; explicit Node(const T& v):value(v),prev(nullptr),next(nullptr){} };
    Node* head_ = nullptr; Node* tail_ = nullptr; std::size_t size_ = 0;
public:
    ~DoublyLinkedList(){ clear(); }
    void pushBack(const T& value){ Node* n=new Node(value); n->prev=tail_; if(tail_)tail_->next=n;else head_=n;tail_=n;++size_; }
    bool popFront(T& value){ if(!head_)return false; Node* n=head_;value=n->value;head_=n->next;if(head_)head_->prev=nullptr;else tail_=nullptr;delete n;--size_;return true; }
    bool contains(const T& value)const{for(Node*n=head_;n;n=n->next)if(n->value==value)return true;return false;}
    bool removeFirst(const T& value){for(Node*n=head_;n;n=n->next)if(n->value==value){if(n->prev)n->prev->next=n->next;else head_=n->next;if(n->next)n->next->prev=n->prev;else tail_=n->prev;delete n;--size_;return true;}return false;}
    void forEachForward(const std::function<void(const T&)>& fn)const{for(Node*n=head_;n;n=n->next)fn(n->value);}
    void forEachBackward(const std::function<void(const T&)>& fn)const{for(Node*n=tail_;n;n=n->prev)fn(n->value);}
    void clear(){while(head_){Node*n=head_->next;delete head_;head_=n;}tail_=nullptr;size_=0;}
    std::size_t size()const{return size_;}
};

// AVL tree keeps its height balanced after every insertion.
template <typename T>
class AVLTree {
    struct Node{T value;Node*left;Node*right;int height;explicit Node(const T&v):value(v),left(nullptr),right(nullptr),height(1){}};
    Node* root_=nullptr;
    int height(Node*n)const{return n?n->height:0;}
    int balance(Node*n)const{return n?height(n->left)-height(n->right):0;}
    void update(Node*n){n->height=1+std::max(height(n->left),height(n->right));}
    Node* rotateRight(Node*y){Node*x=y->left;Node*t=x->right;x->right=y;y->left=t;update(y);update(x);return x;}
    Node* rotateLeft(Node*x){Node*y=x->right;Node*t=y->left;y->left=x;x->right=t;update(x);update(y);return y;}
    Node* rebalance(Node*n){update(n);int b=balance(n);if(b>1){if(balance(n->left)<0)n->left=rotateLeft(n->left);return rotateRight(n);}if(b< -1){if(balance(n->right)>0)n->right=rotateRight(n->right);return rotateLeft(n);}return n;}
    Node* add(Node*n,const T&v){if(!n)return new Node(v);if(v<n->value)n->left=add(n->left,v);else if(n->value<v)n->right=add(n->right,v);else return n;return rebalance(n);}
    Node* eraseNode(Node*n,const T&v,bool&erased){if(!n)return nullptr;if(v<n->value)n->left=eraseNode(n->left,v,erased);else if(n->value<v)n->right=eraseNode(n->right,v,erased);else{erased=true;if(!n->left||!n->right){Node*child=n->left?n->left:n->right;delete n;return child;}Node*s=n->right;while(s->left)s=s->left;n->value=s->value;bool ignored=false;n->right=eraseNode(n->right,s->value,ignored);}return rebalance(n);}
    bool containsNode(Node*n,const T&v)const{if(!n)return false;if(v==n->value)return true;return v<n->value?containsNode(n->left,v):containsNode(n->right,v);}
    void walk(Node*n,const std::function<void(const T&)>&fn)const{if(!n)return;walk(n->left,fn);fn(n->value);walk(n->right,fn);}
    void destroy(Node*n){if(!n)return;destroy(n->left);destroy(n->right);delete n;}
public:
    ~AVLTree(){clear();} void insert(const T&v){root_=add(root_,v);} bool contains(const T&v)const{return containsNode(root_,v);} bool erase(const T&v){bool erased=false;root_=eraseNode(root_,v,erased);return erased;} void inorder(const std::function<void(const T&)>&fn)const{walk(root_,fn);} void clear(){destroy(root_);root_=nullptr;}
};

// Max heap returns the largest value first.
template <typename T>
class MaxHeap {
    std::vector<T> data_;
public:
    void push(const T&v){data_.push_back(v);std::size_t i=data_.size()-1;while(i>0){std::size_t p=(i-1)/2;if(!(data_[p]<data_[i]))break;std::swap(data_[p],data_[i]);i=p;}}
    bool pop(T&out){if(data_.empty())return false;out=data_[0];data_[0]=data_.back();data_.pop_back();std::size_t i=0;while(i<data_.size()){std::size_t l=i*2+1,r=l+1,b=i;if(l<data_.size()&&data_[b]<data_[l])b=l;if(r<data_.size()&&data_[b]<data_[r])b=r;if(b==i)break;std::swap(data_[i],data_[b]);i=b;}return true;}
    bool empty()const{return data_.empty();}
    bool contains(const T& value)const{return std::find(data_.begin(),data_.end(),value)!=data_.end();}
};

// Weighted graph and Dijkstra's shortest-path algorithm (non-negative weights).
class WeightedGraph {
    std::vector<std::vector<std::pair<int,int>>> edges_;
public:
    explicit WeightedGraph(std::size_t n=0):edges_(n){}
    void reset(std::size_t n){edges_.assign(n,{});}
    void ensureSize(std::size_t n){if(n>edges_.size())edges_.resize(n);}
    bool addEdge(int a,int b,int weight){if(a<0||b<0||a==b||weight<0||static_cast<std::size_t>(a)>=edges_.size()||static_cast<std::size_t>(b)>=edges_.size())return false;edges_[a].push_back({b,weight});edges_[b].push_back({a,weight});return true;}
    std::vector<int> shortestDistances(int start)const{const int INF=1000000000;std::vector<int>d(edges_.size(),INF);if(start<0||static_cast<std::size_t>(start)>=edges_.size())return d;using Pair=std::pair<int,int>;std::priority_queue<Pair,std::vector<Pair>,std::greater<Pair>>q;d[start]=0;q.push({0,start});while(!q.empty()){auto cur=q.top();q.pop();int dist=cur.first,u=cur.second;if(dist!=d[u])continue;for(auto edge:edges_[u])if(d[edge.first]>dist+edge.second){d[edge.first]=dist+edge.second;q.push({d[edge.first],edge.first});}}return d;}
};

#endif
