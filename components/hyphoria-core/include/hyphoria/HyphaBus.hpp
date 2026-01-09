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
#include <unordered_map>
#include <utility>

#include "hyphoria/Signal.hpp"


namespace hyphoria {

using SubscriptionHandle = size_t;

// Forwards
template <typename DataTypeId>
class CellSubscriberEndpoint;

template <typename DataTypeId>
class HyphaBus;

template <typename DataTypeId>
class Subscription {


public:
    HyphaBus<DataTypeId> *bus_;
    SubscriptionHandle handle_;
    std::string topic_;

    Subscription(HyphaBus<DataTypeId> &bus, const std::string &topic,
                 CellSubscriberEndpoint<DataTypeId> *sub)
        : bus_(&bus), handle_(bus.subscribe(topic, sub)), topic_(topic) {}

    ~Subscription() { bus_->unsubscribe(handle_); }

    // Non-copyable, movable
};

template <typename DataTypeId>
class HyphaBus {
    using Subscriber = CellSubscriberEndpoint<DataTypeId>;

    std::string name_;

protected:
    virtual auto postToBackend(const std::string &topic, const Signal<DataTypeId> &signal) -> bool {
        std::println("{}: postToBackend(...) is not implemented!", name_);
        std::println("{}: Signal - topic[{}] type[{}]", name_, signal.getTopic(),
                     signal.getDataType());

        return false;
    }

    virtual auto registerToBackend(std::unique_ptr<Subscription<DataTypeId>> sub)
        -> SubscriptionHandle {
        std::println("{}: registerToBackend(...) is not implemented!", name_);
        return 0;
    }

public:
    virtual ~HyphaBus() = default;
    explicit HyphaBus(std::string bus_name) : name_(std::move(bus_name)) {}

    auto post(const std::string &topic, const Signal<DataTypeId> &signal) -> bool {
        std::println("Published to bus {}", name_);
        return postToBackend(topic, signal);
    }

    auto subscribe(const std::string& topic, Subscriber* sub) -> SubscriptionHandle {
        std::println("Subscribed to topic {}", topic);
        // TODO: implement actual registration logic
        // For now, return a dummy handle
        return reinterpret_cast<SubscriptionHandle>(sub);
    }

    auto unsubscribe(SubscriptionHandle handle) -> SubscriptionHandle {
        std::println("Unsubscribed handle {}", handle);
        return 0;
    }
};
}  // namespace hyphoria
