#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <cctype>
#include <algorithm>
namespace {
const float STANDARD_SPEED_DELAY = 0.8f;
struct Step {
    std::vector<int> array;
    int index1;
    int index2;
    bool isSwapping;
};
enum class AppState { INPUT_SIZE, INPUT_ELEMENTS, VISUALIZING };
} // namespace
void runBubbleSort(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Bubble Sort Visualizer");
    AppState currentState = AppState::INPUT_SIZE;
    std::string inputText = "";
    int arraySize = 0;
    std::vector<int> arr;
    std::vector<Step> steps;
    size_t currentStep = 0;
    sf::Clock clock;
    sf::Text titleText(font, "Bubble Sort (Array)", 36);
    titleText.setFillColor(sf::Color(0xe68057ff));
    sf::Text inputLabel(font, "Enter Array Size (1 to 20): ", 28);
    inputLabel.setFillColor(sf::Color(0xe68057ff));
    sf::Text statusText(font, "Type a number and press ENTER", 24);
    statusText.setFillColor(sf::Color(0xe68057ff));
    // "New" Button Setup
    sf::RectangleShape retryButton;
    retryButton.setOutlineColor(sf::Color(0xe68057ff));
    retryButton.setOutlineThickness(2.f);
    sf::Text retryButtonText(font, "New", 24);
    retryButtonText.setFillColor(sf::Color(0xfffbebff));
    // "< Home" Button Setup
    sf::RectangleShape homeButton;
    homeButton.setOutlineColor(sf::Color(0xe68057ff));
    homeButton.setOutlineThickness(2.f);
    sf::Text homeButtonText(font, "Back", 20);
    homeButtonText.setFillColor(sf::Color(0xfffbebff));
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
        // Home button layout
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
        retryButton.setPosition({(winW - btnW) / 2.0f, winH * 0.72f});
        retryButtonText.setCharacterSize(static_cast<unsigned int>(24 * scale));
        sf::FloatRect retryBounds = retryButtonText.getLocalBounds();
        retryButtonText.setPosition(
            {retryButton.getPosition().x + (btnW - retryBounds.size.x) / 2.0f - retryBounds.position.x,
             retryButton.getPosition().y + (btnH - retryBounds.size.y) / 2.0f - retryBounds.position.y});
        // Hover effects
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        retryButton.setFillColor(retryButton.getGlobalBounds().contains(mousePos) ? sf::Color(0xeb9978ff)
                                                                                  : sf::Color(0xe68057ff));
        homeButton.setFillColor(homeButton.getGlobalBounds().contains(mousePos) ? sf::Color(0xeb9978ff)
                                                                                : sf::Color(0xe68057ff));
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
                        return; // Return to Home screen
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
                                steps.push_back({arr, -1, -1, false});
                                std::vector<int> tempArr = arr;
                                for (int i = 0; i < arraySize - 1; ++i) {
                                    for (int j = 0; j < arraySize - i - 1; ++j) {
                                        steps.push_back({tempArr, j, j + 1, false});
                                        if (tempArr[j] > tempArr[j + 1]) {
                                            std::swap(tempArr[j], tempArr[j + 1]);
                                            steps.push_back({tempArr, j, j + 1, true});
                                        }
                                    }
                                }
                                steps.push_back({tempArr, -1, -1, false});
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
        window.clear(sf::Color(0xfffbebff));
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
            previewText.setFillColor(sf::Color(0xe68057ff));
            window.draw(previewText);
        } else if (currentState == AppState::VISUALIZING) {
            const Step& step = steps[currentStep];
            if (currentStep == steps.size() - 1) {
                statusText.setString("Status: Sorting Complete!");
            } else if (step.isSwapping) {
                statusText.setString("Status: Swapping elements at index " + std::to_string(step.index1) +
                                     " and " + std::to_string(step.index2));
            } else if (step.index1 != -1) {
                statusText.setString("Status: Comparing elements at index " + std::to_string(step.index1) +
                                     " and " + std::to_string(step.index2));
            } else {
                statusText.setString("Status: Starting...");
            }
            const float availableWidth = winW * 0.90f;
            const float maxSquareSize = 110.f * scale;
            const float spacingRatio = 0.20f;
            float computedSize = availableWidth / (arraySize + (arraySize - 1) * spacingRatio);
            float dynamicSize = std::min(maxSquareSize, computedSize);
            float dynamicSpacing = dynamicSize * spacingRatio;
            float totalRowWidth = arraySize * dynamicSize + (arraySize - 1) * dynamicSpacing;
            float startX = (winW - totalRowWidth) / 2.0f;
            float startY = (winH - dynamicSize) / 2.0f + (winH * 0.05f);
            unsigned int valFontSize = static_cast<unsigned int>(std::max(14.f, dynamicSize * 0.34f));
            unsigned int idxFontSize = static_cast<unsigned int>(std::max(12.f, dynamicSize * 0.22f));
            for (int i = 0; i < arraySize; ++i) {
                float posX = startX + i * (dynamicSize + dynamicSpacing);
                float posY = startY;
                sf::RectangleShape square({dynamicSize, dynamicSize});
                square.setPosition({posX, posY});
                square.setOutlineColor(sf::Color::Black);
                square.setOutlineThickness(std::max(1.5f, 2.5f * scale));
                if (currentStep == steps.size() - 1) {
                    square.setFillColor(sf::Color(0x668b4aff));
                } else if (i == step.index1 || i == step.index2) {
                    if (step.isSwapping) {
                        square.setFillColor(sf::Color(220, 50, 50));
                    } else {
                        square.setFillColor(sf::Color(240, 200, 50));
                    }
                } else {
                    square.setFillColor(sf::Color(0xe68057ff));
                }
                window.draw(square);
                sf::Text valText(font, std::to_string(step.array[i]), valFontSize);
                valText.setFillColor(sf::Color::White);
                sf::FloatRect valBounds = valText.getLocalBounds();
                valText.setPosition({posX + (dynamicSize - valBounds.size.x) / 2.0f - valBounds.position.x,
                                     posY + (dynamicSize - valBounds.size.y) / 2.0f - valBounds.position.y});
                window.draw(valText);
                sf::Text idxText(font, "[" + std::to_string(i) + "]", idxFontSize);
                idxText.setFillColor(sf::Color(100, 100, 100));
                sf::FloatRect idxBounds = idxText.getLocalBounds();
                idxText.setPosition({posX + (dynamicSize - idxBounds.size.x) / 2.0f - idxBounds.position.x,
                                     posY + dynamicSize + (14.0f * scale)});
                window.draw(idxText);
            }
            if (currentStep == steps.size() - 1) {
                window.draw(retryButton);
                window.draw(retryButtonText);
            }
        }
        window.display();
    }
}
