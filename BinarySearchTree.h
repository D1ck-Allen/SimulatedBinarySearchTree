#pragma once

#include <functional> // std::less
#include <iostream>
#include <queue> // std::queue
#include <utility> // std::pair

template <typename K, typename V, typename Comparator = std::less<K>>
class BinarySearchTree
{
    public:
        using key_type        = K;
        using value_type      = V;
        using key_compare     = Comparator;
        using pair            = std::pair<key_type, value_type>;
        using pointer         = pair*;
        using const_pointer   = const pair*;
        using reference       = pair&;
        using const_reference = const pair&;
        using difference_type = ptrdiff_t;
        using size_type       = size_t;

    private:
    struct BinaryNode
    {
        pair element;
        BinaryNode *left;
        BinaryNode *right;

        BinaryNode( const_reference theElement, BinaryNode *lt, BinaryNode *rt )
            : element{ theElement }, left{ lt }, right{ rt } { }
        
        BinaryNode( pair && theElement, BinaryNode *lt, BinaryNode *rt )
            : element{ std::move( theElement ) }, left{ lt }, right{ rt } { }
    };

    using node           = BinaryNode;
    using node_ptr       = node*;
    using const_node_ptr = const node*;

    node_ptr _root;
    size_type _size;
    key_compare comp;

public:
    // default constructor
    // O(1) Time complexity
    // Constructs an empty Binary Search Tree
    BinarySearchTree() {
        _size = 0;
        _root = nullptr;
    }
    // copy constructor
    // O(rhs.size()) Time complexity
    // Clones all the elements from rhs. Preserves the same tree structure
    BinarySearchTree( const BinarySearchTree & rhs ) {
        _size = rhs._size;
        _root = clone(rhs._root);
    }
    // move constructor
    // O(1) Time complexity
    // Moves the elements from rhs into a new binary search tree. rhs should be left empty after move
    BinarySearchTree( BinarySearchTree && rhs ) {
        _size = rhs._size;
        _root = rhs._root;
        rhs._size=0;
        rhs._root = nullptr;
    }
    // destructor
    // O(size()) Time complexity
    ~BinarySearchTree() {
        clear();
    }

    const_reference min() const { return min( _root )->element; }
    const_reference max() const { return max( _root )->element; }
    // O(1) Time complexity
    // Returns a const reference to the pair contained in the _root node.
    const_reference root() const {
        return _root->element;
    }
    bool contains( const key_type & x ) const { return contains( x, _root ); }
    value_type & find( const key_type & key ) { return find( key, _root )->element.second; }
    const value_type & find( const key_type & key ) const { return find( key, _root )->element.second; }
    // O(1) Time complexity
    // Returns whether BST is empty
    bool empty() const {
        return _size == 0;
    }
    //Returns number of elements in the BST
    // O(1) Time complexity
    size_type size() const {
        return _size;
    }

    void clear() {
        clear( _root );
        _root = nullptr;
        _size = 0;
    }
    void insert( const_reference x ) { insert( x, _root ); }
    void insert( pair && x ) { insert( std::move( x ), _root ); }
    void erase( const key_type & x ) { erase(x, _root); }

