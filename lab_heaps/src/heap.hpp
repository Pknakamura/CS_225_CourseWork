
/**
 * @file heap.cpp
 * Implementation of a heap class.
 */
#include <cstddef>

template <class T, class Compare>
class heap;

template <class T, class Compare>
size_t heap<T, Compare>::root() const
{
    return 0;
}

template <class T, class Compare>
size_t heap<T, Compare>::leftChild(size_t currentIdx) const
{
    return (currentIdx+1) * 2 - 1;
}

template <class T, class Compare>
size_t heap<T, Compare>::rightChild(size_t currentIdx) const
{
    return (currentIdx+1) * 2;
}

template <class T, class Compare>
size_t heap<T, Compare>::parent(size_t currentIdx) const
{
    // @TODO Update to return the index of the parent.
    return (currentIdx - 1) / 2;
}

template <class T, class Compare>
bool heap<T, Compare>::hasAChild(size_t currentIdx) const
{
    // @TODO Update to return whether the given node has a child
    return leftChild(currentIdx) < _elems.size();
}

template <class T, class Compare>
size_t heap<T, Compare>::maxPriorityChild(size_t currentIdx) const
{   
    if(rightChild(currentIdx) >= _elems.size()){
        return leftChild(currentIdx);
    }
    if(higherPriority(_elems[leftChild(currentIdx)],_elems[rightChild(currentIdx)])){
        return leftChild(currentIdx);
    }

    return rightChild(currentIdx);
}

template <class T, class Compare>
void heap<T, Compare>::heapifyDown(size_t currentIdx)
{
    if(hasAChild(currentIdx)){
        size_t to_swap = maxPriorityChild(currentIdx);
        if(higherPriority(_elems[to_swap], _elems[currentIdx])) {
            std::swap(_elems[to_swap], _elems[currentIdx]);
            heapifyDown(to_swap);
        }
    }
}

template <class T, class Compare>
void heap<T, Compare>::heapifyUp(size_t currentIdx)
{
    if (currentIdx == root())
        return;
    size_t parentIdx = parent(currentIdx);
    if (higherPriority(_elems[currentIdx], _elems[parentIdx])) {
        std::swap(_elems[currentIdx], _elems[parentIdx]);
        heapifyUp(parentIdx);
    }
}

template <class T, class Compare>
heap<T, Compare>::heap():_elems(std::vector<T>()){
}

template <class T, class Compare>
heap<T, Compare>::heap(const std::vector<T>& elems):_elems(elems){
    if(_elems.size() <= 1){
        return;
    }
    for(size_t i = parent(_elems.size() - 1); i > root(); i--){
        heapifyDown(i);
    }
    heapifyDown(root());
}

template <class T, class Compare>
T heap<T, Compare>::pop()
{
    T to_return = _elems[root()];

    std::swap(_elems[root()], _elems[_elems.size() - 1]);
    _elems.pop_back();

    heapifyDown(root());

    return to_return;
}

template <class T, class Compare>
T heap<T, Compare>::peek() const
{
    return _elems[root()];
}

template <class T, class Compare>
void heap<T, Compare>::push(const T& elem)
{
    _elems.push_back(elem);
    heapifyUp(_elems.size() - 1);
}

template <class T, class Compare>
void heap<T, Compare>::updateElem(const size_t & idx, const T& elem){
    if(higherPriority(elem,_elems[idx])){
        _elems[idx] = elem;
        heapifyUp(idx);
    } else {
        _elems[idx] = elem;
        heapifyDown(idx);
    }
}

template <class T, class Compare>
bool heap<T, Compare>::empty() const
{
    return _elems.size() <= 0;
}

template <class T, class Compare>
void heap<T, Compare>::getElems(std::vector<T> & heaped) const
{
    for (size_t i = root(); i < _elems.size(); i++) {
        heaped.push_back(_elems[i]);
    }
}
