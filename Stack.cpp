#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>
#include <string>
#include <vector>
namespace {
constexpr int MAX_SIZE = 5;
constexpr float BASE_H = 650.f;
constexpr float SLOT_W = 180.f;
constexpr float SLOT_H = 68.f;
const sf::Color BG(255, 251, 235);
const sf::Color TEXT_DARK(106, 176, 175);
const sf::Color TEXT_MUTED(125, 125, 130);
const sf::Color TITLE_COL(106, 176, 175);
const sf::Color LABEL_COL(190, 85, 105);
const sf::Color STATUS_COL(145, 105, 105);
const sf::Color ERROR_COL(175, 65, 75);
const sf::Color DONE_COL(85, 125, 95);
const sf::Color BORDER_COL(106, 176, 175);
const sf::Color SLOT_LINE(205, 190, 170);
const sf::Color SLOT_EMPTY(255, 254, 248);
const sf::Color SLOT_FILLED(225, 232, 222);
const sf::Color SLOT_NEW(190, 215, 190);
const sf::Color TOP_TAG(175, 115, 115);
const sf::Color BTN_PUSH(195, 220, 195);
const sf::Color BTN_POP(235, 200, 195);
const sf::Color BTN_PEEK(195, 210, 230);
const sf::Color PANEL_COL(246, 241, 226);
const sf::Color HILITE(245, 225, 180);
const sf::Color HILITE_ERR(245, 205, 205);
} // namespace
void runStack(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Stack Operations Visualizer");
    const sf::Vector2u scr = window.getSize();
    const float viewH = BASE_H;
    const float viewW = std::max(1000.f, viewH * static_cast<float>(scr.x) / static_cast<float>(scr.y));
    const sf::View uiView(sf::FloatRect({0.f, 0.f}, {viewW, viewH}));
    auto returnToHome = [&]() {
        sf::Vector2u sz = window.getSize();
        window.setView(
            sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
    };
    auto drawText = [&](const std::string& str, float x, float y, unsigned int size, sf::Color color) {
        sf::Text text(font, str, size);
        text.setFillColor(color);
        text.setPosition({x, y});
        window.draw(text);
    };
    auto drawCentered = [&](const std::string& str, float centerX, float centerY, unsigned int size,
                            sf::Color color) {
        sf::Text text(font, str, size);
        text.setFillColor(color);
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
        text.setPosition({centerX, centerY});
        window.draw(text);
    };
    auto drawButton = [&](const sf::FloatRect& rect, const std::string& label, sf::Color fill,
                          bool enabled = true) {
        sf::RectangleShape button({rect.size.x, rect.size.y});
        button.setPosition(rect.position);
        button.setFillColor(enabled ? fill : sf::Color(235, 230, 220));
        button.setOutlineThickness(1.f);
        button.setOutlineColor(sf::Color(195, 185, 170));
        window.draw(button);
        drawCentered(label, rect.position.x + rect.size.x / 2.f, rect.position.y + rect.size.y / 2.f, 16,
                     enabled ? TEXT_DARK : TEXT_MUTED);
    };
    const float stackX = viewW * 0.20f;
    const float stackBottom = viewH * 0.86f;
    int arr[MAX_SIZE]{};
    bool filled[MAX_SIZE]{};
    int top = -1;
    int lastChanged = -1;
    std::string input;
    int pending = 0;
    int removedValue = 0;
    int peekValue = 0;
    bool hasPeekValue = false;
    bool running = false;
    int step = 0;
    bool errorState = false;
    std::string operation = "NONE";
    std::string status = "Enter a value, then click PUSH.";
    std::vector<std::string> algoLines;
    // Navigation & Action Buttons
    const sf::FloatRect backRect({30.f, 15.f}, {90.f, 36.f});
    const sf::FloatRect resetRect({viewW - 135.f, 15.f}, {105.f, 36.f});
    const sf::FloatRect nextRect({viewW - 295.f, 15.f}, {145.f, 36.f});
    const sf::FloatRect pushRect({viewW * 0.53f, 95.f}, {120.f, 45.f});
    const sf::FloatRect popRect({viewW * 0.53f + 135.f, 95.f}, {120.f, 45.f});
    const sf::FloatRect peekRect({viewW * 0.53f + 270.f, 95.f}, {120.f, 45.f});
    auto slotY = [&](int index) { return stackBottom - (index + 1) * SLOT_H; };
    auto startPush = [&]() {
        if (running) {
            status = "Finish the current operation first.";
            return;
        }
        if (input.empty()) {
            status = "Type a number before clicking PUSH.";
            errorState = true;
            return;
        }
        if (input.size() > 5) {
            status = "Please enter a shorter number.";
            errorState = true;
            return;
        }
        try {
            pending = std::stoi(input);
        } catch (...) {
            status = "Invalid number. Please try again.";
            errorState = true;
            return;
        }
        input.clear();
        operation = "PUSH";
        algoLines = {"1. Check if stack is full", "2. top = top + 1", "3. stack[top] = value"};
        running = true;
        step = 0;
        errorState = false;
        lastChanged = -1;
        hasPeekValue = false;
        status = "PUSH started. Press SPACE or Next.";
    };
    auto startPop = [&]() {
        if (running) {
            status = "Finish the current operation first.";
            return;
        }
        operation = "POP";
        algoLines = {"1. Check if stack is empty", "2. Save stack[top]", "3. Remove top and decrease top"};
        running = true;
        step = 0;
        errorState = false;
        lastChanged = -1;
        hasPeekValue = false;
        status = "POP started. Press SPACE or Next.";
    };
    auto startPeek = [&]() {
        if (running) {
            status = "Finish the current operation first.";
            return;
        }
        operation = "PEEK";
        algoLines = {"1. Check if stack is empty", "2. Read stack[top]", "3. Display top value"};
        running = true;
        step = 0;
        errorState = false;
        lastChanged = -1;
        hasPeekValue = false;
        status = "PEEK started. Press SPACE or Next.";
    };
    auto advance = [&]() {
        if (!running)
            return;
        if (operation == "PUSH") {
            if (step == 0) {
                if (top == MAX_SIZE - 1) {
                    running = false;
                    errorState = true;
                    status = "Stack Overflow! The stack is full.";
                    return;
                }
                step = 1;
                status = "Stack is not full. Press SPACE.";
            } else if (step == 1) {
                ++top;
                step = 2;
                status = "top updated. Press SPACE to insert the value.";
            } else if (step == 2) {
                arr[top] = pending;
                filled[top] = true;
                lastChanged = top;
                step = 3;
                running = false;
                status = "PUSH complete. Inserted " + std::to_string(pending) + ".";
            }
        } else if (operation == "POP") {
            if (step == 0) {
                if (top == -1) {
                    running = false;
                    errorState = true;
                    status = "Stack Underflow! The stack is empty.";
                    return;
                }
                step = 1;
                status = "Stack is not empty. Press SPACE.";
            } else if (step == 1) {
                removedValue = arr[top];
                step = 2;
                status = "Saved top value " + std::to_string(removedValue) + ". Press SPACE to remove it.";
            } else if (step == 2) {
                filled[top] = false;
                arr[top] = 0;
                --top;
                lastChanged = -1;
                step = 3;
                running = false;
                status = "POP complete. Removed " + std::to_string(removedValue) + ".";
            }
        } else if (operation == "PEEK") {
            if (step == 0) {
                if (top == -1) {
                    running = false;
                    errorState = true;
                    status = "Cannot PEEK: the stack is empty.";
                    return;
                }
                step = 1;
                status = "Stack is not empty. Press SPACE.";
            } else if (step == 1) {
                peekValue = arr[top];
                hasPeekValue = true;
                step = 2;
                status = "Top value read. Press SPACE to display it.";
            } else if (step == 2) {
                step = 3;
                running = false;
                status = "PEEK result: " + std::to_string(peekValue) + ". Stack unchanged.";
            }
        }
    };
    auto resetAll = [&]() {
        for (int i = 0; i < MAX_SIZE; ++i) {
            arr[i] = 0;
            filled[i] = false;
        }
        top = -1;
        lastChanged = -1;
        input.clear();
        pending = 0;
        removedValue = 0;
        peekValue = 0;
        hasPeekValue = false;
        running = false;
        step = 0;
        errorState = false;
        operation = "NONE";
        algoLines.clear();
        status = "Stack reset. Enter a value, then click PUSH.";
    };
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                if (!running) {
                    char32_t ch = textEvent->unicode;
                    if (ch >= U'0' && ch <= U'9' && input.size() < 5)
                        input += static_cast<char>(ch);
                    else if (ch == 8 && !input.empty())
                        input.pop_back();
                }
            }
            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::Escape) {
                    returnToHome();
                    return;
                } else if (keyEvent->code == sf::Keyboard::Key::Space) {
                    advance();
                } else if (keyEvent->code == sf::Keyboard::Key::R) {
                    resetAll();
                } else if (keyEvent->code == sf::Keyboard::Key::Enter) {
                    if (!running && !input.empty())
                        startPush();
                }
            }
            if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseEvent->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePosition = window.mapPixelToCoords(mouseEvent->position, uiView);
                    if (backRect.contains(mousePosition)) {
                        returnToHome();
                        return;
                    } else if (resetRect.contains(mousePosition)) {
                        resetAll();
                    } else if (nextRect.contains(mousePosition)) {
                        advance();
                    } else if (pushRect.contains(mousePosition)) {
                        startPush();
                    } else if (popRect.contains(mousePosition)) {
                        startPop();
                    } else if (peekRect.contains(mousePosition)) {
                        startPeek();
                    }
                }
            }
        }
        const float tagY = slotY(top) + (SLOT_H - 32.f) / 2.f;
        window.clear(BG);
        window.setView(uiView);
        // Top Navigation Bar
        sf::RectangleShape backBtn(backRect.size);
        backBtn.setPosition(backRect.position);
        backBtn.setFillColor(sf::Color(150, 50, 50));
        backBtn.setOutlineColor(sf::Color::Black);
        backBtn.setOutlineThickness(1.f);
        window.draw(backBtn);
        drawCentered("Back", backRect.position.x + backRect.size.x / 2.f,
                     backRect.position.y + backRect.size.y / 2.f, 15, sf::Color::White);
        drawButton(nextRect, "Next: SPACE", BTN_PUSH, running);
        drawButton(resetRect, "Reset [R]", BTN_POP, true);
        drawText("Stack Operations Visualizer", 140.f, 16.f, 26, TITLE_COL);
        drawText("Input: " + input + (!running ? "_" : ""), 50.f, 105.f, 21, TEXT_DARK);
        drawButton(pushRect, "PUSH", BTN_PUSH, !running);
        drawButton(popRect, "POP", BTN_POP, !running);
        drawButton(peekRect, "PEEK", BTN_PEEK, !running);
        drawText(status, 50.f, 165.f, 17, errorState ? ERROR_COL : STATUS_COL);
        // Stack Container
        sf::RectangleShape stackBox({SLOT_W, MAX_SIZE * SLOT_H});
        stackBox.setPosition({stackX, stackBottom - MAX_SIZE * SLOT_H});
        stackBox.setFillColor(sf::Color::Transparent);
        stackBox.setOutlineThickness(-4.f);
        stackBox.setOutlineColor(errorState ? sf::Color(210, 145, 145) : BORDER_COL);
        for (int i = 0; i < MAX_SIZE; ++i) {
            const float y = slotY(i);
            sf::RectangleShape slot({SLOT_W - 8.f, SLOT_H - 6.f});
            slot.setPosition({stackX + 4.f, y + 3.f});
            slot.setOutlineThickness(-2.f);
            slot.setOutlineColor(SLOT_LINE);
            slot.setFillColor(filled[i] ? (i == lastChanged ? SLOT_NEW : SLOT_FILLED) : SLOT_EMPTY);
            window.draw(slot);
            const float centerX = stackX + SLOT_W / 2.f;
            const float centerY = y + SLOT_H / 2.f;
            if (filled[i]) {
                drawCentered(std::to_string(arr[i]), centerX, centerY, 27, TEXT_DARK);
            }
            std::string indexLabel = "[" + std::to_string(i) + "]";
            if (i == MAX_SIZE - 1)
                indexLabel += " MAX-1";
            drawText(indexLabel, stackX + SLOT_W + 18.f, centerY - 10.f, 16, TEXT_MUTED);
        }
        window.draw(stackBox);
        // TOP Pointer Tag
        sf::RectangleShape topTag({85.f, 34.f});
        topTag.setPosition({stackX - 125.f, tagY});
        topTag.setFillColor(TOP_TAG);
        window.draw(topTag);
        drawCentered("TOP", stackX - 82.5f, tagY + 17.f, 18, sf::Color::White);
        sf::RectangleShape line({40.f, 3.f});
        line.setPosition({stackX - 40.f, tagY + 15.f});
        line.setFillColor(TOP_TAG);
        window.draw(line);
        if (top == -1) {
            drawText("(empty)", stackX - 125.f, tagY + 40.f, 15, TEXT_MUTED);
        }
        // Algorithm Trace Panel
        const float panelX = viewW * 0.53f;
        const float panelW = viewW * 0.42f;
        sf::RectangleShape panel({panelW, 310.f});
        panel.setPosition({panelX, 230.f});
        panel.setFillColor(PANEL_COL);
        panel.setOutlineThickness(1.f);
        panel.setOutlineColor(sf::Color(215, 205, 185));
        window.draw(panel);
        drawText("Algorithm: " + (operation == "NONE" ? std::string("Choose an operation") : operation),
                 panelX + 25.f, 250.f, 22, LABEL_COL);
        if (algoLines.empty()) {
            drawText("PUSH: Add a value to the top", panelX + 25.f, 310.f, 18, TEXT_DARK);
            drawText("POP: Remove the top value", panelX + 25.f, 355.f, 18, TEXT_DARK);
            drawText("PEEK: View the top value", panelX + 25.f, 400.f, 18, TEXT_DARK);
        } else {
            int activeLine = running ? step : -1;
            if (errorState)
                activeLine = 0;
            for (int i = 0; i < static_cast<int>(algoLines.size()); ++i) {
                const float lineY = 310.f + i * 65.f;
                if (i == activeLine) {
                    sf::RectangleShape highlight({panelW - 40.f, 48.f});
                    highlight.setPosition({panelX + 15.f, lineY - 8.f});
                    highlight.setFillColor(errorState ? HILITE_ERR : HILITE);
                    window.draw(highlight);
                }
                const bool done = !running && !errorState && step == 3 && i < 3;
                drawText(algoLines[i], panelX + 25.f, lineY, 17, done ? DONE_COL : TEXT_DARK);
            }
        }
        window.display();
    }
}
