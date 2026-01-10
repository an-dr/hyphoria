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

#include "hyphoria/CellConnection.hpp"
#include "hyphoria/Signal.hpp"


namespace hyphoria {


template <typename DataTypeId>
class HyphaBus {
    using Subscriber = CellSubscriberEndpoint<DataTypeId>;

    std::string name_;

protected:
    virtual auto postToBackend(
        const std::string &topic,
        const Signal<DataTypeId> &signal
    ) -> bool {
        std::println("{}: postToBackend(...) is not implemented!", name_);
        std::println(
            "{}: Signal - topic[{}] type[{}]", name_, signal.getTopic(), signal.getDataType()
        );

        return false;
    }

    virtual auto registerToBackend(
        std::unique_ptr<CellConnection<DataTypeId>> sub
    ) -> CellConnectionId {
        std::println("{}: registerToBackend(...) is not implemented!", name_);
        return 0;
    }

public:
    virtual ~HyphaBus() = default;
    explicit HyphaBus(
        std::string bus_name
    )
        : name_(std::move(bus_name)) {}
    auto post(
        const std::string &topic,
        const Signal<DataTypeId> &signal
    ) -> bool {
        std::println("Published to bus {}", name_);

        return postToBackend(topic, signal);
    }

    auto subscribe(
        const std::string &topic,
        Subscriber *sub
    ) -> CellConnectionId {
        std::println("Subscribed to topic {}", topic);
        // TODO: implement actual registration logic
        // For now, return a dummy handle
        return reinterpret_cast<CellConnectionId>(sub);
    }

    auto unsubscribe(
        CellConnectionId handle
    ) -> CellConnectionId {
        std::println("Unsubscribed handle {}", handle);
        return 0;
    }
};
}  // namespace hyphoria
