/* Ramy Zaher 20240187
   Mohamed Atef 20240512
   Adham Amgad  20240066
   Amir Mostafa 20240092
   Mohammed Mahmoud 20240527 */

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
    LeafNode()
    {

        this->is_leaf=true;
        this->num_keys=0;
    }
};

template <typename Type, int Ord>
struct InternalNode : public Node<Type, Ord>
{
    Node<Type, Ord> *child[Ord + 1];
    InternalNode()
    {

        this->is_leaf=false;
        this->num_keys=0;
        for (int i=0;i<=Ord;i++)
        {
            static_cast<InternalNode<Type,Ord>*>(this)->child[i]=nullptr;
        }

    }
};

template <typename Type, int Ord>
struct BTree
{
    Node<Type, Ord> *root =nullptr;

    bool search(Type key)
    {
        Node<Type, Ord> *currNode = root;
        while (true)
        {
            if (currNode == nullptr || currNode->num_keys <= 0)
                break;
            int i = 0;
            while (i < currNode->num_keys )
            {
                if (key <= currNode->key[i]) break;
                    i++;
            }
             if (i < currNode->num_keys && key == currNode->key[i])
                return true;
            if (currNode->is_leaf)
                return false;
            currNode = static_cast<InternalNode<Type, Ord> *>(currNode)->child[i];
        }

        return false;
    }

