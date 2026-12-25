#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>
namespace {
struct Frame {
    std::vector<std::string> cells;
    int highlightedIndex;
    std::string message;
};
enum class Operation { InsertBeginning, InsertEnd, DeleteBeginning, DeleteEnd };
// Warm cream and terracotta theme
const sf::Color BACKGROUND(255, 251, 235);
const sf::Color TERRACOTTA(230, 128, 87);
const sf::Color DARK_BROWN(105, 65, 48);
const sf::Color PEACH(255, 225, 205);
const sf::Color LIGHT_PEACH(255, 239, 222);
const sf::Color BORDER(190, 105, 72);
const sf::Color WHITE(255, 255, 255);
void setResponsiveView(sf::RenderWindow& window, unsigned int windowWidth, unsigned int windowHeight,
                       float designWidth, float designHeight) {
    if (windowWidth == 0 || windowHeight == 0)
        return;
    sf::View view(sf::FloatRect({0.f, 0.f}, {designWidth, designHeight}));
    float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
    float designRatio = designWidth / designHeight;
    sf::FloatRect viewport({0.f, 0.f}, {1.f, 1.f});
    if (windowRatio > designRatio) {
        viewport.size.x = designRatio / windowRatio;
        viewport.position.x = (1.f - viewport.size.x) / 2.f;
    } else {
        viewport.size.y = windowRatio / designRatio;
        viewport.position.y = (1.f - viewport.size.y) / 2.f;
    }
    view.setViewport(viewport);
    window.setView(view);
}
} // namespace
void runArray(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("DSA Array Visualizer");
    const float designW = 1200.f;
    const float designH = 800.f;
    setResponsiveView(window, window.getSize().x, window.getSize().y, designW, designH);
    auto returnToHome = [&]() {
        sf::Vector2u sz = window.getSize();
        window.setView(
            sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
    };
    auto centerTextInRect = [](sf::Text& txt, const sf::RectangleShape& rect) {
        sf::FloatRect b = txt.getLocalBounds();
        txt.setPosition({rect.getPosition().x + (rect.getSize().x - b.size.x) / 2.f - b.position.x,
                         rect.getPosition().y + (rect.getSize().y - b.size.y) / 2.f - b.position.y});
    };
    std::string arrayInput = "10 20 30 40";
    std::string valueInput = "5";
    std::string message = "Enter array values, select an operation, then click Run Operation.";
    std::vector<Frame> frames;
    std::vector<std::string> displayCells;
    bool arraySelected = false;
    bool valueSelected = false;
    bool animating = false;
    int currentFrame = 0;
    int highlight = -1;
    sf::Clock animationClock;
    Operation selectedOperation = Operation::InsertBeginning;
    // 1. Back button at Top-Left (returns to Home page)
    sf::RectangleShape backBtn({95.f, 38.f});
    backBtn.setPosition({30.f, 16.f});
    backBtn.setFillColor(sf::Color(150, 50, 50));
    backBtn.setOutlineThickness(1.5f);
    backBtn.setOutlineColor(sf::Color::Black);
    sf::Text backBtnText(font, "Back", 16);
    backBtnText.setFillColor(WHITE);
    centerTextInRect(backBtnText, backBtn);
    // 2. Reset button at Top-Right corner
    sf::RectangleShape resetBtn({105.f, 38.f});
    resetBtn.setPosition({designW - 135.f, 16.f});
    resetBtn.setFillColor(PEACH);
    resetBtn.setOutlineThickness(2.f);
    resetBtn.setOutlineColor(BORDER);
    sf::Text resetBtnText(font, "Reset", 16);
    resetBtnText.setFillColor(DARK_BROWN);
    centerTextInRect(resetBtnText, resetBtn);
    sf::Text title(font, "ARRAY VISUALIZER", 30);
    sf::FloatRect tb = title.getLocalBounds();
    title.setPosition({(designW - tb.size.x) / 2.f - tb.position.x, 16.f});
    title.setFillColor(TERRACOTTA);
    sf::Text arrayLabel(font, "Array (numbers separated by spaces):", 18);
    arrayLabel.setPosition({70.f, 75.f});
    arrayLabel.setFillColor(DARK_BROWN);
    sf::Text valueLabel(font, "Value to insert:", 18);
    valueLabel.setPosition({70.f, 158.f});
    valueLabel.setFillColor(DARK_BROWN);
    sf::Text operationLabel(font, "Select operation:", 18);
    operationLabel.setPosition({70.f, 233.f});
    operationLabel.setFillColor(DARK_BROWN);
    sf::RectangleShape arrayBox({650.f, 40.f});
    arrayBox.setPosition({70.f, 103.f});
    arrayBox.setFillColor(WHITE);
    sf::RectangleShape valueBox({200.f, 40.f});
    valueBox.setPosition({70.f, 186.f});
    valueBox.setFillColor(WHITE);
    sf::Text arrayText(font, "", 20);
    arrayText.setPosition({80.f, 109.f});
    arrayText.setFillColor(DARK_BROWN);
    sf::Text valueText(font, "", 20);
    valueText.setPosition({80.f, 192.f});
    valueText.setFillColor(DARK_BROWN);
    const std::vector<std::string> operationNames = {"Insert at Beginning", "Insert at End",
                                                     "Delete from Beginning", "Delete from End"};
    std::vector<sf::RectangleShape> operationButtons;
    std::vector<sf::Text> operationTexts;
    const float buttonX[4] = {70.f, 350.f, 630.f, 910.f};
    for (int i = 0; i < 4; i++) {
        sf::RectangleShape button({250.f, 42.f});
        button.setPosition({buttonX[i], 268.f});
        button.setFillColor(PEACH);
        button.setOutlineThickness(2.f);
        button.setOutlineColor(BORDER);
        operationButtons.push_back(button);
        sf::Text text(font, operationNames[i], 16);
        text.setFillColor(DARK_BROWN);
        centerTextInRect(text, button);
        operationTexts.push_back(text);
    }
    sf::RectangleShape runButton({200.f, 44.f});
    runButton.setPosition({70.f, 328.f});
    runButton.setFillColor(TERRACOTTA);
    sf::Text runText(font, "RUN OPERATION", 18);
    runText.setFillColor(WHITE);
    centerTextInRect(runText, runButton);
    sf::Text algorithmTitle(font, "Algorithm Working", 22);
    algorithmTitle.setPosition({70.f, 398.f});
    algorithmTitle.setFillColor(TERRACOTTA);
    sf::Text status(font, "", 17);
    status.setPosition({70.f, 433.f});
    status.setFillColor(DARK_BROWN);
    sf::Text resultLabel(font, "Array Visualization", 20);
    resultLabel.setPosition({70.f, 480.f});
    resultLabel.setFillColor(TERRACOTTA);
    // Create animation frames
    auto makeFrames = [&](const std::vector<int>& values, int newValue) {
        frames.clear();
        std::vector<std::string> cells;
        for (int v : values) {
            cells.push_back(std::to_string(v));
        }
        switch (selectedOperation) {
        case Operation::InsertBeginning: {
            cells.push_back("");
            frames.push_back({cells, -1, "Step 1: Original array; an empty slot is available."});
            for (int i = static_cast<int>(values.size()) - 1; i >= 0; i--) {
                cells[i + 1] = cells[i];
                frames.push_back(
                    {cells, i + 1, "Step 2: Shift element to index " + std::to_string(i + 1) + "."});
            }
            cells[0] = std::to_string(newValue);
            frames.push_back({cells, 0, "Step 3: Insert new value at index 0."});
            break;
        }
        case Operation::InsertEnd: {
            int lastIndex = static_cast<int>(cells.size());
            cells.push_back("");
            frames.push_back({cells, -1, "Step 1: Original array."});
            frames.push_back(
                {cells, lastIndex, "Step 2: Select empty index " + std::to_string(lastIndex) + "."});
            cells[lastIndex] = std::to_string(newValue);
            frames.push_back(
                {cells, lastIndex, "Step 3: Insert value at index " + std::to_string(lastIndex) + "."});
            break;
        }
        case Operation::DeleteBeginning: {
            frames.push_back({cells, -1, "Step 1: Original array."});
            if (!cells.empty()) {
                frames.push_back({cells, 0, "Step 2: Select first element at index 0."});
                cells.erase(cells.begin());
            }
            frames.push_back({cells, cells.empty() ? -1 : 0, "Step 3: First element deleted."});
            break;
        }
        case Operation::DeleteEnd: {
            frames.push_back({cells, -1, "Step 1: Original array."});
            int lastIndex = static_cast<int>(cells.size()) - 1;
            if (!cells.empty()) {
                frames.push_back({cells, lastIndex,
                                  "Step 2: Select last element at index " + std::to_string(lastIndex) + "."});
                cells.pop_back();
            }
            frames.push_back({cells, -1, "Step 3: Last element deleted."});
            break;
        }
        }
        currentFrame = 0;
        animating = true;
        animationClock.restart();
        message = "Animation started.";
    };
    auto resetAll = [&]() {
        arrayInput = "10 20 30 40";
        valueInput = "5";
        frames.clear();
        displayCells.clear();
        arraySelected = false;
        valueSelected = false;
        animating = false;
        currentFrame = 0;
        highlight = -1;
        selectedOperation = Operation::InsertBeginning;
        message = "Reset complete. Enter array values, select an operation, then click Run Operation.";
    };
    // Main loop
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            // Handle window resizing
            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                setResponsiveView(window, resized->size.x, resized->size.y, designW, designH);
            }
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (const auto* keyEv = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEv->code == sf::Keyboard::Key::Escape) {
                    returnToHome();
                    return;
                }
            }
            // Mouse input
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f pos = window.mapPixelToCoords(mouse->position);
                    if (backBtn.getGlobalBounds().contains(pos)) {
                        returnToHome();
                        return;
                    }
                    if (resetBtn.getGlobalBounds().contains(pos)) {
                        resetAll();
                        continue;
                    }
                    arraySelected = arrayBox.getGlobalBounds().contains(pos);
                    valueSelected = valueBox.getGlobalBounds().contains(pos);
                    // Operation buttons
                    for (int i = 0; i < 4; i++) {
                        if (operationButtons[i].getGlobalBounds().contains(pos) && !animating) {
                            selectedOperation = static_cast<Operation>(i);
                            message = "Selected: " + operationNames[i] + ". Enter inputs and run.";
                            frames.clear();
                        }
                    }
                    // Run button
                    if (runButton.getGlobalBounds().contains(pos)) {
                        if (animating) {
                            message = "Please wait for the current animation to finish.";
                        } else {
                            std::vector<int> values;
                            std::stringstream input(arrayInput);
                            std::string token;
                            bool valid = true;
                            while (input >> token) {
                                std::stringstream part(token);
                                int n;
                                char extra;
                                if (!(part >> n) || (part >> extra)) {
                                    valid = false;
                                    break;
                                }
                                values.push_back(n);
                            }
                            int newValue = 0;
                            char extra;
                            std::stringstream valueStream(valueInput);
                            bool needsValue = selectedOperation == Operation::InsertBeginning ||
                                              selectedOperation == Operation::InsertEnd;
                            bool valueValid =
                                static_cast<bool>(valueStream >> newValue) && !(valueStream >> extra);
                            if (!valid || values.empty() || values.size() > 5) {
                                frames.clear();
                                message = "Enter 1 to 5 valid integers in the array.";
                            } else if (needsValue && !valueValid) {
                                frames.clear();
                                message = "Enter one valid integer in Value to insert.";
                            } else {
                                makeFrames(values, newValue);
                            }
                        }
                    }
                }
            }
            // Keyboard text input
            if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                if (animating) {
                    continue;
                }
                char32_t c = textEvent->unicode;
                if (c == 8) {
                    if (arraySelected && !arrayInput.empty()) {
                        arrayInput.pop_back();
                    }
                    if (valueSelected && !valueInput.empty()) {
                        valueInput.pop_back();
                    }
                } else if (c >= 32 && c <= 126) {
                    if (arraySelected && arrayInput.size() < 35) {
                        arrayInput += static_cast<char>(c);
                    }
                    if (valueSelected && valueInput.size() < 12) {
                        valueInput += static_cast<char>(c);
                    }
                }
            }
        }
        // Animation timing
        if (animating && animationClock.getElapsedTime().asSeconds() >= 0.5f) {
            animationClock.restart();
            if (currentFrame + 1 < static_cast<int>(frames.size())) {
                currentFrame++;
            } else {
                animating = false;
            }
        }
        // Drawing
        window.clear(BACKGROUND);
        arrayBox.setOutlineThickness(2.f);
        arrayBox.setOutlineColor(arraySelected ? TERRACOTTA : BORDER);
        valueBox.setOutlineThickness(2.f);
        valueBox.setOutlineColor(valueSelected ? TERRACOTTA : BORDER);
        arrayText.setString(arrayInput + (arraySelected && !animating ? "_" : ""));
        valueText.setString(valueInput + (valueSelected && !animating ? "_" : ""));
        window.draw(backBtn);
        window.draw(backBtnText);
        window.draw(resetBtn);
        window.draw(resetBtnText);
        window.draw(title);
        window.draw(arrayLabel);
        window.draw(valueLabel);
        window.draw(operationLabel);
        window.draw(arrayBox);
        window.draw(valueBox);
        window.draw(arrayText);
        window.draw(valueText);
        // Draw operation buttons
        for (int i = 0; i < 4; i++) {
            operationButtons[i].setFillColor(static_cast<int>(selectedOperation) == i ? TERRACOTTA : PEACH);
            operationTexts[i].setFillColor(static_cast<int>(selectedOperation) == i ? WHITE : DARK_BROWN);
            window.draw(operationButtons[i]);
            window.draw(operationTexts[i]);
        }
        window.draw(runButton);
        window.draw(runText);
        window.draw(algorithmTitle);
        window.draw(resultLabel);
        // Current frame
        if (!frames.empty()) {
            displayCells = frames[currentFrame].cells;
            highlight = frames[currentFrame].highlightedIndex;
            status.setString(frames[currentFrame].message);
        } else {
            displayCells.clear();
            std::stringstream input(arrayInput);
            std::string token;
            while (input >> token && displayCells.size() < 6) {
                displayCells.push_back(token);
            }
            highlight = -1;
            status.setString(message);
        }
        window.draw(status);
        // Draw array cells
        for (int i = 0; i < static_cast<int>(displayCells.size()) && i < 6; i++) {
            float x = 70.f + i * 105.f;
            sf::RectangleShape cell({90.f, 55.f});
            cell.setPosition({x, 535.f});
            cell.setFillColor(i == highlight ? TERRACOTTA : PEACH);
            cell.setOutlineThickness(2.f);
            cell.setOutlineColor(BORDER);
            window.draw(cell);
            if (!displayCells[i].empty()) {
                sf::Text numberText(font, displayCells[i], 22);
                numberText.setFillColor(i == highlight ? WHITE : DARK_BROWN);
                centerTextInRect(numberText, cell);
                window.draw(numberText);
            }
            sf::Text indexText(font, std::to_string(i), 16);
            sf::FloatRect ib = indexText.getLocalBounds();
            indexText.setPosition({x + (90.f - ib.size.x) / 2.f - ib.position.x, 600.f});
            indexText.setFillColor(DARK_BROWN);
            window.draw(indexText);
        }
        window.display();
    }
}