    // copy operator
    // O(size() + rhs.size()) Time complexity
    // Clones all elements of rhs into an existing tree. Tree must be emptied before copying elements into it
    // Returns a reference to the tree that has been copied into
    BinarySearchTree & operator=( const BinarySearchTree & rhs ) {
        if (this != &rhs){
            clear();
            _size = rhs._size;
            _root = clone(rhs._root);
        }
        return *this;
    }
    // move operator
    // O(size()) time complexity (O(n))
    // Moves the elements of rhs into an existing tree. make sure tree has been emptied before moving elements into it. Make sure rhs is empty afterward
    BinarySearchTree & operator=( BinarySearchTree && rhs ) {
        if (this != &rhs){
            clear();
            _size = rhs._size;
            _root = rhs._root;
        
            rhs._size = 0;
            rhs._root = nullptr;
        }
        return *this;
    }

private:
    //copy insert
    // O(size()) unbalanced time complexity (O(n))
    // O(log(size())) balanced time complexity (O(log(n)))
    // inserts a copy of x into tree and replaces content at key x if its already in tree (searches recursively)
    void insert( const_reference x, node_ptr & t ) {
        //node_ptr node = find(x.first, t);
        if(t == nullptr)
        {
            t = new node(x, nullptr, nullptr);
            _size++;
        }
        else if(comp(x.first, t->element.first))
        {
            insert(x, t->left);
        }
        else if(comp(t->element.first, x.first))
        {
            insert(x, t->right);
        }
        else
        {
            t->element.second = x.second;
        }
    }
    // move insert
    // O(size()) unbalanced time complexity (O(n))
    // O(log(size())) balanced time complexity (O(log(n)))
    // inserts a move of x into tree and replaces content at key x if its already in tree (searches recursively)
    void insert( pair && x, node_ptr & t ) {
        if(t == nullptr)
        {
            t = new node(std::move(x), nullptr, nullptr);
            _size++;
        }
        else if(comp(x.first, t->element.first))
        {
            insert(std::move(x), t->left);
        }
        else if(comp(t->element.first, x.first))
        {
            insert(std::move(x), t->right);
        }
        else
        {
            t->element.second = std::move(x.second);
        }
    }
    // erase function
    // O(size()) time complexity unbalanced tree (O(n))
    // O(log(size() ) ) time complexity balanced tree (O(log(n)))
    // 
    void erase( const key_type & x, node_ptr & t ) {
        if(t == nullptr)
        {
            return;
        }
        if (comp(x,t->element.first))
        {
            erase(x,t->left);
        } 
        else if (comp(t->element.first,x)) 
        {
            erase(x,t->right);
        } 
        else 
        {
            if (t->left==nullptr && t->right==nullptr)
            {
                delete t;
                t = nullptr;
                _size--;
            } 
            else if (t->left == nullptr)
            {
                node_ptr temp = t;
                t = temp->right;
                delete temp;
                temp = nullptr;
                _size--;
            } 
            else if (t->right == nullptr)
            {
                node_ptr temp = t;
                t = temp->left;
                delete temp;
                temp = nullptr;
                _size--;
            } 
            else 
            {
                const_node_ptr temp = min(t->right);
                t->element = temp->element;
                erase(temp->element.first,t->right);
            }           
        }
    }
    //return pointer to min element
    // O(size()) time complexity unbalanced
    // O(log(size())) time complexity balanced
    const_node_ptr min( const_node_ptr t ) const {
        //can call min on subtree
        if(t == nullptr)
        {
            return nullptr;
        }
        while(t->left != nullptr)
        {
            t = t->left;
        }
        return t;
    }
    //return pointer to max element
    // O(size()) time complexity unbalanced tree
    // O(log(size())) time complexity balanced tree
    const_node_ptr max( const_node_ptr t ) const {
        if(t == nullptr)
        {
            return nullptr;
        }
        while(t->right != nullptr)
        {
            t = t->right;
        }
        return t;
    }

    //finds if there is a node with key x in the tree. x should be compared with the first value of the pair (element.first)
    // O(size()) time complexity unbalanced tree
    // O(log(size())) time complexity balanced tree
    // runs through find function
    bool contains( const key_type & x, const_node_ptr t ) const {
        return find(x, t) != nullptr;


    }
    //return pointer to elemnt with key looking for
    // O(size()) time complexity unbalanced tree
    // O(log(size())) time complexity balanced tree
    node_ptr find( const key_type & key, node_ptr t ) {
        if (t == nullptr) 
        {
            return nullptr; 
        }
    
        if (comp(key, t->element.first))
        {
            return find(key, t->left); 
        } 
        else if (comp(t->element.first, key)) 
        {
            return find(key, t->right); 
        } 
        else 
        {
            return t; 
        }

    }
    //same as other find but is const
    // O(size()) time complexity unbalanced tree
    // O(log(size())) time complexity balanced tree
    const_node_ptr find( const key_type & key, const_node_ptr t ) const {
        if (t == nullptr) 
        {
            return nullptr; 
        }
    
        if (comp(key, t->element.first))
        {
            return find(key, t->left); 
        } 
        else if (comp(t->element.first, key)) 
        {
            return find(key, t->right); 
        } 
        else 
        {
            return t; 
        }

    }
    //have destructor call this
    // recursively destroys every node in the BST and resets the size
    // O(size()) time complexity
    void clear( node_ptr & t ) {
        if(t != nullptr)
        {
            clear(t->left);
            clear(t->right);
            delete t;
            t = nullptr;
            _size--;
        }
    }
    
    // recursively clones every node at and under t, and returns the node at the root of the cloned subtree. used for copy constructor and copy assignment
    // O(rhs.size()) time complexity (from the copy constructor/assignment)
    node_ptr clone ( const_node_ptr t ) const {
        if (t==nullptr){ 
            return nullptr; 
        }
        return new node{t->element,clone(t->left),clone(t->right)};
    }

public:
    template <typename KK, typename VV, typename CC>
    friend void printLevelByLevel( const BinarySearchTree<KK, VV, CC>& bst, std::ostream & out );

