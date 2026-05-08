#ifndef SEGMENTEDDEQUE_H
#define SEGMENTEDDEQUE_H

#include "Sequence.h"
#include "DynamicArray.h"


template<typename T>
class SegmentedDeque : public Sequence<T>{
private:
    static constexpr size_t BLOCK_SIZE=256;

    struct Block{
        T data[BLOCK_SIZE];
        Block() = default;
    };

    DynamicArray<Block*> blocks_;
    size_t firstBlock_;
    size_t firstSdvig_;
    size_t lastBlock_;
    size_t lastSdvig_;
    size_t size_;
    void add_block_front();
    void add_block_back();
    void remove_block_front();
    void remove_block_back();

public:
    SegmentedDeque();
    SegmentedDeque(T* array,size_t size);
    SegmentedDeque(size_t size, T defaultValue);
    SegmentedDeque(const SegmentedDeque<T>& other);
    SegmentedDeque& operator=(const SegmentedDeque<T>& other);
    SegmentedDeque(SegmentedDeque<T>&& other) noexcept;
    SegmentedDeque& operator=(SegmentedDeque<T>&& other) noexcept;
    ~SegmentedDeque();
    int GetLength() const override;
    int GetBlockCount() const { return blocks_.GetSize(); }

    T Get(int index) const override;
    void Set(int index, const T &value) override;

    void Append(const T &item) override;
    void Prepend(const T &item) override;
    void InsertAt(const T &item, int index) override;
    void RemoveAt(int index) override;

    T GetFirst() const override;
    T GetLast() const override;

    bool operator<(const SegmentedDeque<T>& other) const;
    bool operator==(const SegmentedDeque<T>& other) const;
    bool operator!=(const SegmentedDeque<T>& other) const;
    bool operator<=(const SegmentedDeque<T>& other) const;
    bool operator>(const SegmentedDeque<T>& other) const;
    bool operator>=(const SegmentedDeque<T>& other) const;


    Sequence<T> *GetSubsequence(int startIndex, int endIndex) const override;
    T &operator[](int index) override;
    const T &operator[](int index) const override;
    Sequence<T> *Map(std::function<T(const T &)> function) const override;
    T Reduce(std::function<T(const T &, const T &)> function, const T &initial) const override;
    Sequence<T> *Where(std::function<bool(const T &)> predicate) const override;
    Sequence<T> *Concat(Sequence<T> *other) const override;
    void Slice(int start, int count, Sequence<T> *insertSequence = nullptr) override;
    void Sort() override;
    int FindSubsequence(const Sequence<T>& pattern) const override;
    void Merge(const Sequence<T>& other)  override;

    class Iterator;
    using iterator = Iterator;
    using const_iterator = Iterator;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
};

template<typename T>
void SegmentedDeque<T>::add_block_front(){
    Block* newBlock = new Block();
    blocks_.insert(0,newBlock);

    firstBlock_++;
    lastBlock_++;
}

template <typename T>
void SegmentedDeque<T>::add_block_back(){
    Block* newBlock = new Block();
    blocks_.push_back(newBlock);
}

template<typename T>
void SegmentedDeque<T>::remove_block_front(){
    if (blocks_.GetSize() == 0 ){
        return;
    }
    delete blocks_.Get(0);
    blocks_.erase(0);
    if (firstBlock_ >0) firstBlock_--;
    if (lastBlock_>0) lastBlock_--;
}

template<typename T>
void SegmentedDeque<T>::remove_block_back(){
    if (blocks_.GetSize()==0){
        return;
    }
    delete blocks_.Get(blocks_.GetSize()-1);
    blocks_.erase(blocks_.GetSize()-1);
}

template<typename T>
SegmentedDeque<T>::SegmentedDeque(): blocks_(), firstBlock_(0), firstSdvig_(BLOCK_SIZE/2), lastBlock_(0), lastSdvig_(firstSdvig_-1), size_(0){
    Block* block = new Block();
    blocks_.push_back(block);
}

