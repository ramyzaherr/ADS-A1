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
    bool search(Type key)
    {
        Node<Type, Ord> *currNode = root;
        while (currNode != nullptr && currNode->num_keys>0)
        {
            int i = 0;
            while(i <currNode->num_keys && key > currNode->key[i])
            {
                i++;
                if (key < currNode->key[i])
                {
                    if (!currNode->is_leaf)
                    {
                        auto internal = static_cast<InternalNode<Type, Ord> *>(currNode);
                        currNode = internal->child[i];
                        break;
                    }
                    else
                    {
                        return false;
                    }
                }
                else if (key > currNode->key[i])
                {
                    if (!currNode->is_leaf)
                    {
                        auto internal = static_cast<InternalNode<Type, Ord> *>(currNode);
                        if (i == currNode->num_keys - 1)
                        {
                            currNode = internal->child[i + 1];
                            break;
                        }
                    }
                    else if (i == currNode->num_keys - 1)
                    {
                        return false;
                    }
                }
                else
                {
                    return true;
                }
            }
        }
        return false;
    }
};

int main()
{
    
}