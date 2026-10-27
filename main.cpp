#include <bits/stdc++.h>
using namespace std;

template <typename Type, int Ord>
struct Node
{
    bool is_leaf;
    int num_keys;
    Type key[Ord];
};

template <typename Type, int Ord>
struct LeafNode : public Node<Type, Ord>
{
};

template <typename Type, int Ord>
struct InternalNode : public Node<Type, Ord>
{
    Node<Type, Ord> *child[Ord + 1];
};

template <typename Type, int Ord>
struct BTree
{
    Node<Type, Ord> *root;
    struct NodeKey
    {
        Node <Type, Ord>* node = nullptr;
        int index = -1;
        bool isFound = false;
    };

    NodeKey getNode(Type key)
    {
        Node<Type, Ord> *currNode = root;
        NodeKey node_key;
        while (currNode != nullptr && currNode->num_keys > 0)
        {
            int i = 0;
            while (i < currNode->num_keys && key > currNode->key[i])
            {
                i++;
            }
            if (i < currNode->num_keys && key == currNode->key[i])
            {
                node_key.node = currNode;
                node_key.index = i;
                node_key.isFound = true;
                return node_key;
            }
            if (currNode->is_leaf)
            {
                return node_key;
            }
            currNode = static_cast<InternalNode<Type, Ord> *>(currNode)->child[i];
        }
        
        return node_key;
    }

    bool search(Type key)
    {
        return getNode(key).isFound;
    }

    void DFS(Node<Type,Ord>* node)
    {
        if (node == nullptr)
            return;
        int i = 0;
        for (; i < node->num_keys;i++)
        {
            if(!node->is_leaf)
                DFS(static_cast<InternalNode<Type, Ord> *>(node)->child[i]);
            cout << node->key[i]<<" ";
        }
        if (!node->is_leaf)
            DFS(static_cast<InternalNode<Type, Ord> *>(root)->child[i]);
    }
};

int main()
{

}