#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <cctype>
#include <algorithm>
namespace {
const float STANDARD_SPEED_DELAY = 1.5f;
struct Step {
    std::vector<int> array;
    int beg;          // BEG index (-1 if none)
    int end;          // END index (-1 if none)
    int loc;          // LOC (pivot position) index (-1 if none)
    int left;         // LEFT pointer index (-1 if none)
    int right;        // RIGHT pointer index (-1 if none)
    int compareIndex; // Element currently being compared against A[LOC] (-1 if none)
    int swapIdx1;     // First index in an interchange (-1 if none)
    int swapIdx2;     // Second index in an interchange (-1 if none)
    bool isSwapping;
    std::string description;
};
enum class AppState { INPUT_SIZE, INPUT_ELEMENTS, VISUALIZING };
int quickPartitionSteps(std::vector<int>& A, int BEG, int END, std::vector<Step>& steps) {
    // Step 1: [Initialize.] Set LEFT := BEG, RIGHT := END and LOC := BEG.
    int LEFT = BEG;
    int RIGHT = END;
    int LOC = BEG;
    steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, -1, -1, -1, false,
                     "Step 1: Initialize LEFT = " + std::to_string(LEFT) +
                         ", RIGHT = " + std::to_string(RIGHT) + ", LOC = " + std::to_string(LOC)});
    while (true) {
        // Step 2: [Scan from right to left.]
        // (a) Repeat while A[LOC] <= A[RIGHT] and LOC != RIGHT: RIGHT := RIGHT - 1.
        while (A[LOC] <= A[RIGHT] && LOC != RIGHT) {
            steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, RIGHT, -1, -1, false,
                             "Step 2(a): A[LOC] (" + std::to_string(A[LOC]) + ") <= A[RIGHT] (" +
                                 std::to_string(A[RIGHT]) + "), RIGHT := RIGHT - 1"});
            RIGHT = RIGHT - 1;
        }
        // (b) If LOC = RIGHT, then: Return.
        if (LOC == RIGHT) {
            steps.push_back(
                {A, BEG, END, LOC, LEFT, RIGHT, -1, -1, -1, false,
                 "Step 2(b): LOC == RIGHT (" + std::to_string(LOC) + "), Pivot placed! Returning LOC."});
            return LOC;
        }
        // (c) If A[LOC] > A[RIGHT], then:
        if (A[LOC] > A[RIGHT]) {
            steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, RIGHT, -1, -1, false,
                             "Step 2(c): A[LOC] (" + std::to_string(A[LOC]) + ") > A[RIGHT] (" +
                                 std::to_string(A[RIGHT]) + "), interchanging..."});
            // (i) [Interchange A[LOC] and A[RIGHT].]
            int oldLoc = LOC;
            int TEMP = A[LOC];
            A[LOC] = A[RIGHT];
            A[RIGHT] = TEMP;
            // (ii) Set LOC := RIGHT.
            LOC = RIGHT;
            steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, -1, oldLoc, RIGHT, true,
                             "Step 2(c)(ii): Interchanged A[" + std::to_string(oldLoc) + "] & A[" +
                                 std::to_string(RIGHT) + "], set LOC := " + std::to_string(LOC) +
                                 " -> Go to Step 3"});
            // (iii) Go to Step 3.
        }
        // Step 3: [Scan from left to right.]
        // (a) Repeat while A[LEFT] <= A[LOC] and LEFT != LOC: LEFT := LEFT + 1.
        while (A[LEFT] <= A[LOC] && LEFT != LOC) {
            steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, LEFT, -1, -1, false,
                             "Step 3(a): A[LEFT] (" + std::to_string(A[LEFT]) + ") <= A[LOC] (" +
                                 std::to_string(A[LOC]) + "), LEFT := LEFT + 1"});
            LEFT = LEFT + 1;
        }
        // (b) If LOC = LEFT, then: Return.
        if (LOC == LEFT) {
            steps.push_back(
                {A, BEG, END, LOC, LEFT, RIGHT, -1, -1, -1, false,
                 "Step 3(b): LOC == LEFT (" + std::to_string(LOC) + "), Pivot placed! Returning LOC."});
            return LOC;
        }
        // (c) If A[LEFT] > A[LOC], then:
        if (A[LEFT] > A[LOC]) {
            steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, LEFT, -1, -1, false,
                             "Step 3(c): A[LEFT] (" + std::to_string(A[LEFT]) + ") > A[LOC] (" +
                                 std::to_string(A[LOC]) + "), interchanging..."});
            // (i) [Interchange A[LEFT] and A[LOC].]
            int oldLoc = LOC;
            int TEMP = A[LOC];
            A[LOC] = A[LEFT];
            A[LEFT] = TEMP;
            // (ii) Set LOC := LEFT.
            LOC = LEFT;
            steps.push_back({A, BEG, END, LOC, LEFT, RIGHT, -1, LEFT, oldLoc, true,
                             "Step 3(c)(ii): Interchanged A[" + std::to_string(LEFT) + "] & A[" +
                                 std::to_string(oldLoc) + "], set LOC := " + std::to_string(LOC) +
                                 " -> Go to Step 2"});
            // (iii) Go to Step 2.
        }
    }
}
void generateQuickSortSteps(std::vector<int>& A, int BEG, int END, std::vector<Step>& steps) {
    if (BEG < END) {
        int LOC = quickPartitionSteps(A, BEG, END, steps);
        generateQuickSortSteps(A, BEG, LOC - 1, steps);
        generateQuickSortSteps(A, LOC + 1, END, steps);
    }
}
} // namespace
void runQuickSort(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Quick Sort Visualizer");
    AppState currentState = AppState::INPUT_SIZE;
    std::string inputText = "";
    int arraySize = 0;
    std::vector<int> arr;
    std::vector<Step> steps;
    size_t currentStep = 0;
    sf::Clock clock;
    // Color Theme (Deep Teal & Mint Cream)
    const sf::Color bgColor(0xf0f9faff);
    const sf::Color primaryColor(0x1f6f78ff);
    const sf::Color hoverColor(0x2d939eff);
    const sf::Color textLightColor(0xf0f9faff);
    const sf::Color defaultSquareColor(0x2b8a94ff);
    const sf::Color outOfRangeColor(0x9ec5c9ff);
    const sf::Color locColor(0x7e57c2ff);      // Purple (LOC / Pivot)
    const sf::Color compareColor(0xf0c832ff);  // Yellow (Active Comparison)
    const sf::Color leftPtrColor(0x2980b9ff);  // Blue (LEFT)
    const sf::Color rightPtrColor(0xd97706ff); // Amber/Orange (RIGHT)
    const sf::Color swapColor(0xdc3232ff);     // Red (Interchanging)
    const sf::Color doneColor(0x2e8b57ff);     // Sea Green (Sorted)
    sf::Text titleText(font, "Quick Sort (Array)", 36);
    titleText.setFillColor(primaryColor);
    sf::Text inputLabel(font, "Enter Array Size (1 to 20): ", 28);
    inputLabel.setFillColor(primaryColor);
    sf::Text statusText(font, "Type a number and press ENTER", 24);
    statusText.setFillColor(primaryColor);
    // "New" Button Setup
    sf::RectangleShape retryButton;
    retryButton.setOutlineColor(primaryColor);
    retryButton.setOutlineThickness(2.f);
    sf::Text retryButtonText(font, "New", 24);
    retryButtonText.setFillColor(textLightColor);
    // "Back" Button Setup
    sf::RectangleShape homeButton;
    homeButton.setOutlineColor(primaryColor);
    homeButton.setOutlineThickness(2.f);
    sf::Text homeButtonText(font, "Back", 20);
    homeButtonText.setFillColor(textLightColor);
    auto resetVisualizer = [&]() {
        currentState = AppState::INPUT_SIZE;
        inputText.clear();
        arraySize = 0;
        arr.clear();
        steps.clear();
        currentStep = 0;
        inputLabel.setString("Enter Array Size (1 to 20): ");
        statusText.setString("Type a number and press ENTER");
    };
    while (window.isOpen()) {
        const float winW = static_cast<float>(window.getSize().x);
        const float winH = static_cast<float>(window.getSize().y);
        const float scale = std::max(0.5f, std::min(winW / 1920.f, winH / 1080.f));
        const float marginX = winW * 0.04f;
        // Back button layout
        const float homeW = 130.f * scale;
        const float homeH = 44.f * scale;
        homeButton.setSize({homeW, homeH});
        homeButton.setPosition({marginX, winH * 0.04f});
        homeButtonText.setCharacterSize(static_cast<unsigned int>(20 * scale));
        sf::FloatRect homeBounds = homeButtonText.getLocalBounds();
        homeButtonText.setPosition(
            {homeButton.getPosition().x + (homeW - homeBounds.size.x) / 2.0f - homeBounds.position.x,
             homeButton.getPosition().y + (homeH - homeBounds.size.y) / 2.0f - homeBounds.position.y});
        // "New" button layout
        const float btnW = 200.f * scale;
        const float btnH = 56.f * scale;
        retryButton.setSize({btnW, btnH});
        retryButton.setPosition({(winW - btnW) / 2.0f, winH * 0.80f});
        retryButtonText.setCharacterSize(static_cast<unsigned int>(24 * scale));
        sf::FloatRect retryBounds = retryButtonText.getLocalBounds();
        retryButtonText.setPosition(
            {retryButton.getPosition().x + (btnW - retryBounds.size.x) / 2.0f - retryBounds.position.x,
             retryButton.getPosition().y + (btnH - retryBounds.size.y) / 2.0f - retryBounds.position.y});
        // Hover effects
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        retryButton.setFillColor(retryButton.getGlobalBounds().contains(mousePos) ? hoverColor
                                                                                  : primaryColor);
        homeButton.setFillColor(homeButton.getGlobalBounds().contains(mousePos) ? hoverColor : primaryColor);
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                sf::FloatRect visibleArea(
                    {0.f, 0.f}, {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)});
                window.setView(sf::View(visibleArea));
            }
            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(mousePressed->position);
                    if (homeButton.getGlobalBounds().contains(clickPos)) {
                        return;
                    }
                }
            }
            if (currentState == AppState::VISUALIZING) {
                bool isFinished = (!steps.empty() && currentStep == steps.size() - 1);
                if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (isFinished && mousePressed->button == sf::Mouse::Button::Left) {
                        sf::Vector2f clickPos = window.mapPixelToCoords(mousePressed->position);
                        if (retryButton.getGlobalBounds().contains(clickPos)) {
                            resetVisualizer();
                        }
                    }
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::R ||
                        (isFinished && keyPressed->code == sf::Keyboard::Key::Enter)) {
                        resetVisualizer();
                    }
                }
            }
            if (currentState == AppState::INPUT_SIZE || currentState == AppState::INPUT_ELEMENTS) {
                if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    char unicode = static_cast<char>(textEntered->unicode);
                    if (unicode == '\b' && !inputText.empty()) {
                        inputText.pop_back();
                    } else if (std::isdigit(static_cast<unsigned char>(unicode)) && inputText.length() < 4) {
                        inputText += unicode;
                    }
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter && !inputText.empty()) {
                        int value = std::stoi(inputText);
                        if (currentState == AppState::INPUT_SIZE) {
                            if (value >= 1 && value <= 20) {
                                arraySize = value;
                                inputText = "";
                                currentState = AppState::INPUT_ELEMENTS;
                                inputLabel.setString("Enter Element 0: ");
                                statusText.setString("Enter " + std::to_string(arraySize) +
                                                     " numbers one by one.");
                            } else {
                                statusText.setString("Invalid! Size must be between 1 and 20.");
                            }
                        } else if (currentState == AppState::INPUT_ELEMENTS) {
                            arr.push_back(value);
                            inputText = "";
                            if (arr.size() < static_cast<size_t>(arraySize)) {
                                inputLabel.setString("Enter Element " + std::to_string(arr.size()) + ": ");
                            } else {
                                currentState = AppState::VISUALIZING;
                                steps.push_back({arr, -1, -1, -1, -1, -1, -1, -1, -1, false,
                                                 "Status: Starting Quick Sort..."});
                                std::vector<int> tempArr = arr;
                                generateQuickSortSteps(tempArr, 0, arraySize - 1, steps);
                                steps.push_back({tempArr, -1, -1, -1, -1, -1, -1, -1, -1, false,
                                                 "Status: Sorting Complete!"});
                                statusText.setString("Visualization Started!");
                                clock.restart();
                            }
                        }
                    }
                }
            }
        }
        if (currentState == AppState::VISUALIZING && currentStep < steps.size() - 1) {
            if (clock.getElapsedTime().asSeconds() >= STANDARD_SPEED_DELAY) {
                currentStep++;
                clock.restart();
            }
        }
        titleText.setCharacterSize(static_cast<unsigned int>(36 * scale));
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setPosition({(winW - titleBounds.size.x) / 2.0f - titleBounds.position.x, winH * 0.04f});
        inputLabel.setCharacterSize(static_cast<unsigned int>(28 * scale));
        inputLabel.setPosition({marginX, winH * 0.14f});
        statusText.setCharacterSize(static_cast<unsigned int>(24 * scale));
        statusText.setPosition({marginX, winH * 0.21f});
        window.clear(bgColor);
        window.draw(homeButton);
        window.draw(homeButtonText);
        window.draw(titleText);
        window.draw(statusText);
        if (currentState == AppState::INPUT_SIZE) {
            inputLabel.setString("Enter Array Size (1 to 20): " + inputText);
            window.draw(inputLabel);
        } else if (currentState == AppState::INPUT_ELEMENTS) {
            inputLabel.setString("Enter Element [" + std::to_string(arr.size()) + "]: " + inputText);
            window.draw(inputLabel);
            std::string preview = "Entered Array: [ ";
            for (size_t i = 0; i < arr.size(); ++i) {
                preview += std::to_string(arr[i]) + (i == arr.size() - 1 ? "" : ", ");
            }
            preview += " ]";
            sf::Text previewText(font, preview, static_cast<unsigned int>(24 * scale));
            previewText.setPosition({marginX, winH * 0.29f});
            previewText.setFillColor(primaryColor);
            window.draw(previewText);
        } else if (currentState == AppState::VISUALIZING) {
            const Step& step = steps[currentStep];
            statusText.setString(step.description);
            const float availableWidth = winW * 0.90f;
            const float maxSquareSize = 110.f * scale;
            const float spacingRatio = 0.20f;
            float computedSize = availableWidth / (arraySize + (arraySize - 1) * spacingRatio);
            float dynamicSize = std::min(maxSquareSize, computedSize);
            float dynamicSpacing = dynamicSize * spacingRatio;
            float totalRowWidth = arraySize * dynamicSize + (arraySize - 1) * dynamicSpacing;
            float startX = (winW - totalRowWidth) / 2.0f;
            float startY = (winH - dynamicSize) / 2.0f + (winH * 0.04f);
            unsigned int valFontSize = static_cast<unsigned int>(std::max(14.f, dynamicSize * 0.34f));
            unsigned int idxFontSize = static_cast<unsigned int>(std::max(12.f, dynamicSize * 0.22f));
            unsigned int ptrFontSize = static_cast<unsigned int>(std::max(12.f, dynamicSize * 0.20f));
            auto drawPointerTag = [&](float centerX, const std::string& labelStr, sf::Color color, bool above,
                                      int tier) {
                float stemLen = 12.f * scale;
                float tierOffset = tier * (ptrFontSize + 10.f * scale);
                sf::Text tag(font, labelStr, ptrFontSize);
                tag.setFillColor(color);
                sf::FloatRect bounds = tag.getLocalBounds();
                if (above) {
                    float stemTopY = startY - stemLen - tierOffset;
                    sf::RectangleShape stem({std::max(2.f, 2.5f * scale), stemLen});
                    stem.setPosition({centerX - stem.getSize().x / 2.0f, stemTopY});
                    stem.setFillColor(color);
                    window.draw(stem);
                    tag.setPosition({centerX - bounds.size.x / 2.0f - bounds.position.x,
                                     stemTopY - bounds.size.y - (6.f * scale) - bounds.position.y});
                    window.draw(tag);
                } else {
                    float baseBelowIdx = startY + dynamicSize + (14.f * scale) + idxFontSize + (8.f * scale);
                    float stemTopY = baseBelowIdx + tierOffset;
                    sf::RectangleShape stem({std::max(2.f, 2.5f * scale), stemLen});
                    stem.setPosition({centerX - stem.getSize().x / 2.0f, stemTopY});
                    stem.setFillColor(color);
                    window.draw(stem);
                    tag.setPosition({centerX - bounds.size.x / 2.0f - bounds.position.x,
                                     stemTopY + stemLen + (4.f * scale) - bounds.position.y});
                    window.draw(tag);
                }
            };
            for (int i = 0; i < arraySize; ++i) {
                float posX = startX + i * (dynamicSize + dynamicSpacing);
                float posY = startY;
                float centerX = posX + dynamicSize / 2.0f;
                sf::RectangleShape square({dynamicSize, dynamicSize});
                square.setPosition({posX, posY});
                square.setOutlineColor(sf::Color::Black);
                square.setOutlineThickness(std::max(1.5f, 2.5f * scale));
                if (currentStep == steps.size() - 1) {
                    square.setFillColor(doneColor);
                } else if (step.isSwapping && (i == step.swapIdx1 || i == step.swapIdx2)) {
                    square.setFillColor(swapColor);
                } else if (i == step.loc) {
                    square.setFillColor(locColor);
                } else if (i == step.compareIndex) {
                    square.setFillColor(compareColor);
                } else if (step.beg != -1 && (i < step.beg || i > step.end)) {
                    square.setFillColor(outOfRangeColor);
                } else {
                    square.setFillColor(defaultSquareColor);
                }
                window.draw(square);
                // Element Value Text
                sf::Text valText(font, std::to_string(step.array[i]), valFontSize);
                valText.setFillColor(sf::Color::White);
                sf::FloatRect valBounds = valText.getLocalBounds();
                valText.setPosition({posX + (dynamicSize - valBounds.size.x) / 2.0f - valBounds.position.x,
                                     posY + (dynamicSize - valBounds.size.y) / 2.0f - valBounds.position.y});
                window.draw(valText);
                // Array Index Text
                sf::Text idxText(font, "[" + std::to_string(i) + "]", idxFontSize);
                idxText.setFillColor(sf::Color(100, 100, 100));
                sf::FloatRect idxBounds = idxText.getLocalBounds();
                idxText.setPosition({posX + (dynamicSize - idxBounds.size.x) / 2.0f - idxBounds.position.x,
                                     posY + dynamicSize + (14.0f * scale)});
                window.draw(idxText);
                // Pointer Labels (Only while sorting is active)
                if (currentStep < steps.size() - 1 && step.beg != -1) {
                    // TOP LABELS: "beg" and "end"
                    int topTier = 0;
                    if (i == step.beg) {
                        drawPointerTag(centerX, "beg", primaryColor, true, topTier++);
                    }
                    if (i == step.end) {
                        drawPointerTag(centerX, "end", primaryColor, true, topTier++);
                    }
                    // BOTTOM LABELS: "loc", "left", and "right"
                    int bottomTier = 0;
                    if (i == step.loc) {
                        drawPointerTag(centerX, "loc", locColor, false, bottomTier++);
                    }
                    if (i == step.left) {
                        drawPointerTag(centerX, "left", leftPtrColor, false, bottomTier++);
                    }
                    if (i == step.right) {
                        drawPointerTag(centerX, "right", rightPtrColor, false, bottomTier++);
                    }
                }
            }
            if (currentStep == steps.size() - 1) {
                window.draw(retryButton);
                window.draw(retryButtonText);
            }
        }
        window.display();
    }
}
