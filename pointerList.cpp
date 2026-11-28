//Marcel Gusiew
//60036
//algo2
#include <iostream>
#include <random>
#include <iomanip>
#include <ctime>
template<typename T>
class Lista_wezlow {
private:
    struct Node {
        Node* prev;
        Node* next;
        T val;
    };
    Node* head = nullptr;
    Node* tail = nullptr;

public:
    void push_front(T val) {
        Node* new_node = new Node{nullptr, nullptr, val};
        if (head == nullptr) {
            head = new_node;
            tail = new_node;
        }else {
            head->prev = new_node;
            new_node->next = head;
            head = new_node;
        }
    }

    void push_back(T val) {
        Node* new_node = new Node{nullptr, nullptr, val};
        if (tail == nullptr) {
            head = new_node;
            tail = new_node;
        }else {
            tail->next = new_node;
            new_node->prev  = tail;
            tail = new_node;
        }
    }
    T getFirst() {
        if (head == nullptr) {
            throw std::runtime_error ("lista jest pusta");
        }
        return head->val;
    }
     T getLast() {
        if (tail == nullptr) {
            throw std::runtime_error ("lista jest pusta");
        }
        return tail->val;

    }

    void viewAllFront() {
     if (head == nullptr) {
         throw std::runtime_error ("lista jest pusta");
     }
        Node* next = head;
        while (next != nullptr) {
            std::cout << next->val << std::endl;
            next = next->next;
        }
    }

    T find(T val) {
        Node * next = head;
        while (next != nullptr) {
           if (next->val == val) {
               return val;
           }
            next = next->next;
        }
      throw std::runtime_error("element nie istnieje!");
    }

    T index(int index){
         if (index < 0) {
            throw std::out_of_range("index nie istnieje");
        }
        if (head == nullptr) {
            throw std::runtime_error ("lista jest pusta");
        }
        Node * next = head;
        for(int i = 0;i < index; i++ ){
            if (next->next == nullptr ) {
                 throw std::out_of_range("nie ma takiego indexu");
            }
            next = next->next;
    }
        return next-> val;
    }

    T foundByValue(T val){
        Node * next = head;
        while(next != nullptr){
            if (next->val == val) {
                return next->val;
            }
            next = next->next;
        }
          throw std::runtime_error("Nie ma węzła o takiej wartosci");
    }

    void deleteFirst() {
        if (head == nullptr) {
            throw std::runtime_error("lista jest pusta");
        }
        Node* toDelete = head;
        head = head -> next;
        if (head != nullptr) {
            head->prev = nullptr;
        }else {
            tail = nullptr;
        }
        delete toDelete;
    }

    void deleteLast() {
        if (tail == nullptr) {
          throw std::runtime_error("lista jest pusta");
        }
        Node* toDelete = tail;
        tail = tail->prev;
        if (tail != nullptr) {
             tail->next = nullptr;
        }else {
            head = nullptr;
        }

        delete toDelete;
    }

    void deleteIndex(int index) {
        if (index < 0) {
            throw std::out_of_range("index nie istnieje");
        }
        if (head == nullptr) {
            throw std::runtime_error ("lista jest pusta");
        }
        Node * current = head;
        for(int i = 0;i < index; i++ ){
            if (current->next == nullptr ) {
                 throw std::runtime_error("nie ma takiego indexu");
            }
            current = current->next;
        }
        Node*prev = current->prev;
        Node*next = current->next;
         if (prev == nullptr && next == nullptr) {
            head = nullptr;
            tail = nullptr;
        }else if (next == nullptr) {
            tail = prev;
            prev->next = nullptr;
        }else if (prev == nullptr) {
            head = next;
            next->prev = nullptr;
        }else {
          prev->next = next;
            next->prev = prev;
        }
        delete current;
    }
    void clear() {
        Node* current = head;

        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        tail = nullptr;
    }
    ~Lista_wezlow() {
        clear();
    }
  };

int main() {
    int size = 1000;
    int amount = 50000;
    std::cout << std::left
    << std::setw(15) << "rozmiar"
    << std::setw(25) << "pesymistyczny"
    << std::setw(35) << "sredni"
    << std::endl;
    for (int j = 0 ; j < 3 ; j++) {
        std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<int> dist(0, size - 1);
        Lista_wezlow<int> * l = new Lista_wezlow<int>();
        for (int i = 0; i < size; i++) {
            l->push_front(i);
        }
        double sumaPes = 0;
        double averagePes = 0;
        for (int i = 0 ; i < amount; i++){
            clock_t start = clock();
            l->index(size - 1);
            clock_t end  = clock();
            double czas = (double)(end - start) / CLOCKS_PER_SEC * 1e9;
            sumaPes += czas;
        }
        double sumaSredni = 0;
        double averageSredni = 0;
        for (int i = 0 ; i < amount; i++){
            int randomValue = dist(gen);
            clock_t start = clock();
            l->index(randomValue);
            clock_t end = clock();
            double czas = (double)(end - start) / CLOCKS_PER_SEC * 1e9;
            sumaSredni += czas;
        }
        delete l;
        averagePes = sumaPes / amount;
        averageSredni = sumaSredni / amount;
        std::cout << std::left
        << std::setw(15) << size
        << std::setw(25) << averagePes
        << std::setw(25) << averageSredni
        << std::endl;
        size = size * 2;
    }
}