template<typename T>
SegmentedDeque<T>::SegmentedDeque(T* array, size_t size): SegmentedDeque(){
    for (size_t i=0;i<size;i++){
        Append(array[i]);
    }
}

template<typename T>
SegmentedDeque<T>::SegmentedDeque(size_t size, T defaultValue): SegmentedDeque(){
    for (size_t i=0;i<size;i++){
        Append(defaultValue);
    }
}

template<typename T>
SegmentedDeque<T>::SegmentedDeque(const SegmentedDeque<T>& other)
    : blocks_()
    , firstBlock_(other.firstBlock_)
    , firstSdvig_(other.firstSdvig_)
    , lastBlock_(other.lastBlock_)
    , lastSdvig_(other.lastSdvig_)
    , size_(other.size_)
{

    for (size_t i = 0; i < other.blocks_.GetSize(); ++i) {
        Block* newBlock = new Block();
        *newBlock = *other.blocks_.Get(i);
        blocks_.push_back(newBlock);
    }
}

template<typename T>
SegmentedDeque<T>& SegmentedDeque<T>::operator=(const SegmentedDeque<T>& other) {
    if (this != &other) {

        for (size_t i = 0; i < blocks_.GetSize(); ++i)
            delete blocks_.Get(i);
        blocks_.clear();


        firstBlock_ = other.firstBlock_;
        firstSdvig_ = other.firstSdvig_;
        lastBlock_ = other.lastBlock_;
        lastSdvig_ = other.lastSdvig_;
        size_ = other.size_;

        for (size_t i = 0; i < other.blocks_.GetSize(); ++i) {
            Block* newBlock = new Block();
            *newBlock = *other.blocks_.Get(i);
            blocks_.push_back(newBlock);
        }
    }
    return *this;
}

template<typename T>
SegmentedDeque<T>::SegmentedDeque(SegmentedDeque<T>&& other) noexcept
    : blocks_(std::move(other.blocks_))
    , firstBlock_(other.firstBlock_)
    , firstSdvig_(other.firstSdvig_)
    , lastBlock_(other.lastBlock_)
    , lastSdvig_(other.lastSdvig_)
    , size_(other.size_)
{
    other.firstBlock_ = other.lastBlock_ = 0;
    other.firstSdvig_ = BLOCK_SIZE / 2;
    other.lastSdvig_ = other.firstSdvig_ - 1;
    other.size_ = 0;

}

template<typename T>
SegmentedDeque<T>& SegmentedDeque<T>::operator=(SegmentedDeque<T>&& other) noexcept{
    if (this!=&other){
        for (size_t i=0; i<blocks_.GetSize();++i){
            delete blocks_.Get(i);
        }
        blocks_ = std::move(other.blocks_);
        firstBlock_ = other.firstBlock_;
        firstSdvig_ = other.firstSdvig_;
        lastBlock_ = other.lastBlock_;
        lastSdvig_ = other.lastSdvig_;
        size_ = other.size_;

        other.firstBlock_ = other.lastBlock_ = 0;
        other.firstSdvig_ = BLOCK_SIZE/2;
        other.lastSdvig_=other.firstSdvig_ - 1;
        other.size_=0;
    }
    return *this;
}

template<typename T>
SegmentedDeque<T>::~SegmentedDeque(){
    for (size_t i=0;i<blocks_.GetSize();++i){
        delete blocks_.Get(i);
    }
}

template<typename T>
int SegmentedDeque<T>::GetLength() const{
    return static_cast<int>(size_);
}

template<typename T>
T SegmentedDeque<T>::Get(int index) const{
    if (index < 0 || index >= static_cast<int>(size_))
        throw IndexOutOFBoundsException("Index out of range");

    size_t idx = static_cast<size_t>(index);
    size_t blockIdx = firstBlock_;
    size_t offset = firstSdvig_;


    while (idx >= BLOCK_SIZE - offset) {
        idx -= (BLOCK_SIZE - offset);
        blockIdx++;
        offset = 0;
    }
    offset += idx;
    return blocks_.Get(blockIdx)->data[offset];
}

