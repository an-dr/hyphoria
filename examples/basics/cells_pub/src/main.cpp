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

#include <cstdio>
#include <memory>
#include <string>
#include "hyphoria/CellPublisherEndpoint.hpp"
#include "hyphoria/CellSubscriberEndpoint.hpp"
#include "hyphoria/HyphaBus.hpp"

using namespace hyphoria;

// ============================================================================
// Main
// ============================================================================

auto main(
    int argc,
    char *argv[]
) -> int {

    HyphaBus<int> h1("Bus1");
    HyphaBus<int> h2("Bus2");

    CellPublisherEndpoint<int> c1;

    c1.connect(h1);
    c1.connect(h2);

    auto data = std::make_shared<int>(123);
    c1.publish("Cell 1 Topic", 1, data, sizeof(int));

    return 0;
}
