#pragma once
#include <stack>
#include <memory>
#include "GameState.hpp"

class StateManager {
private:
    std::stack<std::unique_ptr<GameState>> states;

public:
    StateManager() = default;

    // Push a new state
    void push(std::unique_ptr<GameState> state) {
        states.push(std::move(state));
    }

    // Remove the current state
    void pop() {
        if (!states.empty())
            states.pop();
    }

    // Access the current state
    GameState* current() {
        if (states.empty()) return nullptr;
        return states.top().get();
    }

    // Check whether there is a state running
    bool empty() const {
        return states.empty();
    }
};
