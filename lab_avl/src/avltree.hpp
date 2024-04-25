/**
 * @file avltree.cpp
 * Definitions of the binary tree functions you'll be writing for this lab.
 * You'll need to modify this file.
 */

template <class K, class V>
V AVLTree<K, V>::find(const K& key){
    Node * found = find(root, key);
    if(!found){return V();}
    return found->value;
}

template <class K, class V>
struct AVLTree<K, V>::Node* & AVLTree<K, V>::find(Node*& subtree, const K& key){
    if (subtree == NULL)
        return subtree;
    else if (key == subtree->key)
        return subtree;
    else {
        if (key < subtree->key)
            return find(subtree->left, key);
        else
            return find(subtree->right, key);
    }
}

template <class K, class V>
void AVLTree<K, V>::rotateLeft(Node*& t){
    functionCalls.push_back("rotateLeft"); // Stores the rotation name (don't remove this)
    Node* sub_head = t;
    t = sub_head->right;
    sub_head->right = sub_head->right->left;
    t->left = sub_head;

    int right_h = (sub_head->right) ? sub_head->right->height : -1;
    int left_h = (sub_head->left) ? sub_head->left->height : -1;
    sub_head->height =  std::max(left_h, right_h) + 1;

    right_h = (t->right) ? t->right->height : -1;
    left_h = (t->left) ? t->left->height : -1;
    t->height = std::max(left_h, right_h) + 1;
}

template <class K, class V>
void AVLTree<K, V>::rotateLeftRight(Node*& t){
    functionCalls.push_back("rotateLeftRight"); // Stores the rotation name (don't remove this)
    // Implemented for you:
    rotateLeft(t->left);
    rotateRight(t);
}

template <class K, class V>
void AVLTree<K, V>::rotateRight(Node*& t){
    functionCalls.push_back("rotateRight"); // Stores the rotation name (don't remove this)
    Node* sub_head = t;
    t = sub_head->left;
    sub_head->left = sub_head->left->right;
    t->right = sub_head;
    
    int right_h = (sub_head->right) ? sub_head->right->height : -1;
    int left_h = (sub_head->left) ? sub_head->left->height : -1;
    sub_head->height =  std::max(left_h, right_h) + 1;

    right_h = (t->right) ? t->right->height : -1;
    left_h = (t->left) ? t->left->height : -1;
    t->height = std::max(left_h, right_h) + 1;
}

template <class K, class V>
void AVLTree<K, V>::rotateRightLeft(Node*& t){
    functionCalls.push_back("rotateRightLeft"); // Stores the rotation name (don't remove this)
    rotateRight(t->right);
    rotateLeft(t);
}

template <class K, class V>
void AVLTree<K, V>::rebalance(Node*& subtree){
    if(!subtree){
        return;
    }

    int right_h = -1;
    int left_h = -1;

    if(subtree->right){
        rebalance(subtree->right);
        right_h = subtree->right->height;
    }
    if(subtree->left){
        rebalance(subtree->left);
        left_h = subtree->left->height;
    }

    subtree->height = std::max(left_h, right_h) + 1;
    int balance = left_h - right_h;

    if(balance >= 2){
        int right_h = (subtree->left->right) ? subtree->left->right->height : -1;
        int left_h = (subtree->left->left) ? subtree->left->left->height : -1;
        if(left_h - right_h >= 0){
            rotateRight(subtree);
        }else{
            rotateLeftRight(subtree);
        }
    }else if(balance <= -2){
        int right_h = (subtree->right->right) ? subtree->right->right->height : -1;
        int left_h = (subtree->right->left) ? subtree->right->left->height : -1;
        if(left_h - right_h <= 0){
            rotateLeft(subtree);
        }else{
            rotateRightLeft(subtree);
        }
    }else{
        return;
    }
}

template <class K, class V>
void AVLTree<K, V>::insert(const K & key, const V & value){
    insert(root, key, value);
}

template <class K, class V>
void AVLTree<K, V>::insert(Node*& subtree, const K& key, const V& value){
    Node*& to_insert = find(subtree,key);

    if(!to_insert){
        to_insert = new Node(key, value);
    }

    rebalance(root);
}

template <class K, class V>
void AVLTree<K, V>::remove(const K& key){
    std::cout << std::endl << key << std::endl;
    print();
    std::cout << std::endl;
    remove(root, key);
}

template <class K, class V>
void AVLTree<K, V>::remove(Node*& subtree, const K& key){
    Node*& to_delete = find(subtree, key);  if(!to_delete){return;}
    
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

        swap(to_delete, to_swap);
        
        Node* temp = to_swap;
        if(to_swap->right){
            to_swap = to_swap->right;
        } else{
            to_swap = to_swap->left;
        }
        delete temp;
    } else {
        Node* temp = to_delete;
        if(to_delete->right){
            to_delete = to_delete->right;
        } else{
            to_delete = to_delete->left;
        }
        delete temp;
    }

    rebalance(root);
}
