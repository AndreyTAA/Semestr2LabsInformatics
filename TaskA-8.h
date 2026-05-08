#ifndef TASKA_8_H
#define TASKA_8_H

#include "Sequence.h"
#include "SegmentedDeque.h"
#include "ArraySequence.h"
#include <algorithm>
#include <map>
#include <random>
#include <stdexcept>
#include <utility>

template <typename T>
class Statistics {
private:

    ArraySequence<SegmentedDeque<T>> sequences_;

    mutable std::mt19937 rng;

public:

    Statistics(const Sequence<T>& items, size_t n, size_t len);


    Statistics(const Sequence<T>& seq) { sequences_.Append(seq); }


    ArraySequence<std::pair<T, size_t>> getElementsWithMaxRepeats() const;


    ArraySequence< ArraySequence< SegmentedDeque<T> > > getSubsequencesWithProperFrequency(size_t subseqLen) const;

    const ArraySequence<SegmentedDeque<T>>& getSequences() const { return sequences_; }

private:

    static std::pair<T, size_t> maxRepeatsInSequence(const Sequence<T>& seq);
    static ArraySequence<SegmentedDeque<T>> findSubseqsByFreq(const Sequence<T>& seq, size_t subseqLen);
};



template<typename T>
Statistics<T>::Statistics(const Sequence<T>& items, size_t n, size_t len)
    : rng(std::random_device{}())
{
    if (n == 0 || len == 0) return;

    std::vector<T> values;
    for (int i = 0; i < items.GetLength(); ++i)
        values.push_back(items.Get(i));
    if (values.empty())
        throw std::invalid_argument("Множество элементов пусто");

    std::uniform_int_distribution<size_t> dist(0, values.size() - 1);

    for (size_t k = 0; k < n; ++k) {
        SegmentedDeque<T> seq;
        for (size_t i = 0; i < len; ++i) {
            seq.Append(values[dist(rng)]);
        }
        sequences_.Append(seq);
    }
}

template<typename T>
std::pair<T, size_t> Statistics<T>::maxRepeatsInSequence(const Sequence<T>& seq) {
    if (seq.GetLength() == 0)
        return std::make_pair(T(), 0);

    size_t maxCount = 1;
    size_t curCount = 1;
    T bestElem = seq.Get(0);

    for (int i = 1; i < seq.GetLength(); ++i) {
        if (seq.Get(i) == seq.Get(i-1)) {
            ++curCount;
        } else {
            if (curCount > maxCount) {
                maxCount = curCount;
                bestElem = seq.Get(i-1);
            }
            curCount = 1;
        }
    }
    if (curCount > maxCount) {
        maxCount = curCount;
        bestElem = seq.Get(seq.GetLength()-1);
    }
    return std::make_pair(bestElem, maxCount);
}

template<typename T>
ArraySequence<std::pair<T, size_t>> Statistics<T>::getElementsWithMaxRepeats() const {
    ArraySequence<std::pair<T, size_t>> result;
    for (int i = 0; i < sequences_.GetLength(); ++i) {
        result.Append(maxRepeatsInSequence(sequences_.Get(i)));
    }
    return result;
}

template<typename T>
ArraySequence<SegmentedDeque<T>> Statistics<T>::findSubseqsByFreq(const Sequence<T>& seq, size_t subseqLen) {
    int n = seq.GetLength();
    if (subseqLen == 0 || subseqLen > static_cast<size_t>(n))
        return ArraySequence<SegmentedDeque<T>>();

    size_t totalWindows = n - subseqLen + 1;
    std::map<SegmentedDeque<T>, int> counter;


    SegmentedDeque<T> window;
    for (size_t i = 0; i < subseqLen; ++i)
        window.Append(seq.Get(i));
    counter[window]++;


    for (size_t i = subseqLen; i < static_cast<size_t>(n); ++i) {
        window.RemoveAt(0);
        window.Append(seq.Get(i));
        counter[window]++;
    }


    std::vector<SegmentedDeque<T>> candidates;
    std::vector<double> freqList;
    for (const auto& kv : counter) {
        if (kv.second >= 2) {
            double freq = static_cast<double>(kv.second) / totalWindows;
            candidates.push_back(kv.first);
            freqList.push_back(freq);
        }
    }

    if (candidates.empty())
        return ArraySequence<SegmentedDeque<T>>();


    double sum = 0.0;
    for (double f : freqList) sum += f;
    double avgFreq = sum / freqList.size();


    ArraySequence<SegmentedDeque<T>> result;
    for (size_t i = 0; i < candidates.size(); ++i) {
        if (freqList[i] >= avgFreq * 0.85 && freqList[i] <= avgFreq * 1.15) {
            result.Append(candidates[i]);
        }
    }
    return result;
}

template<typename T>
ArraySequence< ArraySequence< SegmentedDeque<T> > > Statistics<T>::getSubsequencesWithProperFrequency(size_t subseqLen) const {
    ArraySequence< ArraySequence<SegmentedDeque<T>> > result;
    for (int i = 0; i < sequences_.GetLength(); ++i) {
        result.Append(findSubseqsByFreq(sequences_.Get(i), subseqLen));
    }
    return result;
}

#endif // TASKA_8_H
