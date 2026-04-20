#include <iostream>
using namespace std;

// Cài đặt Binary Search Tree

// node
template<typename T>
struct node
{
    T data;
    node* left;
    node* right;

    node(T value) : data(value), left(nullptr), right(nullptr){
        data = value;
    };

};


// BINARY SEARCH TREE

template<typename T>
class BinarySearchTree
{
    private:
    node* root;

    public:
    // constructor
    BinarySearchTree() : root(nullptr){};

    // Thêm node con 
    void addNode(T value){
        node* newNode = new node(value);
        if(root == nullptr)
        {
            root = newNode;
        }
        else
        {
            while(true)
            {
            if(value == root->data)
            {
                delete newNode;
                break;
            }
            else if(value < root->data)
            {
                if(root->left == nullptr)
                {
                    root->left = newNode;
                    break;
                };
                root = root->left;
            }
            else
            {
                if(root->right == nullptr)
                {
                    root->right = newNode;
                    break;
                };
                root = root->right;
            }
            }
        }
    };
    
    // Thêm danh sách các node con
    void createBST()
    {
        int n;
        cout << "Kích thước BST: "; cin >> n;
        if(n < 0){
            throw invalid_argument("Lỗi: Dữ liệu nhập vào không hợp lệ.");
        }
        while(n > 0)
        {
            T value;
            cin >> value;
            addNode(value);
            n--;
        }
    };

    // Tìm kiếm một node
    node* searchNode(T value)
    {
        if(root == nullptr) return nullptr;

        node* tracing = root;
        while(true)
        {
            if(value == tracing->data)
            {
                return tracing;
            };
            else if(value < tracing->data)
            {
                if(tracing->left == nullptr)
                {
                    return nullptr;
                }
                tracing = tracing->left;
            }
            else
            {
                if(tracing->right == nullptr)
                {
                    return nullptr;
                };
                tracing = tracing->right;
            }
        };
        
    }

    // Tìm node thay thế - min value bên phải
    node* minNodeThayThe(node* root)
    {
        node* temp = root;
        while(temp != nullptr && temp->left != nullptr)
        {
            temp = temp->left;
        };
        return temp;
    };

    // Tìm node thay thế - max value bên trái
    node* maxNodeThayThe(node* root)
    {
        node* temp = root;
        while(temp != nullptr && temp->right != nullptr)
        {
            temp = temp->right;
        }
        return temp;
    };
    // Xóa 1 node con
    node* deleteNode(node* root,T value)
    {
        if(root == nullptr) return root;
        if(value < root->data)
        {
            root->left = deleteNode(root->left, value);
        }
        else if(value > root->data)
        {
            root->right = deleteNode(root->right, value);
        }
        else
        {
            // trường hợp 1 con và 0 con
            if(root->left == nullptr)
            {
                node* temp = root->right;
                delete root;
                return temp;
            }
            else if(root->right == nullptr)
            {
                node* temp = root->left;
                delete root;
                return temp;
            }
            // trường hợp 2 con
            else
            {
                node* nodeThayThe = minNodeThayThe(root->right);
                root->key = nodeThayThe->key;
                root->right = deleteNode(root->right, nodeThayThe->key);
            }
        };
    }
    // xóa cây
    void deleteBST(node* root)
    {
        if(root == nullptr) return;
        deleteBST(root->left);
        deleteBST(root->right);
        delete root;
    };

};