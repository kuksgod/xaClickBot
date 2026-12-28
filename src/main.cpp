#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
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
        const char* countKeys[3] = {"mp3-count", "ogg-count", "wav-count"};

        for (int t = 0; t < 3; t++) {
            int limit = Mod::get()->getSettingValue<int64_t>(countKeys[t]);
            if (limit < 1) limit = 1;
            if (limit > 5) limit = 5;

            for (int i = 1; i <= limit; i++) {
                std::string key = std::string(types[t]) + "-" + std::to_string(i);
                auto path = Mod::get()->getSettingValue<std::filesystem::path>(key);
                std::string pathStr = path.string();
                if (!pathStr.empty() && std::filesystem::exists(path)) {
                    valid.push_back(pathStr);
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

            std::string limitStr = Mod::get()->getSettingValue<std::string>("max-cps");
            long long minMicros = (limitStr == "5000") ? 200 : 333;

            if (duration_cast<microseconds>(now - lastClickTime).count() < minMicros) {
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
