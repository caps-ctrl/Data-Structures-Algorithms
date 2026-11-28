#include <vector>
#include <random>
#include <algorithm>
#include <iostream>
#include <chrono>

//komenda: clang++ -std=c++17 main.cpp -o bst && ./bst | dot -Tpng -o bst.png && open bst.png
//poprzednik predecesor
//nastepnik consequent

struct drzewo_BST {
private:
    struct Node {
        Node * parent;
        Node * left;
        Node * right;
        int v;
        Node(Node* p, Node* l, Node* r, int value)
    : parent(p), left(l), right(r), v(value) {}
    };
    Node * root = nullptr;
    int size = 0;
public:
    drzewo_BST(){};
    void insert (int v) {
        Node * newNode = new Node(nullptr,nullptr,nullptr,v);
        if (root == nullptr) {
            root = newNode;
            size++;
            return;
        }
       Node * current = root;
        while (current != nullptr) {
            if (current->v > v) {
                if (current->left != nullptr) {
                    current = current->left;
                }else {
                    current->left = newNode;
                    newNode->parent = current;
                    size++;
                    return;
                }
            }else if (current->v < v) {
                if (current->right != nullptr) {
                    current = current->right;
                }else {
                    current->right = newNode;
                    newNode->parent = current;
                    size++;
                    return;
                }
            }else {
                delete newNode;
                return ;
            }
        }

    }

    Node * find (int v) {
        if (root == nullptr) {
            throw std::runtime_error ("drzewo jest puste");
        }
        Node * current = root;
        while (current != nullptr) {
          if (current-> v == v) {
              return current;
          }else if (current->v < v) {
              current = current->right;
          }else if (current-> v > v) {
              current = current->left;
          }
        }
        throw std::out_of_range ("nie ma w drzewie wezla o danej wartosci");
    }
    void preOrder(Node * node) {
        if (node != nullptr) {
           std::cout << node->v << std::endl;
            preOrder(node->left);
            preOrder(node->right);
        }
    }
    void inOrder(Node * node) {
        if (node != nullptr) {
            inOrder(node->left);
            std::cout << node->v << std::endl;
            inOrder(node->right);
        }
    }
    void postOrder(Node * node) {
        if (node != nullptr) {
            postOrder(node->left);
            postOrder(node->right);
            std::cout << node->v << std::endl;
        }
    }
    Node* findMin(const Node * node) {
        Node * current = node->left;
        while (current->right != nullptr ) {
           current = current->right;
        }
        return current;
    }
    Node* findMax(const Node * node) {
        Node * current = node->right;
        while (current->left != nullptr ) {
            current = current->left;
        }
        return current;
    }
    void remove(int v) {
        Node * toDelete = find(v);
        if (toDelete == nullptr) return;

        if (toDelete->left != nullptr && toDelete->right != nullptr) {
           Node* current = findMax(toDelete);
            if (toDelete->right != current) {
                current->parent->left = current->right;
                if (current->right != nullptr  ) {
                    current->right->parent = current->parent;
                }
                current->right = toDelete->right;
                current->right->parent = current;
            }
            current->parent = toDelete->parent;
            current->left = toDelete->left;
            current->left->parent = current;
            if (toDelete == root) {
              root = current;
            }else if (toDelete == toDelete->parent->left) {
                toDelete->parent->left = current;
            }else if (toDelete == toDelete->parent->right) {
                toDelete->parent->right = current;
            }
        }else if (toDelete->left != nullptr && toDelete->right == nullptr) {
                 if (root == toDelete) {
                     root = toDelete->left;
                 }else if (toDelete == toDelete->parent->left) {
                     toDelete->parent->left = toDelete->left;
                 }else if (toDelete == toDelete->parent->right) {
                     toDelete->parent->right = toDelete->left;
                 }
            toDelete->left->parent = toDelete->parent;
        }else if (toDelete->left == nullptr && toDelete->right != nullptr) {
            if (root == toDelete) {
                root = toDelete->right;
            }else if (toDelete == toDelete->parent->left) {
                toDelete->parent->left = toDelete->right;
            }else if (toDelete == toDelete->parent->right) {
                toDelete->parent->right = toDelete->right;
            }
            toDelete->right->parent = toDelete->parent;
        }else if (toDelete->left == nullptr && toDelete->right == nullptr) {
            if (root == toDelete) {
                root = nullptr;
            }else if (toDelete == toDelete->parent->left) {
                toDelete->parent->left = nullptr;
            }else if (toDelete == toDelete->parent->right) {
                toDelete->parent->right = nullptr;
            }
        }
        delete toDelete;
    }

