#include <iostream>
#include "translator.h"

int main(int argc, char** argv) {
    std::cout << "The arithmetic translator supports arithmetic operations: + - * / ^,\
        \nvariables, constants  pi  and  e, as well as mathematical functions:\
        \nsine,  cosine,  tangent,  modulus  and  arctangent\
        \n\nEnter an arithmetic expression:\n";
    std::string str;
    while (true) {
        getline(std::cin, str);
        if(str == "break"){
            break;
        }
        GetResult(str);
    }
}