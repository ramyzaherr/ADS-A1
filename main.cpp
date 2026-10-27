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
    BTree<string, 5> bt;
    Node<string, 5> *root = new InternalNode<string, 5>;
    root->is_leaf = false;
    root->num_keys = 3;
    root->key[0] = "C";
    root->key[1] = "G";
    root->key[2] = "K";
    Node<string, 5> *node1 = new LeafNode<string, 5>;
    node1->is_leaf = true;
    node1->num_keys = 2;
    node1->key[0] = "A";
    node1->key[1] = "B";
    Node<string, 5> *node2 = new LeafNode<string, 5>;
    node2->is_leaf = true;
    node2->num_keys = 2;
    node2->key[0] = "D";
    node2->key[1] = "E";
    Node<string, 5> *node3 = new LeafNode<string, 5>;
    node3->is_leaf = true;
    node3->num_keys = 2;
    node3->key[0] = "I";
    node3->key[1] = "J";
    
    Node<string, 5> *node4 = new LeafNode<string, 5>;
    node4->is_leaf = true;
    node4->num_keys = 2;
    node4->key[0] = "S";
    node4->key[1] = "T";
    static_cast<InternalNode<string, 5> *>(root)->child[0] = node1;
    static_cast<InternalNode<string, 5> *>(root)->child[1] = node2;
    static_cast<InternalNode<string, 5> *>(root)->child[2] = node3;
    static_cast<InternalNode<string, 5> *>(root)->child[3] = node4;
    bt.root = root;
    // cout << bt.search("C") << endl;
    // cout << bt.search("G") << endl;
    // cout << bt.search("A") << endl;
    // cout << bt.search("B") << endl;
    // cout << bt.search("I") << endl;
    // cout << bt.search("J") << endl;
    // cout << bt.search("K") << endl;
    bt.DFS(root);
}