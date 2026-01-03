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
#include <string>

namespace hyphoria {

template <typename DataTypeId>
class Signal {

public:
    Signal(std::shared_ptr<const void> data,  //
           const size_t dataSize,             //
           DataTypeId dataTypeId,             //
           std::string topic,                 //
           const uint64_t timestamp)
        : data_(std::move(data)),    //
          dataSize_(dataSize),       //
          dataType_(dataTypeId),     //
          topic_(std::move(topic)),  //
          timestamp_(timestamp) {}

    auto getTopic() const -> std::string { return topic_; }
    auto getDataType() const -> DataTypeId { return dataType_; }

private:
    std::shared_ptr<const void> data_;
    size_t dataSize_ = 0;
    DataTypeId dataType_;

    std::string topic_;
    uint64_t timestamp_ = 0;
};

}  // namespace hyphoria
