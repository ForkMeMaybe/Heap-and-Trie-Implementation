#include <iostream>
#include <vector>

using namespace std;

void heapify(vector<int> &arr, int ind) {
    int larger_ind = ind;

    int left_child_ind = (ind * 2) + 1;
    if(left_child_ind < arr.size() && arr[larger_ind] < arr[left_child_ind])
        larger_ind = left_child_ind;

    int right_child_ind = (ind * 2) + 2;
    if(right_child_ind < arr.size() && arr[larger_ind] < arr[right_child_ind])
        larger_ind = right_child_ind;

    if(ind == larger_ind)
        return ;

    swap(arr[ind], arr[larger_ind]);
    heapify(arr, larger_ind);
}

void heapify(vector<int> &arr) {
    // to optimize heapify
    // 1: since half of the nodes in the tree are leaf nodes which dont have childs, we start from the last parent node.
    // 2: we start heapifying from the last parent node, because then we will have fewer recursions. 
    // reason is if you are already at the maixum depth you can't go below it, 
    // so if you do this the nodes in lower depth won't have to be bubbled down much w.r.t before.

    int last_parent_node_ind = (arr.size() / 2) - 1;

    for(int i = last_parent_node_ind; i >= 0; i--)
        heapify(arr, i);
}

int main() {
    vector<int> arr = {5, 3, 8, 4, 1, 2};
    heapify(arr);

    for(int i: arr)
        cout << i << " ";
    cout << endl;
}
