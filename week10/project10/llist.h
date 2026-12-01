#pragma once

#include <iostream>
#include <memory>

class Node {
    public:
        int data;
        std::unique_ptr<Node> next;
        Node(int data): data(data) {};
        ~Node() = default;

};

class LinkedList {
    std::unique_ptr<Node> head;
    public:
        LinkedList() {};
        void push(int val);
        void pop();
        void pushback(int val);
        void popback();
        void del(int val);
        void print();

};