template<typename T>
void SegmentedDeque<T>::Set(int index, const T& value) {
    if (index < 0 || index >= static_cast<int>(size_))
        throw IndexOutOFBoundsException("Index out of range");

    size_t idx = static_cast<size_t>(index);
    size_t blockIdx = firstBlock_;
    size_t offset = firstSdvig_;

    while (idx >= BLOCK_SIZE - offset) {
        idx -= (BLOCK_SIZE - offset);
        blockIdx++;
        offset = 0;
    }
    offset += idx;
    blocks_.Get(blockIdx)->data[offset] = value;
}

template<typename T>
void SegmentedDeque<T>::Append(const T& item) {

    if (lastSdvig_ == BLOCK_SIZE - 1) {

        Block* newBlock = new Block();
        blocks_.push_back(newBlock);
        lastBlock_ = blocks_.GetSize() - 1;
        lastSdvig_ = 0;
    } else {
        lastSdvig_++;
    }
    blocks_.Get(lastBlock_)->data[lastSdvig_] = item;
    size_++;
}

template<typename T>
void SegmentedDeque<T>::Prepend(const T& item) {
    if (firstSdvig_ == 0) {

        Block* newBlock = new Block();
        blocks_.insert(0, newBlock);
        firstBlock_ = 0;

        lastBlock_++;
        firstSdvig_ = BLOCK_SIZE - 1;
    } else {
        firstSdvig_--;
    }
    blocks_.Get(firstBlock_)->data[firstSdvig_] = item;
    size_++;
}

template<typename T>
void SegmentedDeque<T>::InsertAt(const T& item, int index) {
    if (index < 0 || index > static_cast<int>(size_))
        throw IndexOutOFBoundsException("Index out of range");

    if (index == 0) {
        Prepend(item);
        return;
    }
    if (index == static_cast<int>(size_)) {
        Append(item);
        return;
    }

    SegmentedDeque<T> temp;
    for (int i = 0; i < index; ++i)
        temp.Append(Get(i));
    temp.Append(item);
    for (int i = index; i < GetLength(); ++i)
        temp.Append(Get(i));
    *this = std::move(temp);
}

template<typename T>
void SegmentedDeque<T>::RemoveAt(int index) {
    if (index < 0 || index >= static_cast<int>(size_))
        throw IndexOutOFBoundsException("Index out of range");

    SegmentedDeque<T> temp;
    for (int i = 0; i < index; ++i)
        temp.Append(Get(i));
    for (int i = index + 1; i < GetLength(); ++i)
        temp.Append(Get(i));
    *this = std::move(temp);
}

template<typename T>
T SegmentedDeque<T>::GetFirst() const {
    if (size_ == 0) throw SizeException("Empty deque");
    return blocks_.Get(firstBlock_)->data[firstSdvig_];
}

template<typename T>
T SegmentedDeque<T>::GetLast() const {
    if (size_ == 0) throw SizeException("Empty deque");
    return blocks_.Get(lastBlock_)->data[lastSdvig_];
}

template<typename T>
Sequence<T>* SegmentedDeque<T>::GetSubsequence(int startIndex, int endIndex) const {
    if (startIndex < 0 || endIndex >= GetLength() || startIndex > endIndex)
        throw IndexOutOFBoundsException("Invalid indices");

    SegmentedDeque<T>* sub = new SegmentedDeque<T>();
    for (int i = startIndex; i <= endIndex; ++i)
        sub->Append(Get(i));
    return sub;
}

template<typename T>
T& SegmentedDeque<T>::operator[](int index) {

    static T dummy;
    if (index < 0 || index >= static_cast<int>(size_))
        throw IndexOutOFBoundsException("Index out of range");

    size_t idx = index;
    size_t blockIdx = firstBlock_;
    size_t offset = firstSdvig_;
    while (idx >= BLOCK_SIZE - offset) {
        idx -= (BLOCK_SIZE - offset);
        blockIdx++;
        offset = 0;
    }
    offset += idx;
    return blocks_.Get(blockIdx)->data[offset];
}

