#include <iostream>
#include "Z:/VSC/MiniSTL/include/MiniVector.hpp"
#include "Z:/VSC/MiniSTL/include/MiniList.hpp"
#include "Z:/VSC/MiniSTL/include/MiniStack.hpp"
#include "Z:/VSC/MiniSTL/include/MiniQueue.hpp"
#include "Z:/VSC/MiniSTL/include/MiniMap.hpp"

using namespace std;
using namespace ministl; 

int main() {
    std::cout << "=== MiniSTL Test ===\n";

    // Vector
    MiniVector<int> vec = {1,2,3,4,5};
    vec.emplace_back(6);
    std::cout << "Vector: ";
    for (auto& x : vec) std::cout << x << " ";
    std::cout << "\n";

    // List
    MiniList<std::string> list;
    list.push_back("hello");
    list.push_back("world");
    std::cout << "List: ";
    for (auto it = list.begin(); it != list.end(); ++it) std::cout << *it << " ";
    std::cout << "\n";

    // Stack
    MiniStack<int> stack;
    stack.push(10); stack.push(20);
    std::cout << "Stack top: " << stack.top() << "\n";
    stack.pop();
    std::cout << "Stack top after pop: " << stack.top() << "\n";

    // Queue
    MiniQueue<int> q;
    q.push(1); q.push(2); q.push(3);
    std::cout << "Queue front: " << q.front() << "\n";
    q.pop();
    std::cout << "Queue front after pop: " << q.front() << "\n";

    // Map
    MiniMap<int, std::string> map;
    map.insert(2, "two");
    map.insert(1, "one");
    map.insert(3, "three");
    std::cout << "Map inorder:\n";
    map.inorder([](const int& k, const std::string& v){ std::cout << k << " => " << v << "\n"; });

    std::cout << "All tests done!\n";
}
