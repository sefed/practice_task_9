#include <iostream>
#include <type_traits>
#include <stdexcept>
#include <initializer_list>

template<typename T>
class MyVector {
private:
    T* elements;
    size_t elementCount;

public:
    MyVector(size_t count) : elementCount(count) {
        elements = new T[elementCount];
    }

    MyVector(std::initializer_list<T> initList) : elementCount(initList.size()) {
        elements = new T[elementCount];
        size_t position = 0;
        for (auto& currentElement : initList) {
            elements[position] = currentElement;
            position++;
        }
    }

    ~MyVector() {
        delete[] elements;
    }

    size_t getSize() const {
        return elementCount;
    }

    T& operator[](size_t position) {
        return elements[position];
    }

    const T& operator[](size_t position) const {
        return elements[position];
    }

    void assignValue(size_t position, const T& newValue) {
        if constexpr (std::is_arithmetic<T>::value) {
            elements[position] = newValue;
        } else {
            throw std::bad_typeid();
        }
    }

    friend std::ostream& operator<<(std::ostream& outputStream, const MyVector<T>& vector) {
        for (size_t i = 0; i < vector.elementCount; i++) {
            outputStream << vector.elements[i];
            if (i + 1 != vector.elementCount) {
                outputStream << " ";
            }
        }
        return outputStream;
    }
};

double calculateSquareRoot(double number) {
    double result = number;
    for (int iteration = 0; iteration < 20; iteration++) {
        result = 0.5 * (result + number / result);
    }
    return result;
}

template<typename T>
double calculateDistanceBetweenVectors(const MyVector<T>& firstVector, const MyVector<T>& secondVector) {
    if constexpr (!std::is_arithmetic<T>::value) {
        throw std::bad_typeid();
    }

    if (firstVector.getSize() != secondVector.getSize()) {
        throw std::invalid_argument("vectors have different sizes");
    }

    double sumOfSquares = 0;
    for (size_t i = 0; i < firstVector.getSize(); i++) {
        double difference = (double)firstVector[i] - (double)secondVector[i];
        sumOfSquares += difference * difference;
    }
    return calculateSquareRoot(sumOfSquares);
}

int main() {
    MyVector<int> firstVector = {1, 2, 3};
    MyVector<int> secondVector = {4, 6, 8};

    std::cout << firstVector << "\n";
    std::cout << secondVector << "\n";

    std::cout << calculateDistanceBetweenVectors(firstVector, secondVector) << "\n";

    return 0;
}