#ifndef SEGMENTEDLIST_H
#define SEGMENTEDLIST_H

#include "Sequence.h"
#include "DynamicArray.h"
#include "Exceptions.h"
#include <functional>
#include <stdexcept>

template<typename T>
class SegmentedList : public Sequence<T> {
private:
    static constexpr int SEGMENT_CAPACITY = 8;

    DynamicArray<DynamicArray<T>> segments_;
    int total_size_ = 0;

    struct Position {
        int seg_idx;
        int elem_idx;
    };

    Position findPosition(int global_index) const;
    void splitIfNeeded(int seg_idx);
    void removeEmptySegment(int seg_idx);

public:
    SegmentedList();
    SegmentedList(int size, T defaultValue);
    SegmentedList(T* items, int count);
    SegmentedList(const SegmentedList<T>& other);
    ~SegmentedList() = default;

    SegmentedList<T>& operator=(const SegmentedList<T>& other);

    int GetLength() const override;
    T Get(int index) const override;
    void Set(int index, const T& item) override;
    void Append(const T& item) override;
    void Prepend(const T& item) override;
    void InsertAt(const T& item, int index) override;
    void RemoveAt(int index) override;
    T GetFirst() const override;
    T GetLast() const override;
    Sequence<T>* GetSubsequence(int startIndex, int endIndex) const override;

    T& operator[](int index) override;
    const T& operator[](int index) const override;

    Sequence<T>* Map(std::function<T(const T&)> func) const override;
    T Reduce(std::function<T(const T&, const T&)> func, const T& init) const override;
    Sequence<T>* Where(std::function<bool(const T&)> pred) const override;
    Sequence<T>* Concat(Sequence<T>* other) const override;
    void Slice(int start, int count, Sequence<T>* insertSequence = nullptr) override;

    void printSeq() const;

    class Iterator {
    private:
        const SegmentedList<T>* list_;
        int global_index_;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        Iterator(const SegmentedList<T>* list = nullptr, int idx = 0);
        reference operator*() const;
        pointer operator->() const;
        Iterator& operator++();
        Iterator operator++(int);
        Iterator& operator--();
        Iterator operator--(int);
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
    };

    using iterator = Iterator;
    using const_iterator = Iterator;

    const_iterator begin() const;
    iterator begin();
    const_iterator end() const;
    iterator end();
};



template<typename T>
SegmentedList<T>::SegmentedList() : total_size_(0) {}

template<typename T>
SegmentedList<T>::SegmentedList(int size, T defaultValue) : total_size_(0) {
    for (int i = 0; i < size; ++i) Append(defaultValue);
}

template<typename T>
SegmentedList<T>::SegmentedList(T* items, int count) : total_size_(0) {
    for (int i = 0; i < count; ++i) Append(items[i]);
}

template<typename T>
SegmentedList<T>::SegmentedList(const SegmentedList<T>& other)
    : total_size_(other.total_size_) {
    for (int i = 0; i < other.segments_.GetSize(); ++i) {
        segments_.push_back(other.segments_.Get(i));
    }
}

template<typename T>
SegmentedList<T>& SegmentedList<T>::operator=(const SegmentedList<T>& other) {
    if (this != &other) {
        segments_.clear();
        for (int i = 0; i < other.segments_.GetSize(); ++i) {
            segments_.push_back(other.segments_.Get(i));
        }
        total_size_ = other.total_size_;
    }
    return *this;
}

template<typename T>
int SegmentedList<T>::GetLength() const {
    return total_size_;
}

template<typename T>
T SegmentedList<T>::Get(int index) const {
    Position pos = findPosition(index);
    return segments_.Get(pos.seg_idx).Get(pos.elem_idx);
}

template<typename T>
void SegmentedList<T>::Set(int index, const T& item) {
    Position pos = findPosition(index);
    segments_[pos.seg_idx].Set(pos.elem_idx, item);
}

template<typename T>
void SegmentedList<T>::Append(const T& item) {
    if (segments_.GetSize() == 0 ||
        segments_.Get(segments_.GetSize() - 1).GetSize() >= SEGMENT_CAPACITY) {
        segments_.push_back(DynamicArray<T>());
    }
    int last_idx = segments_.GetSize() - 1;
    segments_[last_idx].push_back(item);
    ++total_size_;
}

