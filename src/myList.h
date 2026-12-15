#ifndef _MYLIST_H_
#define _MYLIST_H_

template <typename T>
class myList
{
private:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value, Node* nextNode = nullptr) : data(value), next(nextNode) {}
    };


    Node* head;

public:
    myList() { head = nullptr; }
    ~myList() { clear(); }


	myList(const myList&) = delete;
	myList& operator=(const myList&) = delete;

	void push_front(const T& value) 
    {
        Node* newNode = new Node(value, head);
        head = newNode;
    }

    void push_back(const T& value) 
    {
        Node* newNode = new Node(value);

        if (empty()) 
        {
            head = newNode;
            return;
        }

        Node* current = head;

        while (current->next != nullptr) 
        {
            current = current->next;
        }

        current->next = newNode;
    }

	void pop_front()        // удаление первого элемента
    {
        if (empty())
            throw std::out_of_range("Cannot remove element from an empty list");

        Node* temp = head;
        head = head->next;
        delete temp;
    }

	bool empty() const { return head == nullptr; }

	void clear()            // очистка списка
    {
        while (head != nullptr) 
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

	void print() const
    {
        if (empty())
        {
            std::cout << "List is empty" << std::endl;
            return;
        }

        Node* current = head;

        while (current != nullptr) 
        {
            std::cout << current->data;

            if (current->next != nullptr)
                std::cout << " -> ";

            current = current->next;
        }
        std::cout << std::endl;
    }
};

#endif 