    int height(Node * node) {
        if (node == nullptr) {return 0;}
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        if (leftHeight > rightHeight) {
            return leftHeight + 1;
        } else {
            return rightHeight + 1;
        }
    }

    int getHeight() {
        return height(root);
    }
    int getSize() {
        return size;
    }
    void printNode (const Node * node) {
        if (node == nullptr) {return;}
        std::cout << node->v << ";" << std::endl;
        if (node->left != nullptr) {
        std::cout << node->v << "->" << node->left->v << "[label=\"L\"];" << std::endl;
            printNode(node->left);
        }
        if (node->right != nullptr) {
            std::cout << node->v << "->" << node->right->v << "[label=\"R\"];" << std::endl;
            printNode(node->right);
        }
    }

    void printTree() {
        int height = getHeight();
        if (root == nullptr) {
            return;
        }
        std::cout << "digraph BST {" << std::endl;
        std::cout << "label=\"size=" << size <<  ", height=" << height <<"\";" << std::endl;
        std::cout << "node [shape=circle; fixedsize=true];" << std::endl;
        printNode(root);
        std::cout << "}" << std::endl;
    }
    void clear() {
        clear(root);
        root = nullptr;
        size = 0;
    }

    void clear(Node* node) {
        if (node == nullptr) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    ~drzewo_BST() {
        clear(root);
        root = nullptr;
        size = 0;
    }
    void generateRandomTree(int size) {
        drzewo_BST drzewo;
        std::mt19937 gen(std::random_device{}());
        std::vector<int> numbers(size);
        for (int i = 0; i < size; i++) {
            numbers[i] = i;
        }
        std::shuffle(numbers.begin(), numbers.end(), gen);
        for (int i = 0; i < size; i++) {
            drzewo.insert(numbers[i]);
        }
        drzewo.printTree();
    }

};

int main() {
  bool toGenerate = true;
  drzewo_BST * drzewo =  new drzewo_BST();
    int size  = 10000;
    int testAmount = 4;
    double avgTimeSredni = 0;
    double avgTimePesym = 0;
    std::mt19937 gen(std::random_device{}());

if (toGenerate) {
   drzewo-> generateRandomTree(25);
    return 0;
}


    for (int j = 0; j < testAmount; j++) {
        std::uniform_int_distribution<int> dist(0, size - 1);
        std::vector<int> numbers(size);
        for (int i = 0; i < size; i++) {
            numbers[i] = i;
        }
        std::shuffle(numbers.begin(), numbers.end(), gen);
        for (int i = 0; i < size; i++) {
          drzewo->insert(numbers[i]);
         }

        for (int i = 0; i < 1000; i++) {
            int randomFind = dist(gen);
            auto start = std::chrono::steady_clock::now();
            drzewo->find(randomFind);
            auto end = std::chrono::steady_clock::now();
            double operationTime =
                std::chrono::duration<double, std::nano>(
                    end - start
                ).count();
            avgTimeSredni += operationTime;
        }
       int heightSred =  drzewo->getHeight();
        drzewo->clear();


       for (int i = 0; i < size; i++) {
           drzewo->insert(i);
       }
        for (int i = 0; i < 1000; i++) {
            int randomFind = dist(gen);
            auto start = std::chrono::steady_clock::now();
            drzewo->find(randomFind);
            auto end = std::chrono::steady_clock::now();
            double operationTime =
                std::chrono::duration<double, std::nano>(
                    end - start
                ).count();
            avgTimePesym += operationTime;
        }
        drzewo->clear();
        std::cout << "Size: " << size
                  << " | Height: " << heightSred
                  << " | Avg Sredni: " << avgTimeSredni/1000 << " ns"
                  << " | Avg Pesym: " << avgTimePesym/1000 << " ns"
                  << std::endl;
        size = size * 2;
        avgTimeSredni = 0;
        avgTimePesym = 0;
    }



    delete drzewo;


}
