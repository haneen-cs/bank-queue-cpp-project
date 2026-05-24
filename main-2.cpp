#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <cmath>

using namespace sf;
using namespace std;

class Customer {

public:

    int id;
    string name;
    int arrivalTime;
    int serviceTime;
    int priority;

    RectangleShape box;
    Text text;
    Vector2f targetPos;

    Customer() {

        id = 0;
        name = "";
        arrivalTime = 0;
        serviceTime = 0;
        priority = 1;
    }

    Customer(int i, string n, int a, int s, int p = 1) {

        id = i;
        name = n;
        arrivalTime = a;
        serviceTime = s;
        priority = p;

        box.setSize(Vector2f(50, 50));

        if (priority == 2)
            box.setFillColor(Color::Yellow);
        else
            box.setFillColor(Color::Blue);

        box.setPosition(50, 300);

        targetPos = Vector2f(50, 300);
    }
};

class Node {

public:

    Customer data;
    Node* next;

    Node(Customer c) {

        data = c;
        next = NULL;
    }
};

class Queue {

private:

    Node* front;
    Node* rear;
    int count;

public:

    Queue() {

        front = rear = NULL;
        count = 0;
    }

    bool isEmpty() {

        return front == NULL;
    }

    int size() {

        return count;
    }

    void enqueue(Customer c) {

        Node* newNode = new Node(c);

        if (isEmpty()) {

            front = rear = newNode;
            count++;
            return;
        }

        if (c.priority > front->data.priority) {

            newNode->next = front;
            front = newNode;

            count++;
            return;
        }

        Node* current = front;

        while (current->next != NULL &&
            current->next->data.priority >= c.priority) {

            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;

        if (newNode->next == NULL)
            rear = newNode;

        count++;
    }

    Customer dequeue() {

        if (isEmpty()) {

            cout << "Queue Empty!\n";
            return Customer();
        }

        Node* temp = front;

        Customer c = front->data;

        front = front->next;

        if (front == NULL)
            rear = NULL;

        delete temp;

        count--;

        return c;
    }

    Customer* peek() {

        if (isEmpty())
            return NULL;

        return &front->data;
    }

    Node* getFront() {

        return front;
    }
};

int main() {

    srand(time(0));

    RenderWindow window(VideoMode(1000, 650),
        "Smart Bank Queue System");

    Font font;

    if (!font.loadFromFile("arial.ttf")) {

        cout << "Font not found!\n";
        return -1;
    }

    Queue waitingQueue;

    int currentTime = 0;
    int totalServed = 0;
    int totalWaitingTime = 0;

    bool running = false;

    RectangleShape startBtn(Vector2f(150, 45));

    startBtn.setPosition(40, 20);
    startBtn.setFillColor(Color::Green);

    Text startText("Start / Pause", font, 18);

    startText.setPosition(50, 28);
    startText.setFillColor(Color::Black);

    RectangleShape addBtn(Vector2f(150, 45));

    addBtn.setPosition(220, 20);
    addBtn.setFillColor(Color::Cyan);

    Text addText("Add Customer", font, 18);

    addText.setPosition(235, 28);
    addText.setFillColor(Color::Black);

    RectangleShape server(Vector2f(120, 120));

    server.setPosition(820, 250);
    server.setFillColor(Color::Red);

    Text serverText("SERVER", font, 22);

    serverText.setPosition(835, 380);
    serverText.setFillColor(Color::Black);

    bool serving = false;

    Customer currentCustomer;

    float serviceTimer = 0;

    Clock clock;

    while (window.isOpen()) {

        float dt = clock.restart().asSeconds();

        Event event;

        while (window.pollEvent(event)) {

            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed) {

                Vector2i mouse =
                    Mouse::getPosition(window);

                if (startBtn.getGlobalBounds()
                    .contains(mouse.x, mouse.y)) {

                    running = !running;
                }

                if (addBtn.getGlobalBounds()
                    .contains(mouse.x, mouse.y)) {

                    int id = rand() % 1000;

                    int priority = (rand() % 5 == 0)
                        ? 2 : 1;

                    int serviceTime =
                        (rand() % 5) + 2;

                    Customer c(
                        id,
                        "Customer",
                        currentTime,
                        serviceTime,
                        priority
                    );

                    c.text.setFont(font);

                    c.text.setString(
                        to_string(c.id));

                    c.text.setCharacterSize(16);

                    c.text.setFillColor(Color::White);

                    waitingQueue.enqueue(c);
                }
            }
        }

        Node* temp = waitingQueue.getFront();

        int index = 0;

        while (temp != NULL) {

            if (!(serving &&
                temp->data.id ==
                currentCustomer.id)) {

                temp->data.targetPos =
                    Vector2f(
                        60 + index * 70,
                        320
                    );
            }

            index++;

            temp = temp->next;
        }

        if (running &&
            !serving &&
            !waitingQueue.isEmpty()) {

            currentCustomer =
                waitingQueue.dequeue();

            currentCustomer.targetPos =
                server.getPosition();

            serving = true;

            serviceTimer =
                currentCustomer.serviceTime;

            int waitingTime =
                currentTime -
                currentCustomer.arrivalTime;

            if (waitingTime < 0)
                waitingTime = 0;

            totalWaitingTime +=
                waitingTime;
        }

        if (serving) {

            Vector2f pos =
                currentCustomer.box.getPosition();

            Vector2f dir =
                currentCustomer.targetPos - pos;

            float length =
                sqrt(dir.x * dir.x +
                    dir.y * dir.y);

            if (length != 0) {

                dir /= length;
            }

            float speed = 250 * dt;

            if (length > 2) {

                currentCustomer.box.move(
                    dir * speed
                );
            }

            currentCustomer.text.setPosition(
                currentCustomer.box.getPosition().x + 12,
                currentCustomer.box.getPosition().y + 12
            );

            serviceTimer -= dt;

            if (serviceTimer <= 0) {

                serving = false;

                totalServed++;

                currentTime +=
                    currentCustomer.serviceTime;
            }
        }

        temp = waitingQueue.getFront();

        while (temp != NULL) {

            Vector2f pos =
                temp->data.box.getPosition();

            Vector2f dir =
                temp->data.targetPos - pos;

            float length =
                sqrt(dir.x * dir.x +
                    dir.y * dir.y);

            if (length != 0)
                dir /= length;

            float speed = 250 * dt;

            if (length > 2) {

                temp->data.box.move(
                    dir * speed
                );
            }

            temp->data.text.setPosition(
                temp->data.box.getPosition().x + 12,
                temp->data.box.getPosition().y + 12
            );

            temp = temp->next;
        }

        window.clear(Color(240, 240, 240));

        window.draw(startBtn);
        window.draw(startText);

        window.draw(addBtn);
        window.draw(addText);

        window.draw(server);
        window.draw(serverText);

        temp = waitingQueue.getFront();

        while (temp != NULL) {

            window.draw(temp->data.box);
            window.draw(temp->data.text);

            temp = temp->next;
        }

        if (serving) {

            window.draw(currentCustomer.box);
            window.draw(currentCustomer.text);
        }

        Text stats("", font, 20);

        string avgText = "0";

        if (totalServed > 0) {

            avgText =
                to_string(
                    totalWaitingTime /
                    totalServed
                );
        }

        stats.setString(

            "Customers Waiting: " +
            to_string(waitingQueue.size()) +

            "\nCustomers Served: " +
            to_string(totalServed) +

            "\nCurrent Time: " +
            to_string(currentTime) +

            "\nAverage Waiting Time: " +
            avgText + " mins"

        );

        stats.setPosition(40, 500);

        stats.setFillColor(Color::Black);

        window.draw(stats);

        Text legend(
            "Blue = Normal | Yellow = VIP",
            font,
            18
        );

        legend.setPosition(650, 30);

        legend.setFillColor(Color::Black);

        window.draw(legend);

        window.display();
    }

    return 0;
}