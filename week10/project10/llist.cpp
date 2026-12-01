#include "llist.h"
#include <iostream>
#include <format>
#include <memory>


// Walks the list and returns the node at the end
Node *getLastNode(Node *head){
    if (!head) {return nullptr;}
    Node *currNode = head;
    while(currNode->next.get() != nullptr){
        currNode = currNode->next.get();
    }

    return currNode;
}

void LinkedList::push(int val){
    std::unique_ptr<Node> n = std::make_unique<Node>(val);
    n->next = std::move(head);
    head = std::move(n);
}


void LinkedList::pop(){
    if(!head){
        return;
    }

    head = std::move(head->next);

}

void LinkedList::pushback(int val){
    Node *currNode = getLastNode(head.get());
    std::unique_ptr<Node> n = std::make_unique<Node>(val);
    if(currNode == nullptr){
        head = std::move(n);
        return;
    }

    currNode->next = std::move(n);
}

void LinkedList::popback(){
    if(!head){return;}
    if(!head->next.get()){
        head.reset();
        return;
    }

    Node *secondToLastNode = head.get();
    while(secondToLastNode->next.get()->next.get() != nullptr){
        secondToLastNode = secondToLastNode->next.get();
    }

    secondToLastNode->next.reset();

}

void LinkedList::del(int val){
    if(!head){return;}
    Node *currNode = head.get();
    Node *last = nullptr;
    while(currNode){
        if(currNode->data == val){
            if(last != nullptr){
                last->next = std::move(currNode->next);
            }
            else {
                head = std::move(currNode->next);
            }
            return;
        }
        last = currNode;
        currNode = currNode->next.get();
    }

}

void LinkedList::print(){
    if(!head){
        std::cout << "[EMPTY]\n";
        return;
    }

    Node *currNode = head.get();
    std::cout << std::format("({})", currNode->data);
    currNode = currNode->next.get();
    while(currNode != nullptr){
        std::cout << std::format("->({})", currNode->data);
        currNode = currNode->next.get();
    }
    std::cout << '\n';
}
