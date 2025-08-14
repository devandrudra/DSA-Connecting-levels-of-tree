#include<iostream>
using namespace std;
#include<queue>

struct node
{
    int data;
    node* left = NULL;
    node* right = NULL;
    node* nextright = NULL;
    node(int data)
    {
        this -> data = data;
    }
};

class ConnectLevelOfTree
{
    public:
    node* construction()
    {
        string x;
        cout << "enter the number(q for quit): " << endl;
        cin >> x;
        if(x == "q")
        {
            return NULL;
        }
        node* newnode = new node(stoi(x));
        newnode -> left = construction();
        newnode -> right = construction();
        return newnode;
    }

    void inorder(node* head)
    {
        if(head == NULL) return;
        inorder(head -> left);
        cout << head -> data << ' ';
        inorder(head -> right);
    }

    void ConnectLevelsUsingLevel(node* head)
    {
        queue<node*> q;
        q.push(head);
        while(!q.empty())
        {
            for(int i = 0; i < q.size() - 1; i++)
            {
                node* temp = q.front();
                if(temp -> left) q.push(temp -> left);
                if(temp -> right) q.push(temp -> right);
                q.pop();
                temp -> nextright = q.front();
            }
            node* temp = q.front();
            q.pop();
            if(temp -> left) q.push(temp -> left);
            if(temp -> right) q.push(temp -> right);
        }
    }

    void ConnectLevelsUsingPreorderTraversal(node* head) // For Complete Binary Tree(ONly)
    {
        if(head == NULL) return;
        if(head -> left) head -> left -> nextright = head -> right;
        if(head -> right)
        {
            head -> nextright? head -> right -> nextright = head -> nextright -> left : head -> right -> nextright = NULL;
        }
        ConnectLevelsUsingPreorderTraversal(head -> left);
        ConnectLevelsUsingPreorderTraversal(head -> right);
    }
};

int main()
{
    ConnectLevelOfTree obj;
    node* head = obj.construction();
    obj.inorder(head);
    obj.ConnectLevelsUsingPreorderTraversal(head);
    cout << head -> left -> nextright -> data << endl;
    cout << head -> left -> nextright -> data << endl;
    cout << head -> left -> right -> nextright -> data << endl;
    return 0;
}