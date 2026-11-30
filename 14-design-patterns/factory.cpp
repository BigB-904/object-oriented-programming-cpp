// Factory (creational): create objects without the caller naming their
// concrete class. Adding a new kind of object only changes the factory.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class Notification {
public:
    virtual ~Notification() = default;
    virtual void send(const std::string& message) const = 0;
};

class EmailNotification : public Notification {
public:
    void send(const std::string& message) const override { std::cout << "  [Email] " << message << '\n'; }
};

class SmsNotification : public Notification {
public:
    void send(const std::string& message) const override {
        std::cout << "  [SMS]   " << message.substr(0, 30) << (message.size() > 30 ? "..." : "") << '\n';
    }
};

class PushNotification : public Notification {
public:
    void send(const std::string& message) const override { std::cout << "  [Push]  " << message << '\n'; }
};

class NotificationFactory {
public:
    static std::unique_ptr<Notification> create(const std::string& channel) {
        if (channel == "email") return std::make_unique<EmailNotification>();
        if (channel == "sms") return std::make_unique<SmsNotification>();
        if (channel == "push") return std::make_unique<PushNotification>();
        throw std::invalid_argument("unknown channel '" + channel + "'");
    }
};

int main() {
    const std::string message = "Your assignment has been graded: 18/20";

    // The channel names could come from a settings file or user preferences
    for (std::string channel : {"email", "sms", "push", "pigeon"}) {
        try {
            std::unique_ptr<Notification> n = NotificationFactory::create(channel);
            n->send(message);  // the caller only knows about the Notification interface
        } catch (const std::invalid_argument& e) {
            std::cout << "  Error: " << e.what() << '\n';
        }
    }
    return 0;
}
