#include<bits/stdc++.h>
using namespace std;

class MessageSender {
public:
    virtual void sendMessage(string message) = 0;
    virtual ~MessageSender() = default;
};

class EmailSender : public MessageSender {
public:
    void sendMessage(string message) override {
        cout << "Email: " << message << endl;
    }
};

class SMSSender : public MessageSender {
public:
    void sendMessage(string message) override {
        cout << "SMS: " << message << endl;
    }
};
class Notification {
protected:
    MessageSender* sender;

public:
    Notification(MessageSender* s) : sender(s) {}

    virtual void notify(string message) = 0;
    virtual ~Notification() = default;
};

class Alert : public Notification {
public:
    Alert(MessageSender* s) : Notification(s) {}

    void notify(string message) override {
        sender->sendMessage("ALERT: " + message);
    }
};
// When you write:
// Reminder(MessageSender* s) {
// }
// C++ implicitly tries to call:
// Notification(); // Default constructor
// But that constructor doesn't exist.
// Therefore, compilation fails.
// Remember this rule:
// If a derived class's parent has no default constructor, you must explicitly initialize the parent using the constructor initializer list.

class Reminder : public Notification {
public:
    Reminder(MessageSender* s) : Notification(s) {}

    void notify(string message) override {
        sender->sendMessage("REMINDER: " + message);
    }
};

int main() {
    EmailSender email;
    SMSSender sms;

    Alert alert(&email);
    alert.notify("Server is down");

    Reminder reminder(&sms);
    reminder.notify("Meeting at 5 PM");
}

