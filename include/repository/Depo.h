#ifndef DEPO_H
#define DEPO_H

#include <vector>

template <typename T>
class Depo {
private:
    std::vector<T> veriler;
public:
    void ekle(T veri) { veriler.push_back(veri); }
    std::vector<T>& tumunuGetir() { return veriler; }

    T* idIleBul(int id) {
        for(auto& veri : veriler) {
            if(veri.id == id) return &veri;
        }
        return nullptr;
    }
};

#endif