    template <typename KK, typename VV, typename CC>
    friend std::ostream& printNode(std::ostream& o, const typename BinarySearchTree<KK, VV, CC>::node& bn);

    template <typename KK, typename VV, typename CC>
    friend void printTree( const BinarySearchTree<KK, VV, CC>& bst, std::ostream & out );

    template <typename KK, typename VV, typename CC>
    friend void printTree(typename BinarySearchTree<KK, VV, CC>::const_node_ptr t, std::ostream & out, unsigned depth );

    template <typename KK, typename VV, typename CC>
    friend void vizTree(
        typename BinarySearchTree<KK, VV, CC>::const_node_ptr node, 
        std::ostream & out,
        typename BinarySearchTree<KK, VV, CC>::const_node_ptr prev
    );

    template <typename KK, typename VV, typename CC>
    friend void vizTree(
        const BinarySearchTree<KK, VV, CC> & bst, 
        std::ostream & out
    );
};

template <typename KK, typename VV, typename CC>
std::ostream& printNode(std::ostream & o, const typename BinarySearchTree<KK, VV, CC>::node & bn) {
    return o << '(' << bn.element.first << ", " << bn.element.second << ')';
}
// O(size()) time complexity

template <typename KK, typename VV, typename CC>
void printLevelByLevel( const BinarySearchTree<KK, VV, CC>& bst, std::ostream & out = std::cout ) {
    using node = typename BinarySearchTree<KK, VV, CC>::node;
    using node_ptr = typename BinarySearchTree<KK, VV, CC>::node_ptr;
    using const_node_ptr = typename BinarySearchTree<KK, VV, CC>::const_node_ptr;
    
    // TODO -- Guide in Instructions
    const_node_ptr temp;
    std::queue<const_node_ptr> q;
    int size;
    bool isNull = false;
    
    q.push(bst._root);
    if (bst._root==nullptr){return;}

    while (isNull==false){
        size = q.size();
        isNull = true;
        bool notnull = false;
        for (int i=0;i<size;i++){
            temp = q.front();
            q.pop();
            if (temp!=nullptr){
                notnull=true;
            }
            q.push(temp);
        }
        if (!notnull){
            break;
        }
        for (int i=0;i<size;i++){
            temp = q.front();
            q.pop();
            if (temp==nullptr){
                out << "null";
                q.push(nullptr);
                q.push(nullptr);
            } else {
                printNode<KK,VV,CC>(out,*temp);
                isNull = false;
                q.push(temp->left);
                q.push(temp->right);
            }
        }
        out << std::endl;
    }
}

template <typename KK, typename VV, typename CC>
void printTree( const BinarySearchTree<KK, VV, CC> & bst, std::ostream & out = std::cout ) { printTree<KK, VV, CC>(bst._root, out ); }

template <typename KK, typename VV, typename CC>
void printTree(typename BinarySearchTree<KK, VV, CC>::const_node_ptr t, std::ostream & out, unsigned depth = 0 ) {
    if (t != nullptr) {
        printTree<KK, VV, CC>(t->right, out, depth + 1);
        for (unsigned i = 0; i < depth; ++i)
            out << '\t';
        printNode<KK, VV, CC>(out, *t) << '\n';
        printTree<KK, VV, CC>(t->left, out, depth + 1);
    }
}

template <typename KK, typename VV, typename CC>
void vizTree(
    typename BinarySearchTree<KK, VV, CC>::const_node_ptr node, 
    std::ostream & out,
    typename BinarySearchTree<KK, VV, CC>::const_node_ptr prev = nullptr
) {
    if(node) {
        std::hash<KK> khash{};

        out << "\t" "node_" << (uint32_t) khash(node->element.first)
            << "[label=\"" << node->element.first 
            << " [" << node->element.second << "]\"];" << std::endl;
        
        if(prev)
            out << "\tnode_" << (uint32_t) khash(prev->element.first) <<  " -> ";
        else
            out << "\t";
        
        out << "node_" << (uint32_t) khash(node->element.first) << ";" << std::endl;
    
        vizTree<KK, VV, CC>(node->left, out, node);
        vizTree<KK, VV, CC>(node->right, out, node);
    }
}

template <typename KK, typename VV, typename CC>
void vizTree(
    const BinarySearchTree<KK, VV, CC> & bst, 
    std::ostream & out = std::cout
) {
    out << "digraph Tree {" << std::endl;
    vizTree<KK, VV, CC>(bst._root, out);
    out << "}" << std::endl;
}
