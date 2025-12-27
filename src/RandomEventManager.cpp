#include "RandomEventManager.hpp"
#include "Ville.hpp"
#include <chrono>
#include <iostream>

RandomEventManager::RandomEventManager(float intervalSeconds)
    : rng((unsigned)std::chrono::high_resolution_clock::now().time_since_epoch().count()),
      eventIntervalSec(intervalSeconds),
      lastEventTime(0.f)
{
    eventClock.restart();
}

RandomEventType RandomEventManager::tryTrigger() {
    float t = eventClock.getElapsedTime().asSeconds();
    if (t - lastEventTime < eventIntervalSec) return RandomEventType::NONE;

    lastEventTime = t;

    // 20% chance to get an event when interval elapses
    std::uniform_int_distribution<int> dice(1, 100);
    int roll = dice(rng);
    if (roll <= 20) {
        // pick which event: weighed choices
        std::uniform_int_distribution<int> pick(1, 5);
        int which = pick(rng);
        switch (which) {
            case 1: return RandomEventType::PIGEONS;
            case 2: return RandomEventType::POWER_OUTAGE;
            case 3: return RandomEventType::GARDENERS_STRIKE;
            case 4: return RandomEventType::TRANSPORT_BLOCK;
            case 5: return RandomEventType::SNOWSTORM;
        }
    }
    return RandomEventType::NONE;
}

void RandomEventManager::applyEvent(RandomEventType ev, Ville& ville) {
    if (ev == RandomEventType::NONE) return;

    std::cout << "[Event] ";
    switch (ev) {
        case RandomEventType::PIGEONS:
            std::cout << "Giant pigeons invaded! -15% satisfaction.\n";
            ville.modifySatisfactionPercent(-15);
            break;
        case RandomEventType::POWER_OUTAGE:
            std::cout << "Power outage! +50% electricity consumption for this cycle.\n";
            ville.applyTemporaryElectricityMultiplier(1.5f, 1, ville.getCycle());
            break;
        case RandomEventType::GARDENERS_STRIKE:
            std::cout << "Gardeners strike! Parks have half effect and -20% satisfaction.\n";
            ville.modifySatisfactionPercent(-20);
            ville.applyParkEffectMultiplier(0.5f, /*durationCycles*/3);
            break;
        case RandomEventType::TRANSPORT_BLOCK:
            std::cout << "Transport blocked! Satisfaction drops heavily.\n";
            ville.modifySatisfactionPercent(-30);
            break;
        case RandomEventType::SNOWSTORM:
            std::cout << "Snowstorm! Factories disabled for a cycle and people grumpy.\n";
            ville.disableFactoriesForCycles(1);
            ville.modifySatisfactionPercent(-10);
            break;
        default:
            break;
    }
}
