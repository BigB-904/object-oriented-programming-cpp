// Observer (behavioural): when one object changes, every subscriber is told.
// The subject knows nothing about its observers beyond a small interface.
// This is the idea behind event listeners, GUIs and publish/subscribe systems.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(double temperature, double humidity) = 0;
};

class WeatherStation {
    std::vector<Observer*> observers;

public:
    void subscribe(Observer* o) { observers.push_back(o); }
    void unsubscribe(Observer* o) { observers.erase(std::remove(observers.begin(), observers.end(), o), observers.end()); }

    void newReading(double temperature, double humidity) {
        std::cout << "Station reading: " << temperature << " C, " << humidity << "% humidity\n";
        for (Observer* o : observers) o->update(temperature, humidity);
    }
};

class PhoneDisplay : public Observer {
public:
    void update(double t, double h) override { std::cout << "  Phone:   " << t << " C | " << h << "%\n"; }
};

class HeatAlert : public Observer {
    double threshold;

public:
    explicit HeatAlert(double threshold) : threshold(threshold) {}
    void update(double t, double) override {
        if (t >= threshold) std::cout << "  ALERT:   heatwave warning, " << t << " C\n";
    }
};

class Statistics : public Observer {
    double sum = 0, minT = 1e9, maxT = -1e9;
    int count = 0;

public:
    void update(double t, double) override {
        sum += t;
        ++count;
        minT = std::min(minT, t);
        maxT = std::max(maxT, t);
        std::cout << "  Stats:   avg " << sum / count << ", min " << minT << ", max " << maxT << '\n';
    }
};

int main() {
    std::cout << std::fixed << std::setprecision(1);

    WeatherStation station;
    PhoneDisplay phone;
    HeatAlert alert(40);
    Statistics stats;

    station.subscribe(&phone);
    station.subscribe(&alert);
    station.subscribe(&stats);

    station.newReading(31.5, 60);
    station.newReading(42.0, 25);

    std::cout << "\n(phone unsubscribes)\n";
    station.unsubscribe(&phone);
    station.newReading(36.5, 40);
    return 0;
}
