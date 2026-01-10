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

#include <expected>
#include <functional>
#include <memory>
#include <vector>
#include "hyphoria/HyphaBus.hpp"
#include "hyphoria/Signal.hpp"

namespace hyphoria {

template <typename DataTypeId>
class CellSubscriberEndpoint {

    using HandlerFunction = std::function<void(const Signal<DataTypeId> &)>;
    std::unordered_map<DataTypeId, HandlerFunction> handlers_;
    std::vector<std::unique_ptr<CellConnection<DataTypeId>>> subscriptions_;


    std::vector<HyphaBus<DataTypeId> *> buses; // for unsubscribibg

public:
    template <auto TypeId, typename T>
    auto registerHandler(
        auto &&handler
    ) -> void {
        // Create wrapper that extracts typed data from Signal and calls user's handler
        // Forward - to avoid copying
        HandlerFunction wrapper = [userHandler = std::forward<decltype(handler)>(handler)](
                                      const Signal<DataTypeId> &signal
                                  ) -> auto {
            // Cast void* to actual type
            const T *typedData = static_cast<const T *>(signal.getData());

            // Call user's handler with typed data
            userHandler(*typedData);
        };

        handlers_[TypeId] = std::move(wrapper);
    }

    auto onEvent(
        const Signal<DataTypeId> &signal
    ) -> std::expected<void, std::string_view> {
        auto it = handlers_.find(signal.getDataType());
        if (it == handlers_.end()) {
            return std::unexpected("No handler registered");
        }
        it->second(signal);
        return {};
    }

    auto connect(
        HyphaBus<DataTypeId> &bus,
        std::string topic
    ) -> void {
        auto subscription = std::make_unique<CellConnection<DataTypeId>>(bus, topic, this);
        subscriptions_.push_back(std::move(subscription));
    }
};

}  // namespace hyphoria
