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


namespace hyphoria {


// Forwards
template <typename DataTypeId>
class CellSubscriberEndpoint;

template <typename DataTypeId>
class CellPublisherEndpoint;

template <typename DataTypeId>
class HyphaBus;


using CellConnectionId = size_t;

enum class CellConnectionType {
    Publishing,
    Subscribing,
};

template <typename DataTypeId>
class CellConnection {

public:
    HyphaBus<DataTypeId> *bus_;
    CellConnectionType type_;
    CellConnectionId id_;
    std::string topic_;

    CellConnection(
        HyphaBus<DataTypeId> &bus,
        CellSubscriberEndpoint<DataTypeId> *sub,
        const std::string &topic
    )
        : bus_(&bus)
        , type_(CellConnectionType::Subscribing)
        , id_(bus.subscribe(topic, sub))
        , topic_(topic) {}

    ~CellConnection() { bus_->unsubscribe(id_); }

    CellConnection(
        HyphaBus<DataTypeId> &bus,
        CellPublisherEndpoint<DataTypeId> *pub
    )
        : bus_(&bus)
        , type_(CellConnectionType::Publishing)
        , id_(bus.add_publisher(pub)) {}
};


}  // namespace hyphoria
