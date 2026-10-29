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
        while (true)
        {
            if (currNode == nullptr || currNode->num_keys <= 0)
                break;
            int i = 0;
            while (i < currNode->num_keys && key > currNode->key[i])
                i++;
            if (i < currNode->num_keys && key == currNode->key[i])
            {
                node_key.node = currNode;
                node_key.index = i;
                node_key.isFound = true;
                return node_key;
            }
            if (currNode->is_leaf)
                return node_key;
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
        for (i = 0; i < node->num_keys; i++)
        {
            if(!node->is_leaf)
                DFS(static_cast<InternalNode<Type, Ord> *>(node)->child[i]);
            cout << node->key[i]<<" ";
        }
        if (!node->is_leaf)
            DFS(static_cast<InternalNode<Type, Ord> *>(node)->child[i]);
    }
    void eraseAlg(Node<Type,Ord>*node,Type key)
    {
        int idx=0;
        while (idx<node->num_keys && node->key[idx]<key)
        {
            idx++;
        }
        bool found = idx<node->num_keys && node->key[idx]==key;
        if(node->is_leaf)
        {
            if(found)
            {
                for (int i = idx+1; i < node->num_keys; i++)
                {
                    node->key[i-1]=node->key[i];
                }
                node->num_keys--;
            }
        }else
        {
            if(found)
            {
                Node<Type, Ord>* curr = static_cast<InternalNode<Type, Ord>*>(node)->child[idx];
                while (!curr->is_leaf)
                {
                    curr = static_cast<InternalNode<Type, Ord>*>(curr)->child[curr->num_keys];
                }
                Type pre = curr->key[curr->num_keys-1];
                node->key[idx] = pre;
                eraseAlg(static_cast<InternalNode<Type, Ord>*>(node)->child[idx],pre);
                //fix
            }else
            {
                eraseAlg(static_cast<InternalNode<Type, Ord>*>(node)->child[idx],key);
                //fix
            }
        }
    }
    void erase(Type key)
    {
        if(!root) return;
        eraseAlg(root,key);
        if (root->num_keys==0)
        {
            Node<Type, Ord>* old = root;
            if(root->is_leaf)
            {
                root = nullptr;
            }else
            {
                root = static_cast<InternalNode<Type, Ord>*>(root)->child[0];
            }
            delete old;
        }
    }
    static Node<Type, Ord>* createLeaf()
    {
        Node<Type,Ord>*leaf=new LeafNode<Type,Ord>();
        leaf->is_leaf=true;
        leaf->num_keys=0;
        return leaf;
    }
    static Node<Type, Ord>* createInternal()
    {
        Node<Type,Ord>*node=new InternalNode<Type,Ord>();
        node->is_leaf=false;
        node->num_keys=0;
        for (int i=0;i<=Ord;i++)
        {
            static_cast<InternalNode<Type,Ord>*>(node)->child[i]=nullptr;
        }
        return node;
    }
    static bool isFull(Node<Type, Ord>* node)
    {
        return node!=nullptr && node->num_keys==Ord;
    }

    void splitChild(InternalNode<Type, Ord> *parent, int index, Node<Type, Ord> *fullChild)
    {
        Node<Type, Ord> *node1;

        if (fullChild->is_leaf) {node1 = createLeaf();}
        else {node1 = createInternal();}
        int mid = Ord / 2;

        for (int i = mid + 1; i < Ord; i++)
        {
            node1->key[i - (mid + 1)] = fullChild->key[i];
            node1->num_keys++;
            fullChild->num_keys--;
        }

        if (!fullChild->is_leaf)
        {
            for (int i = mid + 1; i <= Ord; i++  )
            {
                static_cast<InternalNode<Type, Ord> *>(node1)->child[i-(mid+1)] = static_cast<InternalNode<Type, Ord> *>(
                fullChild)->child[i];
            }
        }

        for (int i=parent->num_keys;i>index;i--) {parent->key[i]=parent->key[i-1];}
        parent->key[index]=fullChild->key[mid];


        for (int i=parent->num_keys+1;i>index+1;i--) {parent->child[i]=parent->child[i-1];}
        parent->child[index+1]=node1;
        parent->num_keys++;
        fullChild->num_keys--;
    }
};

int main()
{

}