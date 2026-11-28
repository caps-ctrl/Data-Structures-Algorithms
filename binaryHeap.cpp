#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <iomanip>



//komenda: clang++ -std=c++17 main.cpp -o heap && ./heap | dot -Tpng -o heap.png && open heap.png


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
    int getSize() {
        return size;
    }
    void pushBack(const T& v) {
        if (size == capacity) {
            moreSize();
        }
        array[size] = v;
        size++;
    }
    T index(int i) {
        if (i > size - 1 || i < 0) {
            throw std::out_of_range("index poza zasiegiem");
        }
       return array[i];
    }
    void popBack() {
        if (size == 0) {
            throw std::out_of_range("Tablica jest pusta");
        }

        size--;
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
       //     std::this_thread::sleep_for(
// std::chrono::milliseconds(5)
// );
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



template<typename T>
class kopiec_binarny {
private:
    dynamic_Array<T> heap;
public:
    void removeMax() {
        if (heap.getSize() == 0) {
            throw std::out_of_range("Kopiec jest pusty");
        }
        int last = heap.getSize() - 1;
        swap(0, last);
        heap.popBack();
        int current = 0;
        while (current * 2 + 1 < heap.getSize()) {
            int left = current * 2 + 1;
            int right = current * 2 + 2;
            if (right < heap.getSize() &&
                heap.index(right) > heap.index(left)) {
                if (heap.index(right) > heap.index(current)) {
                    swap(right, current);
                    current = right;
                } else {
                    break;
                }
                } else {
                    if (heap.index(left) > heap.index(current)) {
                        swap(left, current);
                        current = left;
                    } else {
                        break;
                    }
                }
        }
    }
void swap(int a, int b) {
    T temp = heap.index(a);
    heap.index(a, heap.index(b));
    heap.index(b, temp);
}
void insert(const T& v) {
    heap.pushBack(v);
    int current = heap.getSize() - 1;
    while(current != 0 && heap.index(current) > heap.index((current - 1) / 2)) {
        swap(current, (current-1)/2);
        current = (current -1) /2;
    }
}
    void printTree() {
        std::cout << "digraph Heap {\n";
        std::cout << "node [shape=circle];\n";
        for (int i = 0; i < heap.getSize(); i++) {
            std::cout << i << " [label=\""
                      << heap.index(i) << "\"];\n";
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            if (left < heap.getSize()) {
                std::cout << i << " -> " << left
                          << " [label=\"L\"];\n";
            }
            if (right < heap.getSize()) {
                std::cout << i << " -> " << right
                          << " [label=\"R\"];\n";
            }
        }
        std::cout << "}\n";
    }
};



int main() {
    std::mt19937 gen(std::random_device{}());
    if (false) {
        kopiec_binarny<int> kopiec;
        std::uniform_int_distribution<int> dist(0, 100);
        for (int i = 0; i < 20; i++) {
            kopiec.insert(dist(gen));
        }
        kopiec.printTree();
        return 0;
    }


    int size = 200;
    int testAmount = 8;
    int removeAmount = 100;
    std::cout << std::setw(12) << "Size"
              << std::setw(15) << "Removed"
              << std::setw(20) << "Total"
              << std::setw(20) << "Average"
              << "\n";
    for (int j = 0; j < testAmount; j++) {
        kopiec_binarny<int> kopiec;
        std::uniform_int_distribution<int> dist(0, 10000);
        for (int i = 0; i < size; i++) {
            kopiec.insert(dist(gen));
        }
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < removeAmount; i++) {
            kopiec.removeMax();
        }
        auto end = std::chrono::steady_clock::now();
        double operationTime =
            std::chrono::duration<double, std::nano>(
                end - start
            ).count();
        std::cout
                  << std::setw(12) << size
                  << std::setw(15) << removeAmount
                  << std::setw(20) << operationTime
                  << std::setw(20) << operationTime / removeAmount
                  << "\n";
        size *= 2;
    }
}
