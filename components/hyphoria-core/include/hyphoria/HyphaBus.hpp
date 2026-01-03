// *************************************************************************
//
// Copyright (c) 2026 Andrei Gramakov. All rights reserved.
//
// This file is licensed under the terms of the MIT license.
// For a copy, see: https://opensource.org/licenses/MIT
//
// site:    https://agramakov.me
// e-mail:  mail@agramakov.me
//
// *************************************************************************

#pragma once

#include <print>
#include <string>
#include <utility>
#include "hyphoria/Signal.hpp"


namespace hyphoria {

template <typename DataTypeId>
class HyphaBus {
    std::string name_;

protected:
    virtual auto postToBackend(const std::string &topic, const Signal<DataTypeId> &signal) -> bool {
        std::println("{}: postToBackend(...) is not implemented!", name_);
        std::println("{}: Signal - topic[{}] type[{}]", name_, signal.getTopic(),
                     signal.getDataType());

        return false;
    }

public:
    explicit HyphaBus(std::string bus_name) : name_(std::move(bus_name)) {}

    auto post(const std::string &topic, const Signal<DataTypeId> &signal) -> bool {
        std::println("Published to bus {}", name_);
        return postToBackend(topic, signal);
    }
};
}  // namespace hyphoria
