#include <exception>
#include <stdexcept>

#include <iostream>



struct Node {
    char value;

    Node* prev;
    Node* next;

    Node(char c, Node* prev = nullptr, Node* next = nullptr) {
        this->value = c;

        this->prev  =   prev;
        this->next  =   next;
    }
};



class List {
public:
    List() {
        this->size  =   0       ;

        this->head  =   nullptr ;
        this->tail  =   nullptr ;
        this->curs  =   nullptr ;
    }

    void addLetter(char c) {
        Node* node = new Node(c);

        if (size == 0) {
            this->head = node;
            this->tail = node;
            this->curs = node;

            // Нямаме никакви елементи.
            // Тогава само създаваме
            // нов елемент и насочваме
            // всичко към него.
        } else {
            if (this->curs == this->tail) {
                // Когато курсорът сочи края...

                this->tail->next = node;
                node->prev = this->tail;

                this->tail = node;
                this->curs = node;
            } else {
                // Когато курсорът не сочи края...

                Node* node1 = this->curs        ;
                Node* node2 = this->curs->next  ;

                node->prev = node1;
                node->next = node2;

                node1->next = node;
                node2->prev = node;

                this->curs = node;
            }
        }

        this->size = this->size + 1;
    }

    void delLetter() {
        // Изтрива се буквата, която е ПРЕДИ буквата, сочена
        // от курсора, а не буквата, сочена от курсора. Това
        // е леко усложнение на стандарта, за да разгледаме
        // малко повече случаи и да видим как се процедира.

        if (this->size == 0) {
            throw std::logic_error("Invalid Operation!");
        }

        if (this->curs == this->head) {
            // Нямаме елемент преди началото.
            // Само ще откажем операцията си.

            return;
        }

        if (this->curs == this->tail) {
            // Когато курсорът е на края...

            Node* buffer = this->tail; // Last Element;

            this->curs = this->curs->prev;
            this->tail = this->tail->prev;

            delete buffer; buffer = nullptr;

            this->tail->next = nullptr;

            this->size = this->size - 1;
            
            return;
        }

        if (this->curs->prev != this->head) {
            // Когато елементът преди курсора
            // съществува, но не е главата.

            Node* buffer    = this->curs->prev  ;
            Node* node0     = buffer->prev      ;

            node0->next = this->curs;
            this->curs->prev = node0;

            delete buffer; buffer = nullptr;

            this->curs = node0;
        } else {
            // Когато елементът преди курсора
            // съществува, и е именно главата.

            Node* buffer = this->head;

            this->head = this->head->next;

            delete buffer; buffer = nullptr;

            this->curs->prev = nullptr;
            this->head->prev = nullptr;

            this->curs = this->head;
        }

        this->size = this->size - 1;
    }

    void moveCursorLeft() {
        // Премества курсора позиция наляво,
        // ако операцията е възможна, ако не
        // е, просто я отказва безрезултатно.

        if (this->curs == this->head) {
            return;
        }

        this->curs = this->curs->prev;
    }

    void moveCursorRight() {
        // Премества курсора позиция надясно,
        // ако операцията е възможна, ако не
        // е, просто я отказва берзелутатно.

        if (this->curs == this->tail) {
            return;
        }

        this->curs = this->curs->next;
    }


    void whereAmI() {
        // Информационен метод, който само
        // ще показва къде сочи курсора сега.

        if (this->curs == nullptr) {
            return;
        }

        std::cout << this->curs->value << std::endl;
    }

    ~List() {
        Node* current = this->head;

        while (current != nullptr) {
            Node* buffer = current;

            current = current->next;

            delete buffer; buffer = nullptr;
        }

        this->head = nullptr;
        this->tail = nullptr;
        this->curs = nullptr;
    }



    void printContent() {
        Node* current = this->head;

        while (current != nullptr) {
            std::cout << current->value;

            current = current->next;
        }
    }


private:
    unsigned int    size;

    Node*   head;
    Node*   tail;
    Node*   curs;
};



int main() {
    List list;

    list.addLetter('a');
    list.addLetter('b');
    list.addLetter('c');

    list.moveCursorLeft();

    list.addLetter('d');

    list.delLetter();
    list.delLetter();

    list.addLetter('h');

    list.whereAmI();

    list.printContent();
    
    return 0;
}
