#ifndef _MYLIST_H_
#define _MYLIST_H_

#include <iostream>
#include <stdexcept>
#include <utility>
#include <unordered_set>

template <typename T>
class myList
{   
private:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value, Node* nextNode = nullptr): data(value), next(nextNode) {}                                  // конструктор копирования значения

        Node(T&& value, Node* nextNode = nullptr): data(std::move(value)), next(nextNode) {}                          // конструктор перемещения значения
    };

    Node* head;

public:
    class iterator
    {
    private:
        Node* current_ = nullptr;
        friend class myList<T>;

    public:
        iterator() = default;
        explicit iterator(Node* current) : current_(current) {}

        T& operator*() const
        {
            return current_->data;
        }

        T* operator->() const
        {
            return &(current_->data);
        }

        iterator& operator++()              // префиксный инкремент: ++it  
        {
            current_ = current_->next;
            return *this;
        }
    
        iterator operator++(int)            // постфиксный инкремент: it++
        {
            iterator copy(*this);
            ++(*this);
            return copy;
        }

        friend bool operator==(const iterator& first, const iterator& second)
        {
            return first.current_ == second.current_;
        }

        friend bool operator!=(const iterator& first, const iterator& second)
        {
            return first.current_ != second.current_;
        }
    };

    iterator begin() { return iterator(head); }

    iterator end() { return iterator(nullptr); }

    myList() noexcept { head = nullptr; }
    ~myList() noexcept { clear(); }

    myList(const myList& other): head(nullptr) 
    {
        Node* tail = nullptr;  // указатель на узел

        try   // на случай если не хватит память при создании узла списка
        {
            Node* current = other.head;

            while (current != nullptr) {
                Node* newNode = new Node(current->data);

                if (head == nullptr)
                    head = newNode;     
                else
                    tail->next = newNode;    // указываем, что поле некс теперь должно хранить адрес следующего узла

                tail = newNode;
                current = current->next;
            }
        }
        catch (...) 
        {
            clear();
            throw;
        }
    }

    myList& operator=(const myList& other) 
    {
        if (this != &other) 
        {
            myList temp(other);
            swap(temp);
        }

        return *this;
    }

    myList(myList&& other) noexcept: head(other.head) { other.head = nullptr; }

    myList& operator=(myList&& other) noexcept 
    {
        if (this != &other) 
        {
            clear();

            head = other.head;
            other.head = nullptr;
        }

        return *this;
    }

    void swap(myList& other) noexcept 
    {
        std::swap(head, other.head);
    }


	void push_front(const T& value) 
    {
        Node* newNode = new Node(value, head);
        head = newNode;
    }

    void push_front(T&& value) 
    {
        Node* newNode = new Node(std::move(value), head);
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

    void push_back(T&& value) 
    {
        Node* newNode = new Node(std::move(value));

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

    iterator erase_after(iterator prev)     // связь узлов после удаления 
    {
        if (prev.current_ == nullptr || prev.current_->next == nullptr)
            throw std::out_of_range("No element to erase after this iterator");


        Node* temp = prev.current_->next;
        prev.current_->next = temp->next;
        delete temp;

        return iterator(prev.current_->next);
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

    void removeDuplicates()
    {
        std::unordered_set<T> seen;

        iterator prev = begin();
        if (prev == end())
            return;

        seen.insert(*prev);

        iterator current = prev;
        current++;

        while (current != end())
        {
            auto result = seen.insert(*current);

            if (!result.second)
                current = erase_after(prev);
            else
            {
                prev = current;
                current++;
            }
        }
    }
};

#endif 