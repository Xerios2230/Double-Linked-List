#include <iostream>
#include <string>
using namespace std;

template <typename T>
class List
{
private:
    struct Node
    {
        T data;
        Node* next;
        Node* prev;
        Node(T value) : data(value), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
    int size;

public:
    List() : head(nullptr), tail(nullptr), size(0) {}

    List(const List& other) : head(nullptr), tail(nullptr), size(0)
    {
        Node* temp = other.head;
        while (temp)
        {
            push_back(temp->data);
            temp = temp->next;
        }
    }

    ~List()
    {
        while (head)
            pop_front();
    }

    void push_front(T value)
    {
        Node* node = new Node(value);
        if (!head)
            head = tail = node;
        else
        {
            node->next = head;
            head->prev = node;
            head = node;
        }
        size++;
    }

    void push_back(T value)
    {
        Node* node = new Node(value);
        if (!tail)
            head = tail = node;
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        size++;
    }

    void pop_front()
    {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        size--;
    }

    void pop_back()
    {
        if (!tail) return;
        Node* temp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        size--;
    }

    void insert(int pos, T value)
    {
        if (pos <= 0)
        {
            push_front(value);
            return;
        }
        if (pos >= size)
        {
            push_back(value);
            return;
        }

        Node* temp = head;
        for (int i = 0; i < pos - 1; i++)
            temp = temp->next;

        Node* node = new Node(value);
        node->next = temp->next;
        node->prev = temp;
        temp->next->prev = node;
        temp->next = node;
        size++;
    }

    void remove(int pos)
    {
        if (pos < 0 || pos >= size) return;
        if (pos == 0)
        {
            pop_front();
            return;
        }
        if (pos == size - 1)
        {
            pop_back();
            return;
        }

        Node* temp = head;
        for (int i = 0; i < pos; i++)
            temp = temp->next;

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp;
        size--;
    }

    void print()
    {
        Node* temp = head;
        while (temp)
        {
            cout << temp->data << endl;
            temp = temp->next;
        }
    }
};

struct Vagon
{
    int number;
    int seats;
    int passengers;

    Vagon(int n = 0, int s = 0, int p = 0) : number(n), seats(s), passengers(p) {}
};

ostream& operator<<(ostream& os, const Vagon& v)
{
    os << "Vagon #" << v.number << " Seats: " << v.seats << " Passengers: " << v.passengers;
    return os;
}

class Train
{
private:
    string model;
    int countVagons;
    List<Vagon> vagons;

public:
    Train() : model("Unknown"), countVagons(0) {}

    Train(string m) : model(m), countVagons(0) {}

    Train(const Train& other)
    {
        model = other.model;
        countVagons = other.countVagons;
        vagons = other.vagons;
    }

    void addFront(Vagon v)
    {
        vagons.push_front(v);
        countVagons++;
    }

    void addBack(Vagon v)
    {
        vagons.push_back(v);
        countVagons++;
    }

    void removeFront()
    {
        vagons.pop_front();
        if (countVagons > 0) countVagons--;
    }

    void removeBack()
    {
        vagons.pop_back();
        if (countVagons > 0) countVagons--;
    }

    void insertAt(int pos, Vagon v)
    {
        vagons.insert(pos, v);
        countVagons++;
    }

    void removeAt(int pos)
    {
        vagons.remove(pos);
        if (countVagons > 0) countVagons--;
    }

    void Show()
    {
        cout << "Model: " << model << endl;
        cout << "Vagons count: " << countVagons << endl;
        vagons.print();
    }
};

int main()
{
    Train t("Hyundai");

    t.addBack(Vagon(1, 50, 40));
    t.addBack(Vagon(2, 60, 55));
    t.addFront(Vagon(0, 40, 30));

    t.Show();
    cout << endl;

    t.insertAt(1, Vagon(5, 70, 60));
    t.Show();
    cout << endl;

    t.removeAt(2);
    t.Show();
    cout << endl;

    t.removeFront();
    t.removeBack();

    t.Show();

}