    void DFS(Node<Type,Ord>* node)
    {
        if (node == nullptr)
            return;
        int i = 0;
        for (i = 0; i < node->num_keys; i++)
        {
            if(!node->is_leaf) DFS(static_cast<InternalNode<Type, Ord> *>(node)->child[i]);
            cout << node->key[i]<<" ";
        }
        if (!node->is_leaf)
            DFS(static_cast<InternalNode<Type, Ord> *>(node)->child[i]);
    }
    void eraseAlg(Node<Type,Ord>*node,Type key)
    {
        int idx=0;
        while (idx<node->num_keys)
        {
        if (node->key[idx] >= key) break;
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
        }
        else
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
                fix(node , child , idx);
            }
            else
            {
                Node<Type , Ord>* child = static_cast<InternalNode<Type, Ord>*>(node)->child[idx];
                eraseAlg(child,key);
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
            }
            else
            {
                root = static_cast<InternalNode<Type, Ord>*>(root)->child[0];
            }
            freeNode(old);
        }

    }
    bool underflow(Node<Type,Ord>* node)
    {
        if (node == nullptr) return false;

        if (node != root)
        {
            if (node->num_keys <(Ord + 1)/2 - 1) return true;
            return false;
        }
        if (node->num_keys == 0) return true;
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

            // fix parent child
            for (int i = idx+2; i <= parent->num_keys; i++)
            {
                static_cast<InternalNode<Type, Ord> *>(parent)->child[i - 1]
                         =static_cast<InternalNode<Type, Ord> *>(parent)->child[i];
            }
            parent->num_keys--;
            freeNode(sibling);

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
            freeNode(child_node);
        }

    }

    void borrowFromRight(Node<Type, Ord> *parent,int idx )
    {
        Node<Type, Ord>* child = static_cast<InternalNode<Type, Ord>*>(parent)->child[idx];
        Node<Type, Ord>* sibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx+1];
        child->key[child->num_keys] = parent->key[idx];
        parent->key[idx] = sibling->key[0];
        for (int i = 1 ; i < sibling->num_keys; i++)
        {
            sibling->key[i - 1] = sibling->key[i];
        }
        if (!child->is_leaf)
        {
            static_cast<InternalNode<Type, Ord>*>(child)->child[child->num_keys+1]
                    = static_cast<InternalNode<Type, Ord>*>(sibling)->child[0];

            for (int i = 1; i <= sibling->num_keys; i++)
            {
                static_cast<InternalNode<Type, Ord>*>(sibling)->child[i - 1] =
                    static_cast<InternalNode<Type, Ord>*>(sibling)->child[i];
            }

        }
        child->num_keys++;
        sibling->num_keys--;
    }
    void borrowFromLeft(Node<Type, Ord> *parent,int idx)
    {
        Node<Type, Ord>* child = static_cast<InternalNode<Type, Ord>*>(parent)->child[idx];
        Node<Type, Ord>* sibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx-1];
        for (int i = child->num_keys; i > 0; i--)
        {
            child->key[i] = child->key[i - 1];
        }
        child->key[0] = parent->key[idx - 1];
        parent->key[idx - 1] = sibling->key[sibling->num_keys - 1];
        if (!child->is_leaf)
        {
            for (int i = child->num_keys + 1; i > 0; i--)
            {
                    static_cast<InternalNode<Type, Ord>*>(child)->child[i] =
                        static_cast<InternalNode<Type, Ord>*>(child)->child[i - 1];
            }
            static_cast<InternalNode<Type, Ord>*>(child)->child[0] =
            static_cast<InternalNode<Type, Ord>*>(sibling)->child[sibling->num_keys];

        }
        child->num_keys++;
        sibling->num_keys--;
    }
    void fix(Node<Type, Ord> *parent , Node<Type,Ord>* child, int idx )
    {
        if(!underflow(child)) return;
        int minKeys = (Ord+1)/2 -1;

        // right is the sibling
        if (idx < parent->num_keys)
        {
            Node<Type, Ord>*rightSibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx+1];
            if(rightSibling&&rightSibling->num_keys>minKeys)
            {
                borrowFromRight(parent,idx);
                return;
            }
        }
        if(idx>0)
            {
                Node<Type, Ord>*leftSibling = static_cast<InternalNode<Type, Ord> *>(parent)->child[idx-1];
                if(leftSibling&&leftSibling->num_keys>minKeys)
                {
                    borrowFromLeft(parent,idx);
                    return;
                }
            }
        merge(parent,idx);
    }
    bool isFull(Node<Type, Ord>* node)
    {
        return node!=nullptr && node->num_keys==Ord;
    }

    void splitChild(InternalNode<Type, Ord> *parent, int index, Node<Type, Ord> *fullChild)
    {
        Node<Type, Ord> *node1;

        if (fullChild->is_leaf) {node1 = new LeafNode<Type,Ord>();}
        else {node1 = new InternalNode<Type,Ord>();}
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
    void insertAlg(Node<Type, Ord>* node, Type key)
    {
        int i = node->num_keys - 1;
        while (i >= 0 )
        {
            if ( node->key[i] <= key) break;
            i--;
        }
        i++;
        if (node->is_leaf)
        {
            for (int j = node->num_keys; j > i; j--)
            {
                node->key[j] = node->key[j - 1];
            }
            node->key[i] = key;
            node->num_keys++;
        }
        else
        {
            Node<Type, Ord>* child = static_cast<InternalNode<Type, Ord>*>(node)->child[i];
            insertAlg(child, key);
            if (isFull(child))
            {
                splitChild(static_cast<InternalNode<Type, Ord> *>(node), i,child);
            }
        }
    }
    void insert(Type key)
    {
        if (search(key)) return;
        if (!root)
        {
            root = new LeafNode<Type,Ord>();
        }
        insertAlg(root, key);
        if (isFull(root))
        {
            InternalNode<Type, Ord>* newRoot = static_cast<InternalNode<Type, Ord>*>(new InternalNode<Type,Ord>());
            newRoot->child[0] = root;
            splitChild(newRoot, 0,root);
            root = newRoot;
        }
    }

    void freeNode(Node<Type, Ord>* node)
    {
        if (!node) return;
        if (node->is_leaf)
        {
            delete static_cast<LeafNode<Type, Ord>*>(node);
        }
        else
        {
            delete static_cast<InternalNode<Type, Ord>*>(node);
        }
    }

    void clear(Node<Type, Ord>* node)
    {
        if (!node) return;
        if (!node->is_leaf)
        {
           InternalNode<Type,Ord>* internalNode = static_cast<InternalNode<Type, Ord>*>(node);
            for (int i = 0; i <= internalNode->num_keys; i++)
            {
                clear(internalNode->child[i]);
            }
        }
        freeNode(node);
    }

    ~BTree()
    {
        clear(root);
        root = nullptr;
    }
};

int main()
{

}