template<typename T>
const T& SegmentedDeque<T>::operator[](int index) const {
    return const_cast<SegmentedDeque<T>*>(this)->operator[](index);
}


template<typename T>
Sequence<T>* SegmentedDeque<T>::Map(std::function<T(const T&)> function) const {
    SegmentedDeque<T>* result = new SegmentedDeque<T>();
    for (int i = 0; i < GetLength(); ++i)
        result->Append(function(Get(i)));
    return result;
}

template<typename T>
T SegmentedDeque<T>::Reduce(std::function<T(const T&, const T&)> function, const T& initial) const {
    T result = initial;
    for (int i = 0; i < GetLength(); ++i)
        result = function(result, Get(i));
    return result;
}

template<typename T>
Sequence<T>* SegmentedDeque<T>::Where(std::function<bool(const T&)> predicate) const {
    SegmentedDeque<T>* result = new SegmentedDeque<T>();
    for (int i = 0; i < GetLength(); ++i)
        if (predicate(Get(i)))
            result->Append(Get(i));
    return result;
}

template<typename T>
Sequence<T>* SegmentedDeque<T>::Concat(Sequence<T>* other) const {
    SegmentedDeque<T>* result = new SegmentedDeque<T>();
    for (int i = 0; i < GetLength(); ++i)
        result->Append(Get(i));
    for (int i = 0; i < other->GetLength(); ++i)
        result->Append(other->Get(i));
    return result;
}

template<typename T>
void SegmentedDeque<T>::Slice(int start, int count, Sequence<T>* insertSequence) {
    int len = GetLength();
    if (start < 0) start = len + start;
    if (start < 0 || start >= len)
        throw IndexOutOFBoundsException("Start index out of range");
    if (count < 0 || start + count > len)
        throw IndexOutOFBoundsException("Invalid count");

    SegmentedDeque<T> temp;
    for (int i = 0; i < start; ++i)
        temp.Append(Get(i));
    if (insertSequence != nullptr) {
        for (int i = 0; i < insertSequence->GetLength(); ++i)
            temp.Append(insertSequence->Get(i));
    }
    for (int i = start + count; i < len; ++i)
        temp.Append(Get(i));
    *this = std::move(temp);
}



template<typename T>
void SegmentedDeque<T>::Sort() {
    if (GetLength() <= 1) return;
    std::vector<T> temp;
    temp.reserve(GetLength());
    for (int i = 0; i < GetLength(); ++i)
        temp.push_back(Get(i));
    std::sort(temp.begin(), temp.end());
    for (int i = 0; i < GetLength(); ++i)
        Set(i, temp[i]);
}

template<typename T>
int SegmentedDeque<T>::FindSubsequence(const Sequence<T>& pattern) const {
    int n = GetLength();
    int m = pattern.GetLength();
    if (m == 0) return 0;
    if (m > n) return -1;

    for (int i = 0; i <= n - m; ++i) {
        bool found = true;
        for (int j = 0; j < m; ++j) {
            if (Get(i + j) != pattern.Get(j)) {
                found = false;
                break;
            }
        }
        if (found) return i;
    }
    return -1;
}

template<typename T>
void SegmentedDeque<T>::Merge(const Sequence<T>& other) {
    SegmentedDeque<T> result;
    int i = 0, j = 0;
    int lenThis = GetLength();
    int lenOther = other.GetLength();

    while (i < lenThis && j < lenOther) {
        if (Get(i) <= other.Get(j))
            result.Append(Get(i++));
        else
            result.Append(other.Get(j++));
    }
    while (i < lenThis)
        result.Append(Get(i++));
    while (j < lenOther)
        result.Append(other.Get(j++));

    *this = std::move(result);
}

