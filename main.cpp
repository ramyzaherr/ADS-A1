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
                Node<Type , Ord>* child = static_cast<InternalNode<Type, Ord>*>(node)->child[idx];
                eraseAlg(child,pre);
                //fix
                // if (underflow(child))
                // {
                //     merge(node,idx);
                // }
                fix(node , child , idx);
            }else
            {
                Node<Type , Ord>* child = static_cast<InternalNode<Type, Ord>*>(node)->child[idx];
                eraseAlg(child,key);
                //fix
                // if (underflow(child))
                // {
                //     merge(node,idx);
                // }
                fix(node , child , idx);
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
    bool underflow(Node<Type,Ord>* node)
    {
        if (node == nullptr)return false;

        if (node != root)
        {
            if (node->num_keys <(Ord + 1)/2 - 1)
            {
                return true;
            }
            return false;
        }
        if (node->num_keys == 0)return true;
        return  false;
    }

    void merge(Node<Type , Ord>* parent , int idx)
    {
        Node<Type, Ord>* child_node = static_cast<InternalNode<Type, Ord>*>(parent)->child[idx];
        Node<Type, Ord>* sibling;
        Type parent_key;

        // sibling is the right node
        if (idx != parent->num_keys)
        {
            sibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx+1];
            parent_key = static_cast<InternalNode<Type, Ord> *>(parent)->key[idx];
            child_node->key[child_node->num_keys] = parent_key;
            //child_node->num_keys++;

            if (!child_node->is_leaf)
            {
                int sibling_children = sibling->num_keys + 1;
                int i = child_node->num_keys+ 1;
                int j = 0;
                // move sibling children to child node
                while (j < sibling_children)
                {
                    static_cast<InternalNode<Type, Ord> *>(child_node)->child[i]
                                = static_cast<InternalNode<Type, Ord> *>(sibling)->child[j];
                    j++;
                    i++;
                }
            }
            // move sibling keys to child node
            int i = child_node->num_keys + 1;
            int j = 0;
            while (j < sibling->num_keys)
            {

                child_node->key[i] = sibling->key[j];
                i++;
                j++;
            }
            child_node->num_keys+= sibling->num_keys + 1;
            sibling->num_keys = 0;
            // fixing parent keys
            for (int i = idx+1; i < parent->num_keys; i++)
            {
                parent->key[i-1]=parent->key[i];
            }

            // fix oarent child
            for (int i = idx+2; i <= parent->num_keys; i++)
            {
                static_cast<InternalNode<Type, Ord> *>(parent)->child[i - 1]
                         =static_cast<InternalNode<Type, Ord> *>(parent)->child[i];
            }
            parent->num_keys--;
            delete sibling;

        }
        else
        {
            sibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx - 1];
            parent_key = static_cast<InternalNode<Type, Ord> *>(parent)->key[idx - 1];
            sibling->key[sibling->num_keys] = parent_key;

            // move children of child node to sibling
            if (!sibling->is_leaf)
            {
                int childNode_children = child_node->num_keys + 1;
                int i = sibling->num_keys + 1;
                int j = 0;

                while (j < childNode_children)
                {
                    static_cast<InternalNode<Type, Ord> *>(sibling)->child[i]
                        =static_cast<InternalNode<Type, Ord> *>(child_node)->child[j];
                    i++;
                    j++;
                }
            }
            // move keys of child node to sibling
            int i = sibling->num_keys + 1;
            int j = 0;
            while (j < child_node->num_keys)
            {
                sibling->key[i] = child_node->key[j];
                i++;
                j++;
            }
            sibling->num_keys += child_node->num_keys + 1;
            child_node->num_keys = 0;
            parent->num_keys--;
            delete child_node;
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

    void fix(Node<Type, Ord> *parent , Node<Type,Ord>* child, int idx )
    {
        Node<Type, Ord>* sibling;

        // right is the sibling
        if (idx != parent->num_keys) {
            sibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx+1];
            int number_keys = sibling->num_keys + 1 + child->num_keys;
            // borrow
            if (number_keys > Ord) {
                child->key[child->num_keys] = parent->key[idx];
                parent->key[idx] = sibling->key[0];

                for (int i = 1 ; i < sibling->num_keys; i++)
                {
                    sibling->key[i - 1] = sibling->key[i];
                }

                if (!child->is_leaf)
                {
                    static_cast<InternalNode<Type, Ord>*>(child)->child[child->num_keys]
                             = static_cast<InternalNode<Type, Ord>*>(sibling)->child[0];

                    for (int i = 1; i <= sibling->num_keys; i++) {
                        static_cast<InternalNode<Type, Ord>*>(sibling)->child[i - 1] =
                            static_cast<InternalNode<Type, Ord>*>(sibling)->child[i];
                    }

                }
                child->num_keys++;
                sibling->num_keys--;
            }
            else {
                if (underflow(child))
                    merge(parent, idx);
            }
        }
        else {
            sibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx - 1];
            int number_keys = sibling->num_keys + 1 + child->num_keys;

            if (number_keys > Ord) {

                for (int i = child->num_keys; i > 0; i--) {
                    child->key[i] = child->key[i - 1];
                }
                child->key[0] = parent->key[idx - 1];
                parent->key[idx - 1] = sibling->key[sibling->num_keys - 1];

                if (!child->is_leaf) {
                    for (int i = child->num_keys + 1; i > 0; i--) {
                        static_cast<InternalNode<Type, Ord>*>(child)->child[i] =
                            static_cast<InternalNode<Type, Ord>*>(child)->child[i - 1];
                    }
                    static_cast<InternalNode<Type, Ord>*>(child)->child[0] =
                        static_cast<InternalNode<Type, Ord>*>(sibling)->child[sibling->num_keys];

                }
                child->num_keys++;
                sibling->num_keys--;
            }
            else {
                if (underflow(child))
                    merge(parent, idx);
            }
        }
    }

    void insertNonFull(Node<Type, Ord>* node, Type key)
    {
        int i = node->num_keys - 1;
        if (node->is_leaf)
        {
            while (i >= 0 && node->key[i] > key)
            {
                node->key[i + 1] = node->key[i];
                i--;
            }
            node->key[i + 1] = key;
            node->num_keys++;
        }
        else
        {
            while (i >= 0 && node->key[i] > key)
            {
                i--;
            }
            i++;
            Node<Type, Ord>* child = static_cast<InternalNode<Type, Ord>*>(node)->child[i];
            if (isFull(child))
            {
                splitChild(static_cast<InternalNode<Type, Ord> *>(node), i, child);
                if (key > node->key[i])
                {
                    i++;
                }
            }
            insertNonFull(static_cast<InternalNode<Type, Ord> *>(node)->child[i], key);
        }
    }
    void insert(Type key)
    {
        if (search(key)) return;
        if (!root)
        {
            root = createLeaf();
        }
        if (isFull(root))
        {
            InternalNode<Type, Ord>* newRoot = static_cast<InternalNode<Type, Ord>*>(createInternal());
            newRoot->child[0] = root;
            splitChild(newRoot, 0, root);
            root = newRoot;
        }
        insertNonFull(root, key);
    }
};

int main()
{
    
}