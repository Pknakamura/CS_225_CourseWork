/**
 * @file btree.cpp
 * Implementation of a B-tree class which can be used as a generic dictionary
 * (insert-only). Designed to take advantage of caching to be faster than
 * standard balanced binary search trees.
 */

/**
 * Finds the value associated with a given key.
 * @param key The key to look up.
 * @return The value (if found), the default V if not.
 */
template <class K, class V>
V BTree<K, V>::find(const K& key) const
{
    return root == nullptr ? V() : find(root, key);
}

/**
 * Private recursive version of the find function.
 * @param subroot A reference of a pointer to the current BTreeNode.
 * @param key The key we are looking up.
 * @return The value (if found), the default V if not.
 */
template <class K, class V>
V BTree<K, V>::find(const BTreeNode* subroot, const K& key) const
{
    if(!subroot){
        return V();
    }
    
    size_t first_larger_idx = insertion_idx(subroot->elements, key);
    if(first_larger_idx < subroot->elements.size() && (subroot->elements[first_larger_idx] == key)){
        return subroot->elements[first_larger_idx].value;
    }

    return find(subroot->children[first_larger_idx], key);
}

/**
 * Inserts a key and value into the BTree. If the key is already in the
 * tree do nothing.
 * @param key The key to insert.
 * @param value The value to insert.
 */
template <class K, class V>
void BTree<K, V>::insert(const K& key, const V& value)
{
    /* Make the root node if the tree is empty. */
    if (root == nullptr) {
        root = new BTreeNode(true, order);
    }
    insert(root, DataPair(key, value));
    /* Increase height by one by tossing up one element from the old
     * root node. */
    if (root->elements.size() >= order) {
        BTreeNode* new_root = new BTreeNode(false, order);
        new_root->children.push_back(root);
        split_child(new_root, 0);
        root = new_root;
    }
}

/**
 * Splits a child node of a BTreeNode. Called if the child became too
 * large.
 * @param parent The parent whose child we are trying to split.
 * @param child_idx The index of the child in its parent's children
 * vector.
 */
template <class K, class V>
void BTree<K, V>::split_child(BTreeNode* parent, size_t child_idx)
{
    BTreeNode* child = parent->children[child_idx];
    BTreeNode* new_left = child;
    BTreeNode* new_right = new BTreeNode(child->is_leaf, order);

    size_t mid_elem_idx = (child->elements.size() - 1) / 2;
    size_t mid_child_idx = child->children.size() / 2;

    auto child_itr = parent->children.begin() + child_idx + 1;
    auto elem_itr = parent->elements.begin() + child_idx;
    auto mid_elem_itr = child->elements.begin() + mid_elem_idx;
    auto mid_child_itr = child->children.begin() + mid_child_idx;

    if(!parent->elements.empty()){
        parent->elements.push_back(*(parent->elements.end() - 1));
        for(auto i = parent->elements.end() - 2; i > elem_itr; i--){
            *i = *(i-1);
        }
        *elem_itr = *mid_elem_itr;
    } else {
        parent->elements.push_back(*mid_elem_itr);
    }

    parent->children.push_back(*(parent->children.end() - 1));
    for(auto i = parent->children.end() - 2; i > child_itr; i--){
        *i = *(i-1);
    }
    *(child_itr) = new_right;
    
    new_right->elements.assign(mid_elem_itr + 1, child->elements.end());
    new_right->children.assign(mid_child_itr, child->children.end());
    
    new_left->elements.erase(mid_elem_itr, new_left->elements.end());
    new_left->children.erase(mid_child_itr, new_left->children.end());
}

/**
 * Private recursive version of the insert function.
 * @param subroot A reference of a pointer to the current BTreeNode.
 * @param pair The DataPair to be inserted.
 * Note: Original solution used std::lower_bound, but making the students
 * write an equivalent seemed more instructive.
 */
template <class K, class V>
void BTree<K, V>::insert(BTreeNode* subroot, const DataPair& pair)
{
    /* There are two cases to consider.
     * If the subroot is a leaf node and the key doesn't exist subroot, we
     * should simply insert the pair into subroot.
     * Otherwise (subroot is not a leaf and the key doesn't exist in subroot)
     * we need to figure out which child to insert into and call insert on it.
     * After this call returns we need to check if the child became too large
     * and thus needs to be split to maintain order.
     */

    size_t first_larger_idx = insertion_idx(subroot->elements, pair);

    if(first_larger_idx == subroot->elements.size() || !(subroot->elements[first_larger_idx] == pair)){
        if(subroot->is_leaf){
            if(!subroot->elements.empty()){
                subroot->elements.push_back(*(subroot->elements.end() - 1));
                for(size_t i = subroot->elements.size() - 2; i > first_larger_idx; i--){
                    subroot->elements[i] = subroot->elements[i-1];
                }
                subroot->elements[first_larger_idx] = pair;
            } else {
                subroot->elements.push_back(pair);
                subroot->children.push_back(nullptr);
            }
            subroot->children.push_back(nullptr);
        } else{
            insert(subroot->children[first_larger_idx], pair);
            if(subroot->children[first_larger_idx]->elements.size() >= order) {
                split_child(subroot, first_larger_idx);
            }
        }
    }
}