template<typename T>
bool SegmentedDeque<T>::operator==(const SegmentedDeque<T>& other) const {
    if (size_ != other.size_) return false;
    for (size_t i = 0; i < size_; ++i)
        if ((*this)[i] != other[i]) return false;
    return true;
}

template<typename T>
bool SegmentedDeque<T>::operator!=(const SegmentedDeque<T>& other) const {
    return !(*this == other);
}

template<typename T>
bool SegmentedDeque<T>::operator<=(const SegmentedDeque<T>& other) const {
    return (*this < other) || (*this == other);
}

template<typename T>
bool SegmentedDeque<T>::operator>(const SegmentedDeque<T>& other) const {
    return other < *this;
}

template<typename T>
bool SegmentedDeque<T>::operator>=(const SegmentedDeque<T>& other) const {
    return !(*this < other);
}

template<typename T>
class SegmentedDeque<T>::Iterator {
private:
    const SegmentedDeque<T>* deque_;
    int index_;

public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    Iterator(const SegmentedDeque<T>* deque = nullptr, int index = 0)
        : deque_(deque), index_(index) {}

    reference operator*() const {
        return (*deque_)[index_];
    }

    pointer operator->() const {
        return &(operator*());
    }

    Iterator& operator++() {
        ++index_;
        return *this;
    }

    Iterator operator++(int) {
        Iterator tmp = *this;
        ++(*this);
        return tmp;
    }

    Iterator& operator--() {
        --index_;
        return *this;
    }

    Iterator operator--(int) {
        Iterator tmp = *this;
        --(*this);
        return tmp;
    }

    Iterator& operator+=(difference_type n) {
        index_ += n;
        return *this;
    }

    Iterator& operator-=(difference_type n) {
        index_ -= n;
        return *this;
    }

    Iterator operator+(difference_type n) const {
        Iterator res = *this;
        res += n;
        return res;
    }

    Iterator operator-(difference_type n) const {
        Iterator res = *this;
        res -= n;
        return res;
    }

    difference_type operator-(const Iterator& other) const {
        return index_ - other.index_;
    }

    reference operator[](difference_type n) const {
        return *(*this + n);
    }

    bool operator==(const Iterator& other) const {
        return deque_ == other.deque_ && index_ == other.index_;
    }

    bool operator!=(const Iterator& other) const {
        return !(*this == other);
    }

    bool operator<(const Iterator& other) const {
        return index_ < other.index_;
    }

    bool operator>(const Iterator& other) const {
        return index_ > other.index_;
    }

    bool operator<=(const Iterator& other) const {
        return index_ <= other.index_;
    }

    bool operator>=(const Iterator& other) const {
        return index_ >= other.index_;
    }
};


template<typename T>
typename SegmentedDeque<T>::Iterator operator+(typename SegmentedDeque<T>::Iterator::difference_type n,
                                               const typename SegmentedDeque<T>::Iterator& it) {
    return it + n;
}

template<typename T>
typename SegmentedDeque<T>::iterator SegmentedDeque<T>::begin() {
    return iterator(this, 0);
}

template<typename T>
typename SegmentedDeque<T>::iterator SegmentedDeque<T>::end() {
    return iterator(this, GetLength());
}

template<typename T>
typename SegmentedDeque<T>::const_iterator SegmentedDeque<T>::begin() const {
    return const_iterator(this, 0);
}

template<typename T>
typename SegmentedDeque<T>::const_iterator SegmentedDeque<T>::end() const {
    return const_iterator(this, GetLength());
}

template<typename T>
bool SegmentedDeque<T>::operator<(const SegmentedDeque<T>& other) const {
    int n = GetLength();
    int m = other.GetLength();
    int minLen = std::min(n, m);
    for (int i = 0; i < minLen; ++i) {
        if ((*this)[i] < other[i]) return true;
        if (other[i] < (*this)[i]) return false;
    }
    return n < m;
}


#endif // SEGMENTEDDEQUE_H