template<typename T>
void SegmentedList<T>::Prepend(const T& item) {
    if (segments_.GetSize() == 0 ||
        segments_.Get(0).GetSize() >= SEGMENT_CAPACITY) {
        segments_.insert(0, DynamicArray<T>());
    }
    segments_[0].insert(0, item);
    ++total_size_;
}

template<typename T>
void SegmentedList<T>::InsertAt(const T& item, int index) {
    if (index < 0 || index > total_size_)
        throw IndexOutOFBoundsException("Index out of range");
    if (index == total_size_) {
        Append(item);
        return;
    }
    if (index == 0) {
        Prepend(item);
        return;
    }

    Position pos = findPosition(index);
    DynamicArray<T>& seg = segments_[pos.seg_idx];
    if (seg.GetSize() < SEGMENT_CAPACITY) {
        seg.insert(pos.elem_idx, item);
        ++total_size_;
    } else {
        int sz = seg.GetSize();
        int mid = sz / 2;
        DynamicArray<T> left, right;
        for (int i = 0; i < mid; ++i) left.push_back(seg.Get(i));
        for (int i = mid; i < sz; ++i) right.push_back(seg.Get(i));

        if (pos.elem_idx <= mid) {
            left.insert(pos.elem_idx, item);
            ++total_size_;
        } else {
            right.insert(pos.elem_idx - mid, item);
            ++total_size_;
        }

        segments_.Set(pos.seg_idx, std::move(left));
        segments_.insert(pos.seg_idx + 1, std::move(right));
    }
}

template<typename T>
void SegmentedList<T>::RemoveAt(int index) {
    if (index < 0 || index >= total_size_)
        throw IndexOutOFBoundsException("Index out of range");
    Position pos = findPosition(index);
    segments_[pos.seg_idx].erase(pos.elem_idx);
    --total_size_;
    removeEmptySegment(pos.seg_idx);
}

template<typename T>
T SegmentedList<T>::GetFirst() const {
    if (total_size_ == 0) throw SizeException("Empty sequence");
    return segments_.Get(0).Get(0);
}

template<typename T>
T SegmentedList<T>::GetLast() const {
    if (total_size_ == 0) throw SizeException("Empty sequence");
    int last_seg = segments_.GetSize() - 1;
    int last_elem = segments_.Get(last_seg).GetSize() - 1;
    return segments_.Get(last_seg).Get(last_elem);
}

template<typename T>
Sequence<T>* SegmentedList<T>::GetSubsequence(int startIndex, int endIndex) const {
    if (startIndex < 0 || endIndex >= total_size_ || startIndex > endIndex)
        throw IndexOutOFBoundsException("Invalid indices");
    auto* sub = new SegmentedList<T>();
    for (int i = startIndex; i <= endIndex; ++i) sub->Append(Get(i));
    return sub;
}

template<typename T>
T& SegmentedList<T>::operator[](int index) {
    Position pos = findPosition(index);
    return segments_[pos.seg_idx][pos.elem_idx];
}

template<typename T>
const T& SegmentedList<T>::operator[](int index) const {
    return const_cast<SegmentedList<T>*>(this)->operator[](index);
}

template<typename T>
Sequence<T>* SegmentedList<T>::Map(std::function<T(const T&)> func) const {
    auto* res = new SegmentedList<T>();
    for (int i = 0; i < total_size_; ++i) res->Append(func(Get(i)));
    return res;
}

template<typename T>
T SegmentedList<T>::Reduce(std::function<T(const T&, const T&)> func, const T& init) const {
    T result = init;
    for (int i = 0; i < total_size_; ++i) result = func(result, Get(i));
    return result;
}

template<typename T>
Sequence<T>* SegmentedList<T>::Where(std::function<bool(const T&)> pred) const {
    auto* res = new SegmentedList<T>();
    for (int i = 0; i < total_size_; ++i)
        if (pred(Get(i))) res->Append(Get(i));
    return res;
}

template<typename T>
Sequence<T>* SegmentedList<T>::Concat(Sequence<T>* other) const {
    auto* res = new SegmentedList<T>();
    for (int i = 0; i < total_size_; ++i) res->Append(Get(i));
    for (int i = 0; i < other->GetLength(); ++i) res->Append(other->Get(i));
    return res;
}

template<typename T>
void SegmentedList<T>::Slice(int start, int count, Sequence<T>* insertSequence) {
    int len = GetLength();
    if (start < 0) start = len + start;
    if (start < 0 || start >= len) throw IndexOutOFBoundsException("Start index out of range");
    if (count < 0 || start + count > len) throw IndexOutOFBoundsException("Invalid count");

    for (int i = 0; i < count; ++i) RemoveAt(start);
    if (insertSequence != nullptr) {
        for (int i = 0; i < insertSequence->GetLength(); ++i) {
            InsertAt(insertSequence->Get(i), start + i);
        }
    }
}

template<typename T>
void SegmentedList<T>::printSeq() const {
    std::cout << "[";
    for (int i = 0; i < total_size_; ++i) {
        std::cout << Get(i);
        if (i < total_size_ - 1) std::cout << ", ";
    }
    std::cout << "]";
}



template<typename T>
typename SegmentedList<T>::Position SegmentedList<T>::findPosition(int global_index) const {
    if (global_index < 0 || global_index >= total_size_)
        throw IndexOutOFBoundsException("Index out of range");
    int idx = global_index;
    for (int i = 0; i < segments_.GetSize(); ++i) {
        int seg_sz = segments_.Get(i).GetSize();
        if (idx < seg_sz) return {i, idx};
        idx -= seg_sz;
    }
    throw IndexOutOFBoundsException("Position not found");
}

template<typename T>
void SegmentedList<T>::splitIfNeeded(int seg_idx) {
    DynamicArray<T>& seg = segments_[seg_idx];
    if (seg.GetSize() <= 2 * SEGMENT_CAPACITY) return;
    int sz = seg.GetSize();
    int mid = sz / 2;
    DynamicArray<T> left, right;
    for (int i = 0; i < mid; ++i) left.push_back(seg.Get(i));
    for (int i = mid; i < sz; ++i) right.push_back(seg.Get(i));
    segments_.Set(seg_idx, std::move(left));
    segments_.insert(seg_idx + 1, std::move(right));
}

template<typename T>
void SegmentedList<T>::removeEmptySegment(int seg_idx) {
    if (segments_.Get(seg_idx).GetSize() == 0) {
        segments_.erase(seg_idx);
    }
}



template<typename T>
SegmentedList<T>::Iterator::Iterator(const SegmentedList<T>* list, int idx)
    : list_(list), global_index_(idx) {}

template<typename T>
typename SegmentedList<T>::Iterator::reference SegmentedList<T>::Iterator::operator*() const {
    return (*list_)[global_index_];
}

template<typename T>
typename SegmentedList<T>::Iterator::pointer SegmentedList<T>::Iterator::operator->() const {
    return &(operator*());
}

template<typename T>
typename SegmentedList<T>::Iterator& SegmentedList<T>::Iterator::operator++() {
    ++global_index_;
    return *this;
}

template<typename T>
typename SegmentedList<T>::Iterator SegmentedList<T>::Iterator::operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
}

template<typename T>
typename SegmentedList<T>::Iterator& SegmentedList<T>::Iterator::operator--() {
    --global_index_;
    return *this;
}

template<typename T>
typename SegmentedList<T>::Iterator SegmentedList<T>::Iterator::operator--(int) {
    Iterator tmp = *this;
    --(*this);
    return tmp;
}

template<typename T>
bool SegmentedList<T>::Iterator::operator==(const Iterator& other) const {
    return list_ == other.list_ && global_index_ == other.global_index_;
}

template<typename T>
bool SegmentedList<T>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

template<typename T>
typename SegmentedList<T>::const_iterator SegmentedList<T>::begin() const {
    return const_iterator(this, 0);
}

template<typename T>
typename SegmentedList<T>::iterator SegmentedList<T>::begin() {
    return iterator(this, 0);
}

template<typename T>
typename SegmentedList<T>::const_iterator SegmentedList<T>::end() const {
    return const_iterator(this, total_size_);
}

template<typename T>
typename SegmentedList<T>::iterator SegmentedList<T>::end() {
    return iterator(this, total_size_);
}

#endif // SEGMENTEDLIST_H
