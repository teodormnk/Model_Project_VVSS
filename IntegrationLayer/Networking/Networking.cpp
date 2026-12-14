#include "Networking.h"

#ifdef _WIN32
#include <Windows.h>
#include <netlistmgr.h>
#include <wininet.h>
#elif defined(__APPLE__)
#include <SystemConfiguration/SystemConfiguration.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#endif

#if defined(__APPLE__)
namespace {
std::optional<bool> hasInternetRoute()
{
    auto reachability =
        SCNetworkReachabilityCreateWithName(nullptr, "www.apple.com");
    if (!reachability)
        return std::nullopt;

    SCNetworkReachabilityFlags flags{};
    const bool gotFlags =
        SCNetworkReachabilityGetFlags(reachability, &flags);
    CFRelease(reachability);

    if (!gotFlags)
        return std::nullopt;

    const bool reachable =
        (flags & kSCNetworkReachabilityFlagsReachable) != 0;
    const bool connectionRequired =
        (flags & kSCNetworkReachabilityFlagsConnectionRequired) != 0;
    const bool connectsAutomatically =
        (flags & (kSCNetworkReachabilityFlagsConnectionOnTraffic |
                  kSCNetworkReachabilityFlagsConnectionOnDemand)) != 0;
    const bool interventionRequired =
        (flags & kSCNetworkReachabilityFlagsInterventionRequired) != 0;

    return reachable &&
        (!connectionRequired ||
         (connectsAutomatically && !interventionRequired));
}

std::optional<bool> hasActiveLocalInterface()
{
    ifaddrs* interfaces = nullptr;
    if (getifaddrs(&interfaces) != 0)
        return std::nullopt;

    bool found = false;
    for (auto* item = interfaces; item; item = item->ifa_next) {
        if (!item->ifa_addr ||
            (item->ifa_flags & (IFF_UP | IFF_RUNNING)) != (IFF_UP | IFF_RUNNING) ||
            (item->ifa_flags & IFF_LOOPBACK)) {
            continue;
        }

        const auto family = item->ifa_addr->sa_family;
        if (family == AF_INET || family == AF_INET6) {
            found = true;
            break;
        }
    }

    freeifaddrs(interfaces);
    return found;
}
}
#endif

#if defined(__APPLE__)
Networking::INTERNET_STATUS Networking::isConnectedToInternet() const
{
    const auto internet = hasInternetRoute();
    if (!internet) {
        LoggerSingleton::getLoggerInstance()->log(
            "Could not determine network reachability",
            Logger::Level::Error);
        return INTERNET_STATUS::CONNECTION_ERROR;
    }

    if (*internet)
        return INTERNET_STATUS::CONNECTED;

    const auto local = hasActiveLocalInterface();
    if (!local) {
        LoggerSingleton::getLoggerInstance()->log(
            "Could not inspect network interfaces",
            Logger::Level::Error);
        return INTERNET_STATUS::CONNECTION_ERROR;
    }

    return *local
        ? INTERNET_STATUS::CONNECTED_TO_LOCAL
        : INTERNET_STATUS::DISCONNECTED;
}

bool Networking::networkConnection_QuickMode() const
{
    const auto reachable = hasInternetRoute();
    if (!reachable) {
        LoggerSingleton::getLoggerInstance()->log(
            "Could not determine network reachability",
            Logger::Level::Error);
        return false;
    }

    return *reachable;
}

bool Networking::networkConnection_AdvancedMode() const
{
    switch (isConnectedToInternet()) {
    case INTERNET_STATUS::CONNECTED:
        LoggerSingleton::getLoggerInstance()->log(
            "Connected to the internet", Logger::Level::Info);
        return true;
    case INTERNET_STATUS::CONNECTED_TO_LOCAL:
        LoggerSingleton::getLoggerInstance()->log(
            "Connected to the local network", Logger::Level::Info);
        return true;
    case INTERNET_STATUS::DISCONNECTED:
        LoggerSingleton::getLoggerInstance()->log(
            "Internet is not available", Logger::Level::Warning);
        return false;
    case INTERNET_STATUS::CONNECTION_ERROR:
        return false;
    }

    return false;
}
#endif