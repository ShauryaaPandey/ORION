#include <iostream>
#include <vector>

int main() {
    std::cout << "Dijkstra algorithm" << std::endl;

    std::vector<int> graph = {1, 2, 3, 4, 5};

    for (int node : graph) {
        std::cout << node << " ";
    }

    return 0;
}