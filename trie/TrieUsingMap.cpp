#include <bits/stdc++.h>
#include <stdexcept>

using namespace std;

class Trie {
    static const int ALPHABET_SIZE = 26;
    class Node {
        char letter;
        unordered_map<char, Node*> children;
        bool is_end_of_word;

        friend class Trie;

        bool hasChild(char letter) {
            return this->children.find(letter) != this->children.end();
        }

        void addChild(char letter) {
            this->children[letter] = new Node(letter);
        }

        Node* getChild(char letter) {
            return this->children[letter];
        }

        vector<Node*> getAllChildren() {
            vector<Node*> childrenList;

            for (auto& pair : this->children)
                childrenList.push_back(pair.second);

            return childrenList;
        }

        bool hasChildren() {
            return !this->children.empty();
        }

        void deleteChild(char ch) {
            this->children.erase(ch);
        }

    public:
        Node(): is_end_of_word(false) {}

        Node(char letter): letter(letter), is_end_of_word(false) {}
    };

    void printWords(Node* node, string currentWord) {
        if (!node) return;

        if (node->is_end_of_word) {
            cout << currentWord << endl;
        }

        for (auto& child : node->children) {
            printWords(child.second, currentWord + child.first);
        }
    }

    void preOrderTraversal(Node* root) {
        cout << root->letter << endl;
        for(auto& child: root->getAllChildren())
            preOrderTraversal(child);
    }

    void postOrderTraversal(Node* root) {
        for(auto& child: root->getAllChildren())
            postOrderTraversal(child);

        cout << root->letter << endl;
    }

    void deleteNode(Node* node) {
        if (!node) return;

        for (auto& child : node->children) {
            deleteNode(child.second);
        }

        delete node;
    }

    void deleteWord(Node* root, string word, int index) {
        if (index == word.length()) {
            if (!root->is_end_of_word) {
                cout << "Word not found in the trie!" << endl;
                return;
            }

            root->is_end_of_word = false;
            return;
        }

        char ch = word[index];

        if (!root->hasChild(ch)) {
            cout << "Word not found in the trie!" << endl;
            return;
        }

        Node* child = root->getChild(ch);

        deleteWord(child, word, index + 1);
        
        if(!child->hasChildren() && !child->is_end_of_word)
            root->deleteChild(ch);
    }

    Node* findLastNode(Node* root, string prefix) {
        Node* current = root;

        for(char ch: prefix) {
            if(current->hasChild(ch)) {
                Node* child = current->getChild(ch);
                current = child;
            }
            else
                return NULL;
        }

        return current;
    }

    void autoComplete(Node* node, string prefix, vector<string> &words) {
        if(node->is_end_of_word)
            words.emplace_back(prefix);

        for(auto &child: node->getAllChildren()) {
            autoComplete(child, prefix + child->letter, words);
        }
    }
    
    Node* root;
public:
    Trie(): root(new Node(' ')) {}

    void insert(string word) {
        Node* current = this->root;

        for(char letter: word) {
            if(!current->hasChild(letter))
                current->addChild(letter);
            current = current->getChild(letter);
        }

        current->is_end_of_word = true;
    }

    bool contains(string word) {
        if (word.empty())
            throw invalid_argument("searched word is not valid");

        Node* current = this->root;

        for(char letter: word) {
            if(!current->hasChild(letter))
                return false;
            current = current->getChild(letter);
        }

        return current->is_end_of_word;
    }

    void print() {
        printWords(root, "");
    }

    void preOrderTraversal() {
        this->preOrderTraversal(this->root);
    }

    void postOrderTraversal() {
        this->postOrderTraversal(this->root);
    }

    void deleteWord(string word) {
        this->deleteWord(this->root, word, 0);
    }

    vector<string> autoComplete(string prefix) {
        vector<string> words;

        Node* last_node = this->findLastNode(this->root, prefix);

        if (last_node != NULL)
            this->autoComplete(last_node, prefix, words);

        return words;
    }

    ~Trie() {
        deleteNode(this->root);
    }
};

int main() {
    Trie t;
    // t.insert("canada");
    t.insert("car");
    t.insert("card");
    t.insert("care");
    t.insert("careful");
    t.insert("egg");
    // t.print();
    // cout << t.contains("can") << endl;
    // t.preOrderTraversal();
    // t.postOrderTraversal();
    // t.deleteWord("");
    // cout << t.contains("car") << endl;
    // cout << t.contains("care") << endl;
    vector<string> arr = t.autoComplete("");
    for(string i: arr)
        cout << i << " ";
    cout << endl;
}
