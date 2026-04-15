#pragma once
#include "GameState.hpp"
#include <vector>
#include <memory>
#include <functional>

class StateManager {
public:
    void pushState(std::unique_ptr<GameState> state) {
        mPendingPush = std::move(state);
        mPendingAction = Action::Push;
    }

    void popState() {
        mPendingAction = Action::Pop;
    }

    void clearAndPush(std::unique_ptr<GameState> state) {
        mPendingPush = std::move(state);
        mPendingAction = Action::ClearAndPush;
    }

    void applyPending() {
        switch (mPendingAction) {
            case Action::Push:
                if (mPendingPush)
                    mStates.push_back(std::move(mPendingPush));
                break;
            case Action::Pop:
                if (!mStates.empty())
                    mStates.pop_back();
                break;
            case Action::ClearAndPush:
                mStates.clear();
                if (mPendingPush)
                    mStates.push_back(std::move(mPendingPush));
                break;
            case Action::None:
                break;
        }
        mPendingAction = Action::None;
    }

    GameState* currentState() {
        if (mStates.empty()) return nullptr;
        return mStates.back().get();
    }

    bool empty() const { return mStates.empty(); }

private:
    enum class Action { None, Push, Pop, ClearAndPush };
    std::vector<std::unique_ptr<GameState>> mStates;
    std::unique_ptr<GameState> mPendingPush;
    Action mPendingAction = Action::None;
};
