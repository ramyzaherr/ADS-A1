
#include<bits/stdc++.h>
using namespace std;

template<typename Type,int Ord>
struct Node
{
    bool is_leaf;
    int num_keys;
    Type key[Ord];
};

template<typename Type,int Ord>
struct LeafNode:public Node<Type,Ord>
{
};

template<typename Type,int Ord>
struct InternalNode:public Node<Type,Ord>
{
    Node<Type,Ord>*child[Ord+1];
};

template<typename Type,int Ord>
struct BTree
{
    Node<Type,Ord>* root;
};

int main()
{









}