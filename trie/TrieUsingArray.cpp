#include <bits/stdc++.h>
using namespace std;

class Trie {
    static const int ALPHABET_SIZE = 26;

    class Node {
        char letter;
        Node* children[ALPHABET_SIZE];
        bool is_end_of_word;

        friend class Trie;
    public:
        Node(): is_end_of_word(false) {
            for (int i = 0; i < ALPHABET_SIZE; ++i)
                children[i] = NULL;
        }

        Node(char letter): letter(letter), is_end_of_word(false) {
            for (int i = 0; i < ALPHABET_SIZE; ++i)
                children[i] = NULL;
        }
    };

    Node* root;

    void deleteNode(Node* node) {
        if (!node) return;

        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i]) {
                deleteNode(node->children[i]);
            }
        }

        delete node;
    }

    void printWords(Node* node, string currentWord) {
        if (!node) return;

        if (node->is_end_of_word) {
            cout << currentWord << endl;
        }

        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i]) {
                char nextChar = 'a' + i;
                printWords(node->children[i], currentWord + nextChar);
            }
        }
    }

public:
    Trie(): root(new Node(' ')) {}

    ~Trie() {
        deleteNode(root);
    }

    void insert(string word) {
        Node* current = root;

        for (char letter : word) {
            int ind = letter - 'a';
            if (current->children[ind] == NULL)
                current->children[ind] = new Node(letter);
            current = current->children[ind];
        }

        current->is_end_of_word = true;
    }

    void print() {
        printWords(root, "");
    }
};

int main() {
    Trie t;
    t.insert("cat");
    t.insert("can");

    cout << "Words in the Trie:" << endl;
    t.print();

    return 0;
}

