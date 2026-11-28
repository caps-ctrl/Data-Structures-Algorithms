//Marcel Gusiew
//60036
//ALGO2 IS1 232 LAB02
#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
template<typename T>

class dynamic_Array {
private:
    T * array ;
    int size;
    int capacity;
public:
    dynamic_Array() {
        capacity = 1;
        size = 0;
        array = new T[capacity];
    }

    void pushBack(const T& v) {

        if (size == capacity) {
            moreSize();
        }
        std::this_thread::sleep_for(
std::chrono::milliseconds(5)
);
        array[size] = v;
        size++;

    }
    void index(int i) {
        if (i > size - 1 || i < 0) {
            throw std::out_of_range("index poza zasiegiem");
        }
        std::cout << array[i] << std::endl;
    }
    void index(int i,T v) {
        if (i > size - 1 || i < 0) {
            throw std::out_of_range("index poza zasiegiem");
        }
        array[i] = v;
    }

   void moreSize() {
        T * tempArray = new T[capacity * 2];
        capacity = capacity * 2;
       for (int i = 0; i < size; i++) {
           tempArray[i] = array[i];
           std::this_thread::sleep_for(
std::chrono::milliseconds(5)
);
       }
        delete[] array;
        array = tempArray;
    }
   void viewAll() {
        for (int i = 0; i < size; i++) {
            std::cout << array[i] << std::endl;
        }
    }
    void clear() {
        delete[] array;
        capacity = 1;
        size = 0;
        array = new T[capacity];
    }
    void bubbleSort() {
        for (int i = 0; i < size - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < size - i - 1; j++) {
                if (array[j] > array[j + 1]) {
                    T temp = array[j];
                    array[j] = array[j + 1];
                    array[j + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped) {break;}
        }
    }
    ~dynamic_Array() {
        delete[] array;
    }
};


int main() {
    int size = 1;
    for (int i = 0; i < 9; i++) {
        dynamic_Array<int> array;
        double worstTime = 0;
        std::cout << "rozmiar " << size << "\n";
        std::cout << std::left
                  << std::setw(15) << "Iteracja"
                  << std::setw(25) << "Najgorszy czas"
                  << std::endl;
        auto totalStart = std::chrono::steady_clock::now();
        for (int i = 0; i < size; i++) {
            auto start = std::chrono::steady_clock::now();
            array.pushBack(i);
            auto end = std::chrono::steady_clock::now();
            double operationTime =
                std::chrono::duration<double, std::milli>(
                    end - start
                ).count();
            if (operationTime > worstTime) {
                worstTime = operationTime;
                std::cout << std::left
                          << std::setw(15) << i
                          << std::setw(25) << worstTime
                          << std::endl;
            }
        }
        auto totalEnd = std::chrono::steady_clock::now();
        double totalTime =
            std::chrono::duration<double, std::milli>(
                totalEnd - totalStart
            ).count();

        double amortizedTime = totalTime / size;

        std::cout << "podsumowanie: " << std::endl;
        std::cout << "Czas sumaryczny:    " << totalTime << std::endl;
        std::cout << "Czas zamortyzowany: " << amortizedTime << std::endl;

        size *= 2;
    }

    return 0;
}

