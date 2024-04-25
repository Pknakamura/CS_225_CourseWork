#include "dsets.h"

void DisjointSets::addelements(int num){
    sets_.reserve(sets_.size() + num);
    for(int i = 0; i < num; i++){
        sets_.push_back(-1);
    }

}

int DisjointSets::find(int elem){
    std::vector<int> to_compress{};
    
    while(sets_[elem] >= 0){
        to_compress.push_back(elem);
        elem = sets_[elem];
    }

    for(int i : to_compress){
        sets_[i] = elem;
    }

    return elem;
}

void DisjointSets::setunion(int a, int b){
    int root_a = find(a);
    int root_b = find(b);

    if(root_a == root_b){
        return;
    }

    int size_a = -1 * sets_[root_a];
    int size_b = -1 * sets_[root_b];

    if(size_a < size_b){
        sets_[root_a] = root_b;
        sets_[root_b] = -1 * (size_a + size_b);
    } else {
        sets_[root_b] = root_a;
        sets_[root_a] = -1 * (size_a + size_b);
    }
}
    
int DisjointSets::size(int elem){
    while(sets_[elem] >= 0){
        elem = sets_[elem];
    }

    return -1 * sets_[elem];
}
