#pragma once
#include <string>

class ThreatInjector {
public:
    void enableUnlimitedAmmo(const std::string& playerId);
    void enableNoRecoil(const std::string& playerId);
    void enableSpeedhack(const std::string& playerId, float multiplier);
    void enableWallhack(const std::string& playerId);
    void enableAimbot(const std::string& playerId);
    void enableGodMode(const std::string& playerId);
    void logInjection(const std::string& threatName, const std::string& playerId);
};
