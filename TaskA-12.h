#ifndef TASKA_12_H
#define TASKA_12_H

#include <cctype>
#include <string>
#include "SegmentedDeque.h"
#include "ArraySequence.h"
#include "iostream"

inline bool isWordChar(char c) {
    return !std::isspace(static_cast<unsigned char>(c)) &&
           !std::ispunct(static_cast<unsigned char>(c)) &&
           !std::iscntrl(static_cast<unsigned char>(c));
}

struct WordAnalitics{
    std::string word_;
    ArraySequence<int> positions_;

    WordAnalitics()=default;
    WordAnalitics(const std::string& word, int pos): word_(word){
        positions_.Append(pos);
    }
    bool operator==(const WordAnalitics& other) const {
        return word_ == other.word_;
    }
    bool operator!=(const WordAnalitics& other) const {
        return !(*this == other);
    }
    bool operator<(const WordAnalitics& other) const {
        return word_ < other.word_;
    }
    bool operator>(const WordAnalitics& other) const {
        return word_ > other.word_;
    }
    bool operator<=(const WordAnalitics& other) const{
        return !(*this > other);
    }
    bool operator>=(const WordAnalitics& other) const{
        return !(*this<other);
    }

};

class WordAndIndexes{
private:
    SegmentedDeque<WordAnalitics> statistics_;
    SegmentedDeque<std::string> forbidenWords_;

    std::string toLower(const std::string& s)const;
    int findWord(const std::string& word) const;

public:
    WordAndIndexes()=default;
    ~WordAndIndexes() = default;
    WordAndIndexes(const Sequence<std::string>& stopWords);

    void addStopWord(const std::string& word);
    void removeStopWord(const std::string& word);
    void buildIndex(const std::string& text);
    const SegmentedDeque<WordAnalitics>& getEntries() const;
    void print() const;

};

inline std::string WordAndIndexes::toLower(const std::string& s) const{
    std::string res;
    for (char c: s){
        res+=std::tolower(static_cast<unsigned char>(c));
    }
    return res;
}

inline int WordAndIndexes::findWord(const std::string& word) const{
    for (int i=0;i<statistics_.GetLength();i++){
        if (statistics_.Get(i).word_==word){
            return i;
        }
    }
    return -1;
}


inline WordAndIndexes::WordAndIndexes(const Sequence<std::string>& stopWords){
    for (int i=0;i<stopWords.GetLength();i++){
        forbidenWords_.Append(stopWords[i]);
    }
}

inline void WordAndIndexes::addStopWord(const std::string& word){
    forbidenWords_.Append(toLower(word));
}

inline void WordAndIndexes::removeStopWord(const std::string& word){
    std::string lowWord = toLower(word);
    for (int i=0;i<forbidenWords_.GetLength();i++){
        if (forbidenWords_.Get(i)==lowWord){
            forbidenWords_.RemoveAt(i);
            return;
        }
    }

}

inline void WordAndIndexes::buildIndex(const std::string& text) {
    statistics_ = SegmentedDeque<WordAnalitics>();
    std::string wordBuffer;
    int wordNumber = 0;

    for (size_t i = 0; i <= text.size(); ++i) {
        char c = (i < text.size()) ? text[i] : '\0';
        if (c != '\0' && isWordChar(c)) {

            wordBuffer += c;
        } else {

            if (!wordBuffer.empty()) {
                ++wordNumber;
                std::string lowerWord = toLower(wordBuffer);

                bool isStop = false;
                for (int j = 0; j < forbidenWords_.GetLength(); ++j) {
                    if (forbidenWords_.Get(j) == lowerWord) {
                        isStop = true;
                        break;
                    }
                }
                if (!isStop) {
                    int idx = findWord(lowerWord);
                    if (idx == -1) {

                        statistics_.Append(WordAnalitics(lowerWord, wordNumber));
                    } else {

                        WordAnalitics& entry = statistics_[idx];
                        entry.positions_.Append(wordNumber);
                    }
                }
                wordBuffer.clear();
            }
        }
    }
}

inline const SegmentedDeque<WordAnalitics>& WordAndIndexes::getEntries() const {
    return statistics_;
}

inline void WordAndIndexes::print() const{
    for (int i=0;i<statistics_.GetLength();i++){
        const WordAnalitics& entry = statistics_.Get(i);
        std::cout<< entry.word_ << " -> [";
        for (int j=0;j<entry.positions_.GetLength();j++){
            std::cout<<entry.positions_.Get(j);
            if (j<entry.positions_.GetLength()-1){
                std::cout<<", ";
            }
        }
        std::cout<< "]" <<std::endl;
    }
}


#endif // TASKA_12_H
