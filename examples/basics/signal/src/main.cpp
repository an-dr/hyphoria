// *************************************************************************
//
// Copyright (c) 2025 Andrei Gramakov. All rights reserved.
//
// This file is licensed under the terms of the MIT license.
// For a copy, see: https://opensource.org/licenses/MIT
//
// site:    https://agramakov.me
// e-mail:  mail@agramakov.me
//
// *************************************************************************

#include <memory>
#include <print>
#include <string>
#include "hyphoria/Signal.hpp"

using namespace hyphoria;

struct MyData {
    int val;
    std::string tag;
};

enum class EventType {
    MessageOne,
    MessageTwo,
};

struct EventOne {
    int var;
    std::string message;
};

struct EventTwo {
    long longVar;
};


auto main(
    int argc,
    char *argv[]
) -> int {
    std::println("Hyphoria Test Application");

    const auto m1 = std::make_shared<EventOne>(1, "Hello");
    const auto m2 = std::make_shared<EventTwo>(1234567890);

    auto s1 = Signal<EventType>(m1, 10, EventType::MessageOne, "Topic 1", 123);
    auto s2 = Signal<EventType>(m2, 20, EventType::MessageTwo, "Topic 2", 124);

    return 0;
}
