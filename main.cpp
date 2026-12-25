#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <algorithm>
#include <vector>
// Forward declarations (no header file needed)
void runBubbleSort(sf::RenderWindow& window, sf::Font& font);
void runQueue(sf::RenderWindow& window, sf::Font& font);
void runQuickSort(sf::RenderWindow& window, sf::Font& font);
void runCircularDLL(sf::RenderWindow& window, sf::Font& font);
void runSinglyLL(sf::RenderWindow& window, sf::Font& font);
void runBinarySearch(sf::RenderWindow& window, sf::Font& font);
void runLinearSearch(sf::RenderWindow& window, sf::Font& font);
void runStack(sf::RenderWindow& window, sf::Font& font);
void runArray(sf::RenderWindow& window, sf::Font& font);
void runFibonacci(sf::RenderWindow& window, sf::Font& font);
int main() {
    sf::VideoMode desktop = sf::VideoMode ::getDesktopMode();
    sf::RenderWindow window(desktop, "Data Structures & Algorithms Visualizer", sf::Style::Default,
                            sf::State ::Windowed);
    window.setPosition({0, 0});
    window.setFramerateLimit(60);
    sf::Vector2u clientSize = window.getSize();
    window.setView(sf::View(
        sf::FloatRect({0.f, 0.f}, {static_cast<float>(clientSize.x), static_cast<float>(clientSize.y)})));
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/PoetsenOne-Regular.ttf")) {
        if (!font.openFromFile("PoetsenOne-Regular.ttf")) {
            if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
                std::cerr << "Error loading font \n";
            }
        }
    }
    // Purple Theme Palette
    const sf::Color bgColor(0x1E1333FF);
    const sf::Color cardBgColor(0x2D1E4ACC);
    const sf::Color cardBorderColor(0x7E57C2B3);
    const sf::Color titleColor(0xE1BEE7FF);
    const sf::Color subtitleColor(0xB39DDBCC);
    const sf::Color btnDefaultColor(0x6A359CCC);
    const sf::Color btnHoverColor(0x8E44ADEE);
    const sf::Color btnBorderColor(0xCE93D8B3);
    sf::Text titleText(font, "Algorithm & Data Structure Visualizer", 44);
    titleText.setFillColor(titleColor);
    sf::Text subtitleText(font, "Select a module below to begin", 24);
    subtitleText.setFillColor(subtitleColor);
    sf::RectangleShape menuCard;
    menuCard.setFillColor(cardBgColor);
    menuCard.setOutlineColor(cardBorderColor);
    menuCard.setOutlineThickness(2.f);
    struct MenuItem {
        std::string label;
        void (*runFn)(sf::RenderWindow&, sf::Font&);
        sf::RectangleShape button;
        sf::Text text;
    };
    std::vector<MenuItem> items;
    auto addItem = [&](const std::string& label, void (*fn)(sf::RenderWindow&, sf::Font&)) {
        sf::RectangleShape btn;
        btn.setOutlineColor(btnBorderColor);
        btn.setOutlineThickness(2.f);
        sf::Text txt(font, label, 24);
        txt.setFillColor(sf::Color ::White);
        items.push_back({label, fn, btn, txt});
    };
    // All 10 modules (5 rows x 2 columns)
    addItem("Array Visualizer", runArray);
    addItem("Stack Visualizer", runStack);
    addItem("Queue Visualizer", runQueue);
    addItem("Singly Linked List", runSinglyLL);
    addItem("Circular Doubly Linked List", runCircularDLL);
    addItem("Fibonacci Visualizer", runFibonacci);
    addItem("Linear Search Visualizer", runLinearSearch);
    addItem("Binary Search Visualizer", runBinarySearch);
    addItem("Bubble Sort Visualizer", runBubbleSort);
    addItem("Quick Sort Visualizer", runQuickSort);
    while (window.isOpen()) {
        const float winW = static_cast<float>(window.getSize().x);
        const float winH = static_cast<float>(window.getSize().y);
        const float scale = std::max(0.5f, std::min(winW / 1920.f, winH / 1080.f));
        titleText.setCharacterSize(static_cast<unsigned int>(46 * scale));
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setPosition({(winW - titleBounds.size.x) / 2.0f - titleBounds.position.x, winH * 0.06f});
        subtitleText.setCharacterSize(static_cast<unsigned int>(24 * scale));
        sf::FloatRect subBounds = subtitleText.getLocalBounds();
        subtitleText.setPosition({(winW - subBounds.size.x) / 2.0f - subBounds.position.x, winH * 0.13f});
        // 2 - Column Grid Layout inside Menu Card
        const int cols = 2;
        const int rows = (static_cast<int>(items.size()) + cols - 1) / cols;
        const float btnW = 410.f * scale;
        const float btnH = 62.f * scale;
        const float colGap = 40.f * scale;
        const float rowGap = 22.f * scale;
        const float padX = 55.f * scale;
        const float padY = 40.f * scale;
        const float cardW = cols * btnW + (cols - 1) * colGap + 2.f * padX;
        const float cardH = rows * btnH + (rows - 1) * rowGap + 2.f * padY;
        menuCard.setSize({cardW, cardH});
        menuCard.setPosition({(winW - cardW) / 2.0f, (winH - cardH) / 2.0f + (winH * 0.06f)});
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        for (size_t i = 0; i < items.size(); ++i) {
            int row = static_cast<int>(i) / cols;
            int col = static_cast<int>(i) % cols;
            float bx = menuCard.getPosition().x + padX + col * (btnW + colGap);
            float by = menuCard.getPosition().y + padY + row * (btnH + rowGap);
            items[i].button.setSize({btnW, btnH});
            items[i].button.setPosition({bx, by});
            items[i].button.setFillColor(
                items[i].button.getGlobalBounds().contains(mousePos) ? btnHoverColor : btnDefaultColor);
            items[i].text.setCharacterSize(static_cast<unsigned int>(23 * scale));
            sf::FloatRect tBounds = items[i].text.getLocalBounds();
            items[i].text.setPosition({bx + (btnW - tBounds.size.x) / 2.0f - tBounds.position.x,
                                       by + (btnH - tBounds.size.y) / 2.0f - tBounds.position.y});
        }
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event ::Closed>()) {
                window.close();
            }
            if (const auto* resized = event->getIf<sf::Event ::Resized>()) {
                sf::FloatRect visibleArea(
                    {0.f, 0.f}, {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)});
                window.setView(sf::View(visibleArea));
            }
            if (const auto* mousePressed = event->getIf<sf::Event ::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button ::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(mousePressed->position);
                    for (auto& item : items) {
                        if (item.button.getGlobalBounds().contains(clickPos)) {
                            item.runFn(window, font);
                            window.setTitle("Data Structures & Algorithms Visualizer");
                            sf::Vector2u sz = window.getSize();
                            window.setView(sf::View(sf::FloatRect(
                                {0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
                            break;
                        }
                    }
                }
            }
        }
        window.clear(bgColor);
        window.draw(titleText);
        window.draw(subtitleText);
        window.draw(menuCard);
        for (auto& item : items) {
            window.draw(item.button);
            window.draw(item.text);
        }
        window.display();
    }
    return 0;
}
