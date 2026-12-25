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
enum class State { IDLE, B_MID, B_UPDATE, B_FOUND, B_NOTFOUND };
enum class Mode { MENU, ADD, SEARCH };
} // namespace
void runBinarySearch(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Binary Search Visualizer");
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
    int key = 0, low = 0, high = 0, mid = 0, stepNo = 0;
    std::string inputText, stepInstruction;
    const std::string menuMessage = "What do you want to do? Press [A]dd, [S]earch or [C]lear";
    std::string statusMessage = menuMessage;
    State state = State::IDLE;
    Mode mode = Mode::MENU;
    const sf::Color BASE(0xfffbebff);
    const sf::Color BLUE(70, 130, 180), GREEN(40, 167, 69), RED(220, 50, 50), ORANGE(255, 140, 0);
    const sf::Color GRAYC(165, 175, 185), LOWC(30, 90, 200);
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
    sf::Text titleText = makeText("Binary Search", 22, 135.f, 15.f, sf::Color(180, 120, 0));
    sf::Text inputLabel = makeText("", 18, 30.f, 55.f, sf::Color(0, 120, 140));
    sf::Text statusText = makeText("", 15, 30.f, 85.f, sf::Color(40, 40, 40));
    sf::Text stepText = makeText("", 16, 30.f, 118.f, sf::Color(180, 50, 50));
    sf::Text condText =
        makeText("CONDITION: The array MUST be SORTED (ascending order) for Binary Search to work!", 14, 30.f,
                 145.f, sf::Color(200, 30, 30));
    sf::Text lowLabel = makeText("low", 14, 0.f, 0.f, LOWC);
    sf::Text midLabel = makeText("mid", 14, 0.f, 0.f, ORANGE);
    sf::Text highLabel = makeText("high", 14, 0.f, 0.f, RED);
    sf::RectangleShape addBtn({250.f, 45.f}), searchBtn({250.f, 45.f}), clearBtn({250.f, 45.f});
    addBtn.setPosition({30.f, 175.f});
    searchBtn.setPosition({300.f, 175.f});
    clearBtn.setPosition({570.f, 175.f});
    for (auto* b : {&addBtn, &searchBtn, &clearBtn}) {
        b->setFillColor(BLUE);
        b->setOutlineColor(sf::Color::Black);
        b->setOutlineThickness(1.f);
    }
    auto drawBox = [&](sf::Vector2f p, float boxW, int val, sf::Color bg) {
        sf::RectangleShape box({boxW, BOX_H});
        box.setPosition(p);
        box.setFillColor(bg);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(1.f);
        window.draw(box);
        unsigned int charSz = static_cast<unsigned int>(std::clamp(boxW * 0.28f, 12.f, 20.f));
        sf::Text t = makeText(std::to_string(val), charSz, 0.f, 0.f, sf::Color::White);
        sf::FloatRect b = t.getLocalBounds();
        t.setPosition(
            {p.x + (boxW - b.size.x) / 2.f - b.position.x, p.y + (BOX_H - b.size.y) / 2.f - b.position.y});
        window.draw(t);
    };
    // Draw pointer cleanly above box; tier offsets vertical stack when low/mid/high share the same index
    auto drawPtr = [&](sf::Text& label, sf::Vector2f p, float boxW, float relX, int tier,
                       sf::Color lineColor) {
        float anchorX = p.x + std::clamp(relX, 4.f, boxW - 4.f);
        float stemH = 14.f + tier * 22.f;
        float topY = p.y - stemH;
        sf::RectangleShape stem({2.5f, stemH});
        stem.setPosition({anchorX - 1.25f, topY});
        stem.setFillColor(lineColor);
        window.draw(stem);
        sf::FloatRect lb = label.getLocalBounds();
        label.setPosition(
            {anchorX - lb.size.x / 2.f - lb.position.x, topY - lb.size.y - 4.f - lb.position.y});
        window.draw(label);
    };
    auto step = [&](const std::string& n, const std::string& done, const std::string& next) {
        stepInstruction = "Step " + n + ": " + done + " -> Next (SPACE): " + next;
    };
    auto resetToMenu = [&]() {
        mode = Mode::MENU;
        state = State::IDLE;
        inputText = "";
        stepInstruction = "";
        statusMessage = menuMessage;
    };
    auto finishSearch = [&]() {
        mode = Mode::MENU;
        state = State::IDLE;
        stepInstruction = "";
    };
    auto chooseMode = [&](Mode m) {
        mode = m;
        inputText = "";
        statusMessage =
            (m == Mode::ADD)
                ? "Add: value must be >= last element (array stays SORTED), ENTER to add | ESC or Menu = menu"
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
        int v = std::stoi(inputText);
        if (!arr.empty() && v < arr.back()) {
            statusMessage = "Error: Array must be SORTED! Enter a value >= " + std::to_string(arr.back());
            return;
        }
        arr.push_back(v);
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
        low = 0;
        high = static_cast<int>(arr.size()) - 1;
        mid = (low + high) / 2;
        stepNo = 1;
        inputText = "";
        statusMessage = "Binary searching for " + std::to_string(key) + " (array is sorted)...";
        step("1",
             "key = " + std::to_string(key) + ", low = " + std::to_string(low) +
                 ", high = " + std::to_string(high) + ", mid = (low+high)/2 = " + std::to_string(mid),
             "compare arr[mid] with key");
        state = State::B_MID;
    };
    auto advance = [&]() {
        switch (state) {
        case State::B_MID: {
            stepNo++;
            std::string n = std::to_string(stepNo);
            std::string m = std::to_string(mid);
            std::string v = std::to_string(arr[mid]);
            if (arr[mid] == key) {
                statusMessage = "Found! " + std::to_string(key) + " is at index " + m + " (position " +
                                std::to_string(mid + 1) + ").";
                step(n, "arr[" + m + "] = " + v + " == key -> MATCH", "finish");
                state = State::B_FOUND;
            } else if (key < arr[mid]) {
                high = mid - 1;
                step(n, "key < " + v + " -> search LEFT half, high = mid - 1 = " + std::to_string(high),
                     "recalculate mid");
                state = State::B_UPDATE;
            } else {
                low = mid + 1;
                step(n, "key > " + v + " -> search RIGHT half, low = mid + 1 = " + std::to_string(low),
                     "recalculate mid");
                state = State::B_UPDATE;
            }
            break;
        }
        case State::B_UPDATE: {
            stepNo++;
            std::string n = std::to_string(stepNo);
            if (low > high) {
                statusMessage = "Not Found! " + std::to_string(key) + " is not in the array.";
                step(n, "low > high -> search range is empty", "finish");
                state = State::B_NOTFOUND;
            } else {
                mid = (low + high) / 2;
                step(n,
                     "mid = (" + std::to_string(low) + " + " + std::to_string(high) +
                         ")/2 = " + std::to_string(mid),
                     "compare arr[mid] with key");
                state = State::B_MID;
            }
            break;
        }
        case State::B_FOUND:
        case State::B_NOTFOUND:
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
        window.draw(statusText);
        window.draw(stepText);
        window.draw(condText);
        if (mode == Mode::MENU && idle) {
            window.draw(addBtn);
            window.draw(searchBtn);
            window.draw(clearBtn);
            window.draw(makeText("[A] Add element (sorted)", 18, 50.f, 186.f, sf::Color::White));
            window.draw(makeText("[S] Binary Search", 18, 320.f, 186.f, sf::Color::White));
            window.draw(makeText("[C] Clear array", 18, 590.f, 186.f, sf::Color::White));
        }
        int n = static_cast<int>(arr.size());
        if (n > 0) {
            // Dynamically compute box width and spacing so all n boxes fit inside [MARGIN_X, W - MARGIN_X]
            float availW = W - 2.f * MARGIN_X;
            float spacing = (n > 1) ? std::clamp(availW * 0.02f, MIN_SPACING, MAX_SPACING) : 0.f;
            float boxW = (availW - (n - 1) * spacing) / static_cast<float>(n);
            boxW = std::clamp(boxW, MIN_BOX_W, MAX_BOX_W);
            float totalW = n * boxW + (n - 1) * spacing;
            float startX = (W - totalW) / 2.f;
            float step = boxW + spacing;
            unsigned int idxCharSz = static_cast<unsigned int>(std::clamp(boxW * 0.2f, 10.f, 14.f));
            for (int i = 0; i < n; i++) {
                sf::Color bg = BLUE;
                if (!idle) {
                    if (i < low || i > high)
                        bg = GRAYC;
                    if (i == mid && state == State::B_MID)
                        bg = ORANGE;
                    if (i == mid && state == State::B_FOUND)
                        bg = GREEN;
                }
                sf::Vector2f p(startX + i * step, START_Y);
                drawBox(p, boxW, arr[i], bg);
                std::string idxStr = (boxW < 45.f) ? std::to_string(i) : ("Idx: " + std::to_string(i));
                sf::Text idxTxt = makeText(idxStr, idxCharSz, 0.f, 0.f, sf::Color(100, 100, 100));
                sf::FloatRect ib = idxTxt.getLocalBounds();
                idxTxt.setPosition({p.x + (boxW - ib.size.x) / 2.f - ib.position.x, p.y + BOX_H + 8.f});
                window.draw(idxTxt);
            }
            if (!idle && state != State::B_NOTFOUND) {
                bool showMid = (state == State::B_MID || state == State::B_FOUND) && mid >= 0 && mid < n;
                bool showLow = (low >= 0 && low < n);
                bool showHigh = (high >= 0 && high < n);
                if (showLow) {
                    drawPtr(lowLabel, {startX + low * step, START_Y}, boxW, boxW * 0.18f, 0, LOWC);
                }
                if (showHigh) {
                    int highTier = (showLow && high == low) ? 1 : 0;
                    drawPtr(highLabel, {startX + high * step, START_Y}, boxW, boxW * 0.82f, highTier, RED);
                }
                if (showMid) {
                    int midTier = 0;
                    if (showLow && mid == low)
                        midTier++;
                    if (showHigh && mid == high)
                        midTier++;
                    drawPtr(midLabel, {startX + mid * step, START_Y}, boxW, boxW * 0.50f, midTier, ORANGE);
                }
            }
        } else {
            window.draw(makeText("[ Array is Empty ]", 18, 80.f, START_Y + 15.f, sf::Color(150, 150, 150)));
        }
        std::string countText =
            "Elements: " + std::to_string(n) + "/" + std::to_string(MAX_SIZE) + " | Sorted: ascending only";
        window.draw(makeText(countText, 14, 30.f, 570.f, sf::Color(100, 100, 100)));
        window.display();
    }
}
