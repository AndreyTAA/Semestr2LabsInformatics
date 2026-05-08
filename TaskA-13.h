#ifndef TASKA_13_H
#define TASKA_13_H

#include <string>
#include "SegmentedDeque.h"
#include "Sequence.h"
#include "SequenceException.h"
#include "ArraySequence.h"

class Ring{
private:
    int size_;
    std::string color_;
public:
    Ring()=default;
    Ring(int size, const std::string& color);
    ~Ring()=default;

    int GetSize() const {return size_;}
    Ring& operator=(const Ring& other);
    bool operator<(const Ring& other) const;
};

Ring::Ring(int size, const std::string& color): size_(size), color_(color){}

Ring& Ring::operator=(const Ring& other){
    if (this!=&other){
        size_=other.size_;
        color_=other.color_;
    }
    return *this;
}

bool Ring::operator<(const Ring& other) const {
    return size_<other.size_;
}



class Rod{
private:
    SegmentedDeque<Ring> rod_;
public:
    Rod()=default;
    Rod(const Sequence<Ring>& rings);
    ~Rod()=default;

    size_t GetSize() const;
    void Push(const Ring& ring);
    Ring Pop();

};

Rod::Rod(const Sequence<Ring>& rings): rod_(SegmentedDeque<Ring>()){
    for (int i=0;i<rings.GetLength();i++){
        rod_.Append(rings[i]);
    }
}



size_t Rod::GetSize() const{
    return rod_.GetLength();
}
void Rod::Push(const Ring& ring){
    if (GetSize()>0 && !(ring<rod_.GetLast())){
        throw SizeException("Cannot place larger ring on smaller one");
    }
    rod_.Append(ring);
}

Ring Rod::Pop(){
    if (GetSize()==0){
        throw SizeException("Empty rod, can not remove ring");
    }
    Ring deletedRing = rod_[GetSize()-1];
    rod_.RemoveAt(GetSize()-1);
    return deletedRing;
}

class SolverHanoyTower{
private:
    Rod rodA_;
    Rod rodB_;
    Rod rodC_;
public:
    SolverHanoyTower()=default;
    SolverHanoyTower(int numberOfRings);
    ~SolverHanoyTower()=default;

    Rod& getRod(char name);
    void Solve(int n, char from, char to, char zapas);
};

SolverHanoyTower::SolverHanoyTower(int numberOfRings){
    ArraySequence<std::string> colors;
    colors.Append("красный");
    colors.Append("Синий");
    colors.Append("Зеленый");
    colors.Append("желтый");

    for (int i=numberOfRings;i>0;i--){
        rodA_.Push(Ring(i, colors[i%4]));
    }
}

void SolverHanoyTower::Solve(int n, char from, char to, char via) {
    if (n == 1) {
        Rod& fromRod = getRod(from);
        Rod& toRod = getRod(to);
        Ring ring = fromRod.Pop();
        toRod.Push(ring);
        std::cout << "Переместить кольцо " << ring.GetSize()
                  << " с " << from << " на " << to << std::endl;
    } else {
        Solve(n-1, from, via, to);
        Solve(1, from, to, via);
        Solve(n-1, via, to, from);
    }
}


Rod& SolverHanoyTower::getRod(char name) {
    if (name == 'A') return rodA_;
    if (name == 'B') return rodB_;
    return rodC_;
}

#endif // TASKA_13_H
