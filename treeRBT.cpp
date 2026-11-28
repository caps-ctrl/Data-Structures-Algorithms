#include <iostream>
#include <random>
#include <cmath>

//komenda: clang++ -std=c++17 main.cpp -o bst && ./bst | dot -Tpng -o bst.png && open bst.png
struct drzewo_RBT {
private:
    struct Node {
        Node * parent;
        Node * left;
        Node * right;
        bool isRed = true;
        int v;
        Node(Node* p, Node* l, Node* r, int value)
    : parent(p), left(l), right(r), v(value) {}
    };
    Node * root = nullptr;
    int size = 0;
public:
    drzewo_RBT(){};




    void rotateRight(Node * node) {
        Node * left = node->left;
        Node * parent = node->parent;

        node->left = left->right;
        if (node->left != nullptr) {
            node->left->parent = node;
        }
        left->parent = parent;
        left->right = node;
        node->parent = left;
        if (parent == nullptr) {
            root = left;
        } else if (node == parent->left) {
            parent->left = left;
        } else {
            parent->right = left;
        }
    }
    void rotateLeft(Node * node) {
        Node* right = node->right;
        Node* parent = node->parent;

        node->right = right->left;
        if (node->right != nullptr) {
            node->right->parent = node;
        }

        right->parent = parent;
        right->left = node;
        node->parent = right;

        if (parent == nullptr) {
            root = right;
        } else if (node == parent->right) {
            parent->right = right;
        } else {
            parent->left = right;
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



    void insert (const int v) {
        Node * newNode = new Node(nullptr,nullptr,nullptr,v);
        Node * current = root;
        if (current == nullptr) {
            root = newNode;
            root->isRed = false;
            ++size;
            return;
        }

        while (current != nullptr) {
            if (current->v > v) {
                if (current->left != nullptr) {
                    current = current->left;
                }else {
                    current->left = newNode;
                    newNode->parent = current;
                    size++;
                    break;
                }
            }else if (current->v < v) {
                if (current->right != nullptr) {
                    current = current->right;
                }else {
                    current->right = newNode;
                    newNode->parent = current;
                    size++;
                    break;
                }
            }else {
                delete newNode;
                return;
            }
        }
        current = newNode;

        while (current->parent && current->parent->isRed) {
            Node* parent = current->parent;
            Node* grandpa = parent->parent;
            Node* uncle = grandpa->left == parent
                ? grandpa->right
                : grandpa->left;
            if (uncle && uncle->isRed) {
                parent->isRed = false;
                uncle->isRed = false;
                grandpa->isRed = true;
                current = grandpa;
                continue;
            }
            if (grandpa->left == parent && parent->right == current) {
                current->isRed = false;
                grandpa->isRed = true;
                rotateLeft(parent);
                rotateRight(grandpa);
            } else if (grandpa->right == parent && parent->left == current) {
                current->isRed = false;
                grandpa->isRed = true;
                rotateRight(parent);
                rotateLeft(grandpa);
            } else if (grandpa->right == parent) {
                parent->isRed = false;
                grandpa->isRed = true;
                rotateLeft(grandpa);
            } else {
                parent->isRed = false;
                grandpa->isRed = true;
                rotateRight(grandpa);
            }
            break;
        }
        root->isRed = false;
    }


    void printNode (const Node * node) {
        if (node == nullptr) {return;}
        std::cout << node->v << " [fillcolor="
          << (node->isRed ? "red" : "black")
          << "];" << std::endl;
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
        std::cout << "digraph RBT {" << std::endl;
        std::cout << "label=\"size=" << size <<  ", height=" << height <<"\";" << std::endl;
        std::cout << "node [shape=circle; fixedsize=true; " << std::endl;
        std::cout << "style=filled; fontcolor=white];" << std::endl;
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
    void generateRandomTree(int size) {
        drzewo_RBT drzewo;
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


  drzewo_RBT * drzewo =  new drzewo_RBT();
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
        int minHeight = static_cast<int>(
         std::ceil(std::log2(size + 1.0))
        );

        int maxHeight = static_cast<int>(
            std::floor(2.0 * std::log2(size + 1.0))
        );
        int heightPesym =  drzewo->getHeight();
        drzewo->clear();
        std::cout << "Size: " << size
                  << " | Height: " << heightSred
                  << " | Avg Sredni: " << avgTimeSredni/1000 << " ns"
                  << " | Height pesm: " << heightPesym
                  << " | Avg Pesym: " << avgTimePesym/1000 << " ns"
                  << " | Dolna granica: " << minHeight
                  << " | Gorna granica: " << maxHeight
                  << std::endl;
        size = size * 2;
        avgTimeSredni = 0;
        avgTimePesym = 0;
    }



    delete drzewo;


}

