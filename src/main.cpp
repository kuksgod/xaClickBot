#include <Geode/Geode.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/utils/string.hpp>
#include <chrono>
#include <filesystem>
#include <random>
#include <string>
#include <vector>

using namespace geode::prelude;

class ClickSoundManager {
public:
    static std::vector<std::string> getActiveSounds() {
        std::vector<std::string> valid;
        const char* types[3] = {"mp3", "ogg", "wav"};
        std::error_code ec;

        for (int t = 0; t < 3; t++) {
            for (int i = 1; i <= 5; i++) {
                std::string key = std::string(types[t]) + "-" + std::to_string(i);
                if (auto sett = typeinfo_pointer_cast<FileSettingV3>(Mod::get()->getSetting(key))) {
                    auto path = sett->getValue();
                    std::string pathStr = geode::utils::string::pathToString(path);
                    if (!pathStr.empty() && std::filesystem::exists(path, ec)) {
                        valid.push_back(pathStr);
                    }
                }
            }
        }
        return valid;
    }
};

class $modify(ClickBotLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (down && Mod::get()->getSettingValue<bool>("enabled")) {
            using namespace std::chrono;
            static steady_clock::time_point lastClickTime = steady_clock::now() - seconds(1);
            auto now = steady_clock::now();

            int64_t minMs = Mod::get()->getSettingValue<int64_t>("min-ms");
            if (minMs > 0 && duration_cast<milliseconds>(now - lastClickTime).count() < minMs) {
                return;
            }
            lastClickTime = now;

            auto sounds = ClickSoundManager::getActiveSounds();
            if (sounds.empty()) return;

            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<size_t> dist(0, sounds.size() - 1);
            std::uniform_real_distribution<float> speedDist(1.30f, 1.45f);

            std::string chosenFile = sounds[dist(rng)];
            float speed = speedDist(rng);

            FMODAudioEngine::sharedEngine()->playEffect(chosenFile, speed, 0.f, 1.0f);
        }
    }
};
