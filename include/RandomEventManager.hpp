#pragma once
#include <functional>
#include <random>
#include <SFML/System.hpp>

enum class RandomEventType {
    NONE,
    PIGEONS,
    POWER_OUTAGE,
    GARDENERS_STRIKE,
    TRANSPORT_BLOCK,
    SNOWSTORM
};

class Ville; // forward

class RandomEventManager {
private:
    std::mt19937 rng;
    sf::Clock eventClock;
    float eventIntervalSec; // frequency of checking for events
    float lastEventTime;

public:
    RandomEventManager(float intervalSeconds = 10.f);

    // returns an event type if triggered; NONE otherwise
    RandomEventType tryTrigger();

    // apply event effects to the city (Ville)
    void applyEvent(RandomEventType ev, Ville& ville);
};
