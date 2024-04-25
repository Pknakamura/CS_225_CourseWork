/**
 * @file kdtree.cpp
 * Implementation of KDTree class.
 */

#include <utility>
#include <algorithm>
#include <deque>
#include <cmath>

using namespace std;

template <int Dim>
bool smallerDimVal(const Point<Dim>& first, 
                   const Point<Dim>& second, int curDim)
{
    if(first[curDim] < second[curDim]){
      return true;
    } else if (first[curDim] == second[curDim]){
      return first < second;
    }
    return false;
}

template <int Dim>
bool shouldReplace(const Point<Dim>& target,
                   const Point<Dim>& currentBest,
                   const Point<Dim>& potential){
    int best = 0;
    for(int i = 0; i < Dim; i++){
      best += (target[i] - currentBest[i])*(target[i] - currentBest[i]);
    }
    int pot = 0;
    for(int i = 0; i < Dim; i++){
      pot += (target[i] - potential[i])*(target[i] - potential[i]);
    }

    if(pot < best){
      return true;
    } else if (pot == best){
      return potential < currentBest;
    }
    return false;
}

template <int Dim>
KDTree<Dim>::KDTree(const vector<Point<Dim>>& newPoints){
  if(newPoints.size() <= 0){
    root = new KDTreeNode();
    size = 0;
    return;
  }

  vector<Point<Dim>> copy = newPoints;

  int d = 0;
  int mid = floor((copy.size()-1)/2);
  auto cmp = [d](Point<Dim> lhs, Point<Dim> rhs){return smallerDimVal(lhs,rhs,d);};

  select(std::begin(copy), std::end(copy), std::begin(copy) + mid, cmp);
  
  root = new KDTreeNode(*(std::begin(copy) + mid));
  root->left = addpoint_recursive(std::begin(copy), std::begin(copy) + mid, (d+1)%Dim);
  root->right = addpoint_recursive(std::begin(copy) + mid + 1, std::end(copy),(d+1)%Dim);
  size = newPoints.size();
}

template <int Dim>
typename KDTree<Dim>::KDTreeNode * KDTree<Dim>::addpoint_recursive(typename vector<Point<Dim>>::iterator begin,
                                                                   typename vector<Point<Dim>>::iterator end,
                                                                   int d)
{
  if(end - begin <= 0){
    return nullptr;
  }

  int mid = floor((end - begin -1)/2);
  auto cmp = [d](Point<Dim> lhs, Point<Dim> rhs){return smallerDimVal(lhs,rhs,d);};

  select(begin, end, begin + mid, cmp);
  
  KDTreeNode* subroot = new KDTreeNode(*(begin + mid));
  subroot->left = addpoint_recursive(begin, begin + mid, (d+1)%Dim);
  subroot->right = addpoint_recursive(begin + mid + 1, end,(d+1)%Dim);
  return subroot;
}


template <int Dim>
KDTree<Dim>::KDTree(const KDTree<Dim>& other):size(other.size) {
  root = copy_recursive(other.root);
}

template <int Dim>
typename KDTree<Dim>::KDTreeNode* KDTree<Dim>::copy_recursive(KDTreeNode * subhead){
  if(!subhead){
    return nullptr;
  }

  KDTreeNode* to_return = new KDTreeNode(subhead->point);
  to_return->left = copy_recursive(subhead->left);
  to_return->right =  copy_recursive(subhead->right);
  return to_return;
}

template <int Dim>
const KDTree<Dim>& KDTree<Dim>::operator=(const KDTree<Dim>& rhs) {
  if(this != &rhs){
    deleter(root);

    size = rhs.size;
    root = copy_recursive(rhs.root);
  }
  return *this;
}

template <int Dim>
KDTree<Dim>::~KDTree() {
  deleter(root);
}

template <int Dim>
void KDTree<Dim>::deleter(KDTreeNode * subhead) {
  if(!subhead){
    return;
  }
  
  deleter(subhead->left);
  deleter(subhead->right);

  delete subhead;
}

template <int Dim>
Point<Dim> KDTree<Dim>::findNearestNeighbor(const Point<Dim>& query) const{
    return findNearestNeighbor_helper(query, root, 0);
}

template <int Dim>
Point<Dim> KDTree<Dim>::findNearestNeighbor_helper(const Point<Dim>& query, KDTreeNode * subhead, int d) const{
  Point<Dim> best;
 
  if(smallerDimVal(query, subhead->point, d)){
    if(subhead->left){
      best = findNearestNeighbor_helper(query,subhead->left,(d+1)%Dim);

      if(shouldReplace(query,best,subhead->point)){
        best = subhead->point;
      }

      if(subhead->right){
        int best_dist = 0;
        for(int i = 0; i < Dim; i++){
          best_dist += (query[i] - best[i])*(query[i] - best[i]);
        }
        best_dist = sqrt(best_dist);
        
        if(abs(subhead->point[d] - query[d]) <= best_dist){
          Point<Dim> comp = findNearestNeighbor_helper(query,subhead->right,(d+1)%Dim);
          if(shouldReplace(query,best,comp)){
            best = comp;
          }
        }
      }
    } else {
      best = subhead->point;
    }
  }else{
    if(subhead->right){
      best = findNearestNeighbor_helper(query,subhead->right,(d+1)%Dim);

      if(shouldReplace(query,best,subhead->point)){
        best = subhead->point;
      }

      if(subhead->left){
        int best_dist = 0;
        for(int i = 0; i < Dim; i++){
          best_dist += (query[i] - best[i])*(query[i] - best[i]);
        }
        best_dist = sqrt(best_dist);

        if(abs(subhead->point[d] - query[d]) <= best_dist){
          Point<Dim> comp = findNearestNeighbor_helper(query,subhead->left,(d+1)%Dim);
          if(shouldReplace(query,best,comp)){
            best = comp;
          }
        }
      }
    } else {
      best = subhead->point;
    }
  }
  return best;
}

template <typename RandIter, typename Comparator>
void select(RandIter start, RandIter end, RandIter k, Comparator cmp){
  if(start == end){
    return;
  }
  
  auto pivot = *(--end);
  RandIter store = start;

  for(RandIter cur = start; cur < end; cur++){
    if(cmp(*cur,pivot)){
      auto temp = *cur;
      *cur = *store;
      *store = temp;
      store++;
    }
  }
  auto temp = *store;
  *store = *end;
  *end = temp;

  if(k == store){
    return;
  }
  if(store < k){
    select(++store, ++end, k, cmp);
  }else{
    select(start, store, k, cmp);
  }
}

