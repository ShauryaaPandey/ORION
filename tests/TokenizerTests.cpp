#include "Tokenizer.h"

#include <cassert>
#include <iostream>

int main() {
    auto tokens = Tokenizer::tokenize(
        "Hello WORLD! C++ Programming 123");

    assert(tokens.size() == 5);
    assert(tokens[0] == "hello");
    assert(tokens[1] == "world");
    assert(tokens[2] == "c");
    assert(tokens[3] == "programming");
    assert(tokens[4] == "123");

    std::cout << "Tokenizer tests passed.\n";
}