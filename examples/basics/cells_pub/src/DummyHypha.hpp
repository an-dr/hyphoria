// *************************************************************************
//
// Copyright (c) 2025 Andrei Gramakov. All rights reserved.
//
// site:    https://agramakov.me
// e-mail:  mail@agramakov.me
//
// *************************************************************************

#pragma once
#include <print>
#include "hyphoria/HyphaBase.hpp"


using namespace hyphoria;


template <typename TypeId>
class DummyHypha : public HyphaBase<TypeId> {

private:
    std::string name_;

public:
    DummyHypha(
        std::string const &name
    )
        : name_(std::move(name)) {
        std::println("[{}] Constructed", name_);
    }
    ~DummyHypha() override { std::println("[{}] Destroyed", name_); }

    auto start() -> bool override {
        std::println("[{}] Started", name_);
        return true;
    }

    auto stop() -> bool override {
        std::println("[{}] Stoped", name_);
        return true;
    }

    auto send(
        const SignalBase<TypeId> &message
    ) -> bool override {
        std::println("[{}] Sent message with topic {}", name_, message.getTopic());
        return true;
    }

    auto receive(
        ms timeout
    ) -> std::optional<SignalBase<TypeId>> override {
        std::println("[{}] Received", name_);
        return std::nullopt;
    }

    auto subscribe(
        std::string topic,
        handlerFunction<TypeId> handler
    ) -> bool override {
        std::println("[{}] Started", name_);
        return true;
    }
};
