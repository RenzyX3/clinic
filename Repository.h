#pragma once
#include <algorithm>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace Clinic {
template <class T> class Repository {
    std::vector<std::unique_ptr<T>> objects;

public:
    template <class U, class... Args> U* create(Args&&... args) {
        static_assert(std::is_base_of_v<T, U>, "Incompatible repository type");
        auto object = std::make_unique<U>(std::forward<Args>(args)...);
        U* result = object.get();
        objects.push_back(std::move(object));
        return result;
    }

    void remove(const T* object) {
        objects.erase(
            std::remove_if(objects.begin(), objects.end(),
                           [object](const std::unique_ptr<T>& item) { return item.get() == object; }),
            objects.end());
    }

    void clear() { objects.clear(); }
};

template <class T, class Predicate>
std::vector<const T*> selectSorted(const std::vector<T>& source, Predicate matches) {
    std::vector<const T*> result;
    for (const T& item : source) {
        if (matches(item)) {
            result.push_back(&item);
        }
    }
    std::stable_sort(result.begin(), result.end(),
                     [](const T* left, const T* right) { return *left < *right; });
    return result;
}
} 
