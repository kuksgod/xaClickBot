#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <chrono>
#include <random>
#include <string>

using namespace geode::prelude;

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

            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<int> dist(1, 5);
            std::uniform_real_distribution<float> speedDist(1.30f, 1.45f);

            int num = dist(rng);
            float speed = speedDist(rng);

            std::string fileName = "click" + std::to_string(num) + ".wav"_spr;
            FMODAudioEngine::sharedEngine()->playEffect(fileName, speed, 0.f, 1.0f);
        }
    }
};
