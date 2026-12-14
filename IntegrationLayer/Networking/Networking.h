// Networking.h
#pragma once

#include "pch.h"
#include "LoggerSingleton.h"

class Networking {
public:
    enum class INTERNET_STATUS {
        CONNECTED,
        DISCONNECTED,
        CONNECTED_TO_LOCAL,
        CONNECTION_ERROR
    };

    INTERNET_STATUS isConnectedToInternet() const;
    bool networkConnection_QuickMode() const;
    bool networkConnection_AdvancedMode() const;
};