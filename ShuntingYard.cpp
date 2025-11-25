#include <cmath>

#include <stack>

#include <sstream>
#include <iostream>

#include <exception>
#include <stdexcept>



bool isOperation(const std::string& string) {
    // Функцията се използва за проверка дали
    // даден символен низ е операция. Низът е
    // операция точно когато първият символ е
    // сред някои от долупосочените.

    return
        string[0]   ==  '+' ||
        string[0]   ==  '-' ||
        string[0]   ==  '*' ||
        string[0]   ==  '/' ||
        string[0]   ==  '^' ||
        string[0]   ==  '(' ||
        string[0]   ==  ')';
}

bool isParenthesis(const std::string& string) {
    // Функцията се използва за проверка дали
    // даден символен низ е скоба. Низът е
    // скоба точно когато пвият символ е сред
    // някои от долупосочените.

    return
        string[0]   ==  '(' ||
        string[0]   ==  ')';
}

int getPrecedence(char c) {
    // Функцията се използва, за да се върне
    // приоритет на операция. За да поддържаме
    // както бинарни, така и унарни операции,
    // ще имаме различна нотация за унарните
    // операции.

    switch (c) {
        case '+':   return 1;
        case '-':   return 1;
        case '*':   return 2;
        case '/':   return 2;
        case '^':   return 3;
    }

    return 0;
}

double applyOperation(char c, double number1, double number2) {
    // Функцията се използва, за да се изчисли стойността на подизраз, който съдържа
    // точно една операция и два операнда. Тази функция лесно ще се преизползва не само
    // за бинарни операции, но и за унарните операции, които се разглеждат в задачата.

    // Следните еквивалентности са в сила:
    // + number == 0 + number 
    // - number == 0 - number

    switch (c) {
        case '+':   return number1 + number2;
        case '-':   return number1 - number2;
        case '*':   return number1 * number2;
        case '/':   
            if (std::abs(number2) < 1e-9) {
                throw std::logic_error("Division by 0!");
            }

            return number1 / number2;
        case '^':   return std::pow(number1, number2);
    }

    return 0;
}



int main() {
    std::cout << "Enter the expression: ";

    std::string expression;
    
    std::getline(std::cin, expression);


    std::stack<double> nums;    //  Стек с числа    .
    std::stack<char  > oprs;    //  Стек с операции .


    std::stringstream stream(expression);

    std::string another;    // Ще ми пази предишен token.
    std::string current;    // Ще ми пази текущият token.



    // Гарантирано изразът трябва да е разделен на подизрази,
    // с разделител поне един whitespace между всеки два раз-
    // лични подизраза. В another и в current ще се пазят два
    // подизраза, съответно предшестващ текущия и текущият.


    while (stream >> current) {
        // std::cout << "Another Token is: " << another << std::endl;
        // std::cout << "Current Token is: " << current << std::endl;

        if (isOperation(current)) {
            if (isParenthesis(current)) {
                if (current[0] == '(') {
                    oprs.push(current[0]);
                } else {
                    while (oprs.empty() == false && oprs.top() != '(') {
                        double number2 = nums.top();    nums.pop();
                        double number1 = nums.top();    nums.pop();
                        
                        char c = oprs.top();    oprs.pop();

                        nums.push(applyOperation(c, number1, number2));
                    }

                    oprs.pop();
                }
            } else {
                if (another[0] == '(') {
                    // std::cout << "Hello World!" << std::endl;

                    // Сигурни сме, че операцията е унарна, защото
                    // преди нея винаги има предшестваща точно лява
                    // отваряща скоба. Трябва да е лява скоба, а не
                    // каква да е скоба, защото при дясна скоба, то
                    // операцията не е унарна, а бинарна.

                    nums.push(0.0);
                } else {
                    while (oprs.empty() == false && getPrecedence(oprs.top()) >= getPrecedence(current[0])) {
                        double number2 = nums.top();    nums.pop();
                        double number1 = nums.top();    nums.pop();

                        char c = oprs.top();    oprs.pop();

                        nums.push(applyOperation(c, number1, number2));
                    }
                }

                oprs.push(current[0]);
            }
        } else {
            nums.push(std::stoi(current));
        }

        another = current;

        // std::cout << "Top O: " << oprs.size() << std::endl;
        // std::cout << "Top N: " << nums.size() << std::endl;
    }

    // След края на обхождането на израза,
    // трябва да изчислим каквоо е останало
    // за изчисление. Резултатът ще бъде
    // останалият последен операнд в стека
    // с операнди, а стекът с операции ще
    // бъде изцяло празен.

    while (oprs.empty() == false) {
        double number2 = nums.top();    nums.pop();
        double number1 = nums.top();    nums.pop();

        char c = oprs.top();    oprs.pop();

        nums.push(applyOperation(c, number1, number2));
    }

    std::cout << "The result is: " << nums.top() << std::endl;

    return 0;
}
