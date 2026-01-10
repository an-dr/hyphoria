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

#include <memory>
#include <print>
#include <vector>

#include "hyphoria/HyphaBus.hpp"
#include "hyphoria/Signal.hpp"

namespace hyphoria {

template <typename DataTypeId>
class CellPublisherEndpoint {
    std::vector<HyphaBus<DataTypeId> *> buses;

public:
    auto connect(
        HyphaBus<DataTypeId> &hypha
    ) -> bool {
        buses.push_back(&hypha);
        return true;
    }

    auto publish(
        const std::string &topic,
        DataTypeId dataId,
        std::shared_ptr<void> data,
        size_t size
    ) -> void {

        // Make a signal
        Signal<DataTypeId> signal(data, size, dataId, topic, 0);

        // Send to all hyphaBuses
        for (auto *bus : buses) {
            bus->post(topic, signal);  // ref_count++ for each bus
        }
    }
};

}  // namespace hyphoria
