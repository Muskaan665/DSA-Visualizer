#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
namespace {
const int MAX_SIZE = 20;
const float BASE_H = 600.f;
const float MAX_BOX_W = 80.f;
const float MIN_BOX_W = 28.f;
const float BOX_H = 60.f;
const float MAX_SPACING = 20.f;
const float MIN_SPACING = 4.f;
const float MARGIN_X = 50.f;
const float START_Y = 280.f;
enum class State { IDLE, S_CHECK, S_DONE };
enum class Mode { MENU, ADD, SEARCH };
} // namespace
void runLinearSearch(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Linear Search Visualizer (Step-by-Step)");
    const sf::Vector2u scr = window.getSize();
    const float H = BASE_H;
    const float W = std::max(950.f, H * static_cast<float>(scr.x) / static_cast<float>(scr.y));
    const sf::View uiView(sf::FloatRect({0.f, 0.f}, {W, H}));
    auto returnToHome = [&]() {
        sf::Vector2u sz = window.getSize();
        window.setView(
            sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
    };
    std::vector<int> arr;
    int key = 0, idx = 0, stepNo = 0, count = 0;
    std::vector<int> matches;
    std::string inputText, stepInstruction;
    const std::string menuMessage = "What do you want to do? Press [A]dd, [S]earch or [C]lear";
    std::string statusMessage = menuMessage;
    State state = State::IDLE;
    Mode mode = Mode::MENU;
    const sf::Color BASE(0xfffbebff);
    const sf::Color BLUE(70, 130, 180), GREEN(40, 167, 69), RED(220, 50, 50);
    const sf::Color GRAYC(165, 175, 185), LGREEN(130, 220, 130), DARKTXT(20, 70, 20);
    auto makeText = [&](const std::string& s, unsigned int sz, float x, float y, sf::Color c) {
        sf::Text t(font, s, sz);
        t.setPosition({x, y});
        t.setFillColor(c);
        return t;
    };
    auto centerTextInBtn = [](sf::Text& txt, const sf::RectangleShape& btn) {
        sf::FloatRect b = txt.getLocalBounds();
        txt.setPosition({btn.getPosition().x + (btn.getSize().x - b.size.x) / 2.f - b.position.x,
                         btn.getPosition().y + (btn.getSize().y - b.size.y) / 2.f - b.position.y});
    };
    // 1. Back button at Top-Left (returns to Home page)
    sf::RectangleShape backBtn({90.f, 35.f});
    backBtn.setPosition({30.f, 12.f});
    backBtn.setFillColor(sf::Color(150, 50, 50));
    backBtn.setOutlineColor(sf::Color::Black);
    backBtn.setOutlineThickness(1.f);
    sf::Text backBtnText = makeText("Back", 15, 0.f, 0.f, sf::Color::White);
    centerTextInBtn(backBtnText, backBtn);
    // 2. Menu button at Top-Right corner (shows Add/Search/Clear menu options)
    sf::RectangleShape menuBtn({95.f, 35.f});
    menuBtn.setPosition({W - 125.f, 12.f});
    menuBtn.setFillColor(BLUE);
    menuBtn.setOutlineColor(sf::Color::Black);
    menuBtn.setOutlineThickness(1.f);
    sf::Text menuBtnText = makeText("Menu", 15, 0.f, 0.f, sf::Color::White);
    centerTextInBtn(menuBtnText, menuBtn);
    // 3. Next: SPACE button to the left of Menu button
    sf::RectangleShape nextBtn({150.f, 35.f});
    nextBtn.setPosition({W - 290.f, 12.f});
    nextBtn.setOutlineColor(sf::Color::Black);
    nextBtn.setOutlineThickness(1.f);
    sf::Text nextBtnText = makeText("Next: SPACE", 15, 0.f, 0.f, sf::Color::White);
    centerTextInBtn(nextBtnText, nextBtn);
    sf::Text titleText = makeText("Linear Search", 22, 135.f, 15.f, sf::Color(180, 120, 0));
    sf::Text inputLabel = makeText("", 18, 30.f, 55.f, sf::Color(0, 120, 140));
    sf::Text statusText = makeText("", 15, 30.f, 85.f, sf::Color(40, 40, 40));
    sf::Text stepText = makeText("", 16, 30.f, 118.f, sf::Color(180, 50, 50));
    sf::Text infoText = makeText(
        "Linear Search checks every element one by one and counts ALL occurrences (array need not be sorted)",
        14, 30.f, 145.f, sf::Color(60, 100, 140));
    sf::Text iLabel = makeText("i", 16, 0.f, 0.f, sf::Color(60, 170, 60));
    sf::RectangleShape addBtn({250.f, 45.f}), searchBtn({250.f, 45.f}), clearBtn({250.f, 45.f});
    addBtn.setPosition({30.f, 175.f});
    searchBtn.setPosition({300.f, 175.f});
    clearBtn.setPosition({570.f, 175.f});
    for (auto* b : {&addBtn, &searchBtn, &clearBtn}) {
        b->setFillColor(BLUE);
        b->setOutlineColor(sf::Color::Black);
        b->setOutlineThickness(1.f);
    }
    auto drawBox = [&](sf::Vector2f p, float boxW, int val, sf::Color bg, sf::Color txt) {
        sf::RectangleShape box({boxW, BOX_H});
        box.setPosition(p);
        box.setFillColor(bg);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(1.f);
        window.draw(box);
        unsigned int charSz = static_cast<unsigned int>(std::clamp(boxW * 0.28f, 12.f, 20.f));
        sf::Text t = makeText(std::to_string(val), charSz, 0.f, 0.f, txt);
        sf::FloatRect b = t.getLocalBounds();
        t.setPosition(
            {p.x + (boxW - b.size.x) / 2.f - b.position.x, p.y + (BOX_H - b.size.y) / 2.f - b.position.y});
        window.draw(t);
    };
    auto drawPtr = [&](sf::Text& label, sf::Vector2f p, float boxW, sf::Color lineColor) {
        sf::FloatRect lb = label.getLocalBounds();
        float centerX = p.x + boxW / 2.f;
        label.setPosition({centerX - lb.size.x / 2.f - lb.position.x, p.y - 38.f});
        window.draw(label);
        sf::RectangleShape stem({3.f, 15.f});
        stem.setPosition({centerX - 1.5f, p.y - 15.f});
        stem.setFillColor(lineColor);
        window.draw(stem);
    };
    auto step = [&](const std::string& n, const std::string& done, const std::string& next) {
        stepInstruction = "Step " + n + ": " + done + " -> Next (SPACE): " + next;
    };
    auto ordinal = [](int n) {
        int m = n % 100;
        std::string suf = "th";
        if (m < 11 || m > 13) {
            if (n % 10 == 1)
                suf = "st";
            else if (n % 10 == 2)
                suf = "nd";
            else if (n % 10 == 3)
                suf = "rd";
        }
        return std::to_string(n) + suf;
    };
    auto resetToMenu = [&]() {
        count = 0;
        matches.clear();
        mode = Mode::MENU;
        state = State::IDLE;
        inputText = "";
        stepInstruction = "";
        statusMessage = menuMessage;
        idx = 0;
    };
    auto finishSearch = [&]() {
        mode = Mode::MENU;
        state = State::IDLE;
        stepInstruction = "";
        idx = 0;
    };
    auto chooseMode = [&](Mode m) {
        mode = m;
        inputText = "";
        statusMessage = (m == Mode::ADD)
                            ? "Add: type a value, press ENTER to append (max 20) | ESC or Menu = menu"
                            : "Search: type the key to find, then press ENTER | ESC or Menu = menu";
    };
    auto addElement = [&]() {
        if (inputText.empty()) {
            statusMessage = "Error: Enter a value first!";
            return;
        }
        if (static_cast<int>(arr.size()) >= MAX_SIZE) {
            statusMessage = "Limit Reached! Max array size is 20.";
            return;
        }
        arr.push_back(std::stoi(inputText));
        statusMessage = "Added " + inputText + " at index " + std::to_string(arr.size() - 1);
        inputText = "";
    };
    auto startSearch = [&]() {
        if (arr.empty()) {
            statusMessage = "Array is empty! Add elements first.";
            return;
        }
        if (inputText.empty()) {
            statusMessage = "Error: Enter a key to search!";
            return;
        }
        key = std::stoi(inputText);
        idx = 0;
        count = 0;
        matches.clear();
        stepNo = 1;
        inputText = "";
        statusMessage = "Linear searching for " + std::to_string(key) + "...";
        step("1", "key = " + std::to_string(key) + ", i = 0", "compare arr[0] with key");
        state = State::S_CHECK;
    };
    auto advance = [&]() {
        switch (state) {
        case State::S_CHECK: {
            stepNo++;
            std::string n = std::to_string(stepNo);
            std::string i = std::to_string(idx);
            std::string k = std::to_string(key);
            std::string done;
            if (arr[idx] == key) {
                count++;
                matches.push_back(idx);
                done = "arr[" + i + "] == " + k + " -> MATCH (" + ordinal(count) +
                       " occurrence), count = " + std::to_string(count);
                statusMessage = ordinal(count) + " occurrence of " + k + " found at index " + i +
                                " (position " + std::to_string(idx + 1) +
                                "). Occurrences so far: " + std::to_string(count);
            } else {
                done = "arr[" + i + "] = " + std::to_string(arr[idx]) + " != " + k;
                statusMessage = "Searching for " + k + "... Occurrences so far: " + std::to_string(count);
            }
            idx++;
            if (idx >= static_cast<int>(arr.size())) {
                if (count == 0) {
                    statusMessage = "Not Found! Count = 0 (" + k + " is not in the array).";
                } else {
                    std::string list;
                    for (size_t j = 0; j < matches.size(); j++)
                        list += (j ? ", " : "") + std::to_string(matches[j]);
                    statusMessage = "Search complete! " + k + " found " + std::to_string(count) +
                                    " time(s) at index: " + list + " | Count = " + std::to_string(count);
                }
                step(n, done + " (end of array)", "finish");
                state = State::S_DONE;
            } else {
                step(n, done + ", i++", "compare arr[" + std::to_string(idx) + "] with key");
            }
            break;
        }
        case State::S_DONE:
            finishSearch();
            break;
        default:
            break;
        }
    };
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (state == State::IDLE && mode != Mode::MENU) {
                if (const auto* te = event->getIf<sf::Event::TextEntered>()) {
                    if (te->unicode >= '0' && te->unicode <= '9' && inputText.length() < 4)
                        inputText += static_cast<char>(te->unicode);
                    else if (te->unicode == '\b' && !inputText.empty())
                        inputText.pop_back();
                }
            }
            if (const auto* keyEv = event->getIf<sf::Event::KeyPressed>()) {
                auto k = keyEv->code;
                if (k == sf::Keyboard::Key::Space)
                    advance();
                if (state == State::IDLE) {
                    if (mode == Mode::MENU) {
                        if (k == sf::Keyboard::Key::Escape) {
                            returnToHome();
                            return;
                        }
                        if (k == sf::Keyboard::Key::A)
                            chooseMode(Mode::ADD);
                        if (k == sf::Keyboard::Key::S)
                            chooseMode(Mode::SEARCH);
                        if (k == sf::Keyboard::Key::C) {
                            arr.clear();
                            statusMessage = "Array cleared.";
                        }
                    } else if (k == sf::Keyboard::Key::Escape) {
                        resetToMenu();
                    } else if (k == sf::Keyboard::Key::Enter) {
                        if (mode == Mode::ADD)
                            addElement();
                        else
                            startSearch();
                    }
                } else if (k == sf::Keyboard::Key::Escape) {
                    resetToMenu();
                }
            }
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    sf::Vector2f m = window.mapPixelToCoords(click->position, uiView);
                    if (nextBtn.getGlobalBounds().contains(m)) {
                        advance();
                    } else if (menuBtn.getGlobalBounds().contains(m)) {
                        resetToMenu();
                    } else if (backBtn.getGlobalBounds().contains(m)) {
                        returnToHome();
                        return;
                    } else if (state == State::IDLE && mode == Mode::MENU) {
                        if (addBtn.getGlobalBounds().contains(m))
                            chooseMode(Mode::ADD);
                        else if (searchBtn.getGlobalBounds().contains(m))
                            chooseMode(Mode::SEARCH);
                        else if (clearBtn.getGlobalBounds().contains(m)) {
                            arr.clear();
                            statusMessage = "Array cleared.";
                        }
                    }
                }
            }
        }
        bool idle = (state == State::IDLE);
        if (mode == Mode::ADD)
            inputLabel.setString("Input Value: " + inputText + (idle ? "_" : ""));
        else if (mode == Mode::SEARCH)
            inputLabel.setString(idle ? "Search Key: " + inputText + "_"
                                      : "Searching Key: " + std::to_string(key));
        else
            inputLabel.setString("");
        statusText.setString(statusMessage);
        stepText.setString(stepInstruction);
        nextBtn.setFillColor(idle ? sf::Color(120, 120, 120) : GREEN);
        menuBtn.setFillColor((mode == Mode::MENU && idle) ? sf::Color(120, 120, 120) : BLUE);
        window.clear(BASE);
        window.setView(uiView);
        window.draw(backBtn);
        window.draw(backBtnText);
        window.draw(menuBtn);
        window.draw(menuBtnText);
        window.draw(nextBtn);
        window.draw(nextBtnText);
        window.draw(titleText);
        window.draw(inputLabel);
        if (!idle)
            window.draw(
                makeText("Occurrences: " + std::to_string(count), 18, 300.f, 55.f, sf::Color(30, 140, 30)));
        window.draw(statusText);
        window.draw(stepText);
        window.draw(infoText);
        if (mode == Mode::MENU && idle) {
            window.draw(addBtn);
            window.draw(searchBtn);
            window.draw(clearBtn);
            window.draw(makeText("[A] Add element", 18, 50.f, 186.f, sf::Color::White));
            window.draw(makeText("[S] Linear Search", 18, 320.f, 186.f, sf::Color::White));
            window.draw(makeText("[C] Clear array", 18, 590.f, 186.f, sf::Color::White));
        }
        int n = static_cast<int>(arr.size());
        if (n > 0) {
            // Dynamically compute box width and spacing so all n boxes fit inside [MARGIN_X, W - MARGIN_X]
            float availW = W - 2.f * MARGIN_X;
            float spacing = (n > 1) ? std::clamp(availW * 0.02f, MIN_SPACING, MAX_SPACING) : 0.f;
            float boxW = (availW - (n - 1) * spacing) / static_cast<float>(n);
            boxW = std::clamp(boxW, MIN_BOX_W, MAX_BOX_W);
            // Recompute spacing if boxW hit MAX_BOX_W so spacing stays capped at MAX_SPACING
            float totalW = n * boxW + (n - 1) * spacing;
            float startX = (W - totalW) / 2.f;
            float step = boxW + spacing;
            unsigned int idxCharSz = static_cast<unsigned int>(std::clamp(boxW * 0.2f, 10.f, 14.f));
            for (int i = 0; i < n; i++) {
                sf::Color bg = BLUE;
                bool isMatch = std::find(matches.begin(), matches.end(), i) != matches.end();
                if (!idle) {
                    if (i < idx)
                        bg = isMatch ? GREEN : GRAYC;
                    if (i == idx && state == State::S_CHECK)
                        bg = LGREEN;
                }
                sf::Vector2f p(startX + i * step, START_Y);
                drawBox(p, boxW, arr[i], bg, bg == LGREEN ? DARKTXT : sf::Color::White);
                std::string idxStr = (boxW < 45.f) ? std::to_string(i) : ("Idx: " + std::to_string(i));
                sf::Text idxTxt = makeText(idxStr, idxCharSz, 0.f, 0.f, sf::Color(100, 100, 100));
                sf::FloatRect ib = idxTxt.getLocalBounds();
                idxTxt.setPosition({p.x + (boxW - ib.size.x) / 2.f - ib.position.x, p.y + BOX_H + 8.f});
                window.draw(idxTxt);
            }
            if (state == State::S_CHECK && idx < n) {
                drawPtr(iLabel, {startX + idx * step, START_Y}, boxW, LGREEN);
            }
        } else {
            window.draw(makeText("[ Array is Empty ]", 18, 80.f, START_Y + 15.f, sf::Color(150, 150, 150)));
        }
        std::string countText = "Elements: " + std::to_string(n) + "/" + std::to_string(MAX_SIZE);
        window.draw(makeText(countText, 14, 30.f, 570.f, sf::Color(100, 100, 100)));
        window.display();
    }
}
