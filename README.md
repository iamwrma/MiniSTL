MiniSTL — Custom C++17 Standard Template Library

MiniSTL is a lightweight reimplementation of the core C++ STL containers — `Vector`, `List`, `Stack`, `Queue`, and `Map` — built entirely from scratch using modern 	C++17 templates, namespaces, and clean memory management.  
It demonstrates strong understanding of data structure design, class templates, and OOP in C++.

---

🚀 Features

-  MiniVector – dynamic array supporting push, emplace, and iteration  
-  MiniList – doubly linked list with iterator support  
-  MiniStack – stack implemented using MiniVector  
-  MiniQueue – queue implemented using linked list logic  
-  MiniMap – binary search tree–based key-value store with in-order traversal  
-  Header-only (template-based `.hpp` design)  
-  Built with CMake, tested in Visual Studio Code

---

🧠 Project Structure

MiniSTL/
│ CMakeLists.txt
├─ include/
│ ├─ MiniVector.hpp
│ ├─ MiniList.hpp
│ ├─ MiniStack.hpp
│ ├─ MiniQueue.hpp
│ └─ MiniMap.hpp
├─ tests/
│ └─ main.cpp
└─ build/ ← generated automatically by CMake