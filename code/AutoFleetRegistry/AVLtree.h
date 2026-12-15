
#pragma once

enum class Status{
    CHARGING,
    EN_ROUTE,
    IDLE
};

struct Node{
    int licensePlate;
    Status status;
    int height = 0;
    Node* parent = nullptr;
    Node* left = nullptr;
    Node* right = nullptr;
};

class AVLtree{
    Node* root = nullptr;
    int size = 0;

public:
    AVLtree() = default;
    int getHeight(Node* n){
        if(n == nullptr) return -1;
        return n -> height;
    }

    int max(int n1, int n2){ return n1 > n2 ? n1 : n2;}

    void updateHeight(Node* n){
        n -> height = 1 + max(getHeight(n->left), getHeight(n->right));
    }

    int balanceFactor(Node* n){
        return getHeight(n->left) - getHeight(n->right);
    }

    Node* find(int plate){
        Node* current = root;
        while(current != nullptr){
            if(plate == current->licensePlate) return current;
            else if(plate < current->licensePlate){
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }

    
};




























