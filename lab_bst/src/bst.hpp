/**
 * @file bst.cpp
 * Definitions of the binary tree functions you'll be writing for this lab.
 * You'll need to modify this file.
 */

template <class K, class V>
V BST<K, V>::find(const K& key){
    Node * found = find(root, key);
    if(!found){return V();}
    return found->value;
}

template <class K, class V>
struct BST<K, V>::Node* & BST<K, V>::find(Node* & subtree, const K& key){
    if(!subtree){
        return subtree;
    }
    if(subtree->key == key){
        return subtree;
    }

    if(key > subtree->key){
        return find(subtree->right, key);
    }
    return find(subtree->left, key);
}

template <class K, class V>
void BST<K, V>::insert(const K & key, const V & value){
    insert(root, key, value);
}

template <class K, class V>
void BST<K, V>::insert(Node*& subtree, const K& key, const V& value){
    Node*& to_insert = find(subtree,key);

    if(!to_insert){
        to_insert = new Node(key, value);
    }
}

template <class K, class V>
void BST<K, V>::swap(Node*& first, Node*& second){
    Node* temp = second;
    second = first;
    first = temp;

    temp = first->right;
    first->right = second->right;
    second->right = temp;

    
    temp = first->left;
    first->left = second->left;
    second->left = temp;
}

template <class K, class V>
void BST<K, V>::remove(const K& key){
    remove(root, key);
}

template <class K, class V>
void BST<K, V>::remove(Node*& subtree, const K& key){
    Node*& to_delete = find(subtree, key);  if(!to_delete){return;}
    Node* to_delete_fixed = to_delete;
    
    if(to_delete->right && to_delete->left){
        auto order = getInorderTraversal();
        int index = -1;
        for(unsigned i = 0; order.size() > i; i++){
            if(order[i] == key){
                index = i;
                break;
            }
        }
        Node*& to_swap = find(subtree, order[index - 1]);

        if(to_swap->key == to_delete->left->key){
            swap(to_delete, to_swap);

            if(to_delete->left->right){
                to_delete->left = to_delete->left->right;
            } else{
                to_delete->left = to_delete->left->left;
            }
        } else {
            swap(to_delete, to_swap);

            if(to_swap->right){
                to_swap = to_swap->right;
            } else{
                to_swap = to_swap->left;
            }
        }
    } else {
        if(to_delete->right){
            to_delete = to_delete->right;
        } else{
            to_delete = to_delete->left;
        }
    }
    delete to_delete_fixed;
}

template <class K, class V>
BST<K, V> listBuild(std::vector<std::pair<K, V>> inList){
    BST<K, V> to_return{};
    for(auto i: inList){
        to_return.insert(i.first,i.second);
    }
    return to_return;
}

template <class K, class V>
std::vector<int> allBuild(std::vector<std::pair<K, V>> inList){
    std::vector<int> to_return(inList.size());
    std::stable_sort(inList.begin(), inList.end());

    do{
        to_return[listBuild(inList).height()] += 1;
    }
    while (std::next_permutation(inList.begin(), inList.end()));
    
    return to_return;
}