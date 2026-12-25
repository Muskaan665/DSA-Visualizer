#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
namespace {
constexpr float DESIGN_W = 1250.f;
constexpr float DESIGN_H = 900.f;
struct Node {
    int id;
    int n;
    int left, right;
    float x, y;
};
struct Step {
    int activeID;
    int returnedID;
    int value;
    std::string message;
};
// Warm cream and terracotta theme
const sf::Color BACKGROUND(255, 251, 235);
const sf::Color TERRACOTTA(230, 128, 87);
const sf::Color PEACH(255, 225, 205);
const sf::Color LIGHT_PEACH(255, 239, 222);
const sf::Color DARK_BROWN(105, 65, 48);
const sf::Color BORDER(190, 105, 72);
const sf::Color WHITE(255, 255, 255);
void setResponsiveView(sf::RenderWindow& window, unsigned int windowWidth, unsigned int windowHeight) {
    if (windowWidth == 0 || windowHeight == 0)
        return;
    sf::View view(sf::FloatRect({0.f, 0.f}, {DESIGN_W, DESIGN_H}));
    float windowRatio = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
    float designRatio = DESIGN_W / DESIGN_H;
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
void runFibonacci(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Fibonacci Recursion Visualizer");
    setResponsiveView(window, window.getSize().x, window.getSize().y);
    auto returnToHome = [&]() {
        sf::Vector2u sz = window.getSize();
        window.setView(
            sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
    };
    std::vector<Node> nodes;
    std::vector<Step> steps;
    int nodeCounter = 0;
    int currentStep = 0;
    int fibInput = 5;
    bool generated = false;
    std::string input = "5";
    bool inputSelected = false;
    auto createTree = [&](auto& self, int n, int depth) -> int {
        int id = nodeCounter++;
        Node node;
        node.id = id;
        node.n = n;
        node.left = -1;
        node.right = -1;
        node.x = 0.f;
        node.y = 200.f + depth * 56.f;
        nodes.push_back(node);
        if (n > 1) {
            int left = self(self, n - 1, depth + 1);
            int right = self(self, n - 2, depth + 1);
            nodes[id].left = left;
            nodes[id].right = right;
        }
        return id;
    };
    auto generateExecution = [&](auto& self, int id, int parentID) -> int {
        Node node = nodes[id];
        steps.push_back({id, -1, -1, "Calling fib(" + std::to_string(node.n) + ")"});
        if (node.n == 0) {
            steps.push_back({parentID, id, 0, "fib(0) returns 0"});
            return 0;
        }
        if (node.n == 1) {
            steps.push_back({parentID, id, 1, "fib(1) returns 1"});
            return 1;
        }
        int leftValue = self(self, node.left, id);
        steps.push_back(
            {id, -1, -1,
             "fib(" + std::to_string(node.n) + "): Now calculating fib(" + std::to_string(node.n - 2) + ")"});
        int rightValue = self(self, node.right, id);
        int answer = leftValue + rightValue;
        steps.push_back({parentID, id, answer,
                         "fib(" + std::to_string(node.n) + ") = " + std::to_string(leftValue) + " + " +
                             std::to_string(rightValue) + " = " + std::to_string(answer)});
        return answer;
    };
    auto calculatePositions = [&](auto& self, int id, float left, float right) -> void {
        if (id == -1)
            return;
        Node& node = nodes[id];
        node.x = (left + right) / 2.f;
        if (node.left != -1) {
            self(self, node.left, left, node.x);
            self(self, node.right, node.x, right);
        }
    };
    auto buildTree = [&]() {
        if (input.empty())
            return;
        int value = std::stoi(input);
        if (value >= 0 && value <= 7) {
            fibInput = value;
            nodes.clear();
            steps.clear();
            nodeCounter = 0;
            currentStep = 0;
            int root = createTree(createTree, fibInput, 0);
            calculatePositions(calculatePositions, root, 45.f, DESIGN_W - 45.f);
            generateExecution(generateExecution, root, -1);
            generated = true;
        }
    };
    auto resetAll = [&]() {
        nodes.clear();
        steps.clear();
        nodeCounter = 0;
        currentStep = 0;
        fibInput = 5;
        input = "5";
        inputSelected = false;
        generated = false;
    };
    auto drawText = [&](const std::string& str, float x, float y, unsigned int size,
                        sf::Color color = DARK_BROWN) {
        sf::Text text(font, str, size);
        text.setFillColor(color);
        text.setPosition({x, y});
        window.draw(text);
    };
    auto drawCenteredText = [&](const std::string& str, sf::Vector2f boxPos, sf::Vector2f boxSize,
                                unsigned int size, sf::Color color) {
        sf::Text text(font, str, size);
        text.setFillColor(color);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setPosition({boxPos.x + (boxSize.x - bounds.size.x) / 2.f - bounds.position.x,
                          boxPos.y + (boxSize.y - bounds.size.y) / 2.f - bounds.position.y});
        window.draw(text);
    };
    auto drawButton = [&](const sf::FloatRect& rect, const std::string& label, sf::Color fill = TERRACOTTA,
                          sf::Color txtCol = WHITE) {
        sf::RectangleShape button(rect.size);
        button.setPosition(rect.position);
        button.setFillColor(fill);
        button.setOutlineColor(BORDER);
        button.setOutlineThickness(2.f);
        window.draw(button);
        drawCenteredText(label, rect.position, rect.size, 18, txtCol);
    };
    auto getCurrentSeries = [&]() -> std::vector<int> {
        std::vector<int> result(fibInput + 1, -1);
        for (int i = 0; i < currentStep; i++) {
            if (steps[i].returnedID != -1) {
                int nodeID = steps[i].returnedID;
                int n = nodes[nodeID].n;
                result[n] = steps[i].value;
            }
        }
        return result;
    };
    // UI Hitboxes
    const sf::FloatRect backBtnRect({30.f, 16.f}, {95.f, 38.f});
    const sf::FloatRect resetBtnRect({DESIGN_W - 135.f, 16.f}, {105.f, 38.f});
    const sf::FloatRect inputBoxRect({30.f, 95.f}, {150.f, 48.f});
    const sf::FloatRect genBtnRect({200.f, 95.f}, {150.f, 48.f});
    const sf::FloatRect prevBtnRect({395.f, 822.f}, {150.f, 48.f});
    const sf::FloatRect nextBtnRect({565.f, 822.f}, {150.f, 48.f});
    const sf::FloatRect restartBtnRect({735.f, 822.f}, {150.f, 48.f});
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                setResponsiveView(window, resized->size.x, resized->size.y);
            }
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    returnToHome();
                    return;
                }
                if (key->code == sf::Keyboard::Key::Right || key->code == sf::Keyboard::Key::Space) {
                    if (generated && currentStep < static_cast<int>(steps.size())) {
                        currentStep++;
                    }
                }
                if (key->code == sf::Keyboard::Key::Left) {
                    if (generated && currentStep > 0) {
                        currentStep--;
                    }
                }
                if (key->code == sf::Keyboard::Key::R) {
                    currentStep = 0;
                }
                if (key->code == sf::Keyboard::Key::Enter) {
                    buildTree();
                }
                if (key->code == sf::Keyboard::Key::Backspace && inputSelected) {
                    if (!input.empty()) {
                        input.pop_back();
                    }
                }
            }
            if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                if (inputSelected) {
                    char32_t ch = textEvent->unicode;
                    if (ch >= U'0' && ch <= U'9' && input.size() < 2) {
                        input += static_cast<char>(ch);
                    }
                }
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f pos = window.mapPixelToCoords(mouse->position);
                    if (backBtnRect.contains(pos)) {
                        returnToHome();
                        return;
                    }
                    if (resetBtnRect.contains(pos)) {
                        resetAll();
                        continue;
                    }
                    inputSelected = inputBoxRect.contains(pos);
                    if (genBtnRect.contains(pos)) {
                        buildTree();
                    } else if (prevBtnRect.contains(pos)) {
                        if (currentStep > 0)
                            currentStep--;
                    } else if (nextBtnRect.contains(pos)) {
                        if (generated && currentStep < static_cast<int>(steps.size()))
                            currentStep++;
                    } else if (restartBtnRect.contains(pos)) {
                        currentStep = 0;
                    }
                }
            }
        }
        // ---------------- DRAW ----------------
        window.clear(BACKGROUND);
        // Top Navigation Bar: Back (Top-Left), Title, Reset (Top-Right)
        sf::RectangleShape backBtn(backBtnRect.size);
        backBtn.setPosition(backBtnRect.position);
        backBtn.setFillColor(sf::Color(150, 50, 50));
        backBtn.setOutlineColor(sf::Color::Black);
        backBtn.setOutlineThickness(1.5f);
        window.draw(backBtn);
        drawCenteredText("Back", backBtnRect.position, backBtnRect.size, 16, WHITE);
        drawButton(resetBtnRect, "Reset", PEACH, DARK_BROWN);
        drawCenteredText("FIBONACCI RECURSION VISUALIZER", {0.f, 14.f}, {DESIGN_W, 42.f}, 29, TERRACOTTA);
        drawText("Enter n (0 to 7):", 30.f, 68.f, 18, DARK_BROWN);
        // Input box
        sf::RectangleShape inputBox(inputBoxRect.size);
        inputBox.setPosition(inputBoxRect.position);
        inputBox.setFillColor(inputSelected ? LIGHT_PEACH : WHITE);
        inputBox.setOutlineColor(TERRACOTTA);
        inputBox.setOutlineThickness(2.f);
        window.draw(inputBox);
        drawText(input + (inputSelected ? "_" : ""), 45.f, 105.f, 22, DARK_BROWN);
        drawButton(genBtnRect, "Generate");
        drawText("Recursion Tree", 30.f, 158.f, 21, TERRACOTTA);
        // Tree panel
        sf::RectangleShape treePanel({1190.f, 415.f});
        treePanel.setPosition({30.f, 188.f});
        treePanel.setFillColor(WHITE);
        treePanel.setOutlineColor(BORDER);
        treePanel.setOutlineThickness(2.f);
        window.draw(treePanel);
        // Execution state
        int activeID = -1;
        std::vector<int> completed;
        for (int i = 0; i < currentStep; i++) {
            activeID = steps[i].activeID;
            if (steps[i].returnedID != -1) {
                completed.push_back(steps[i].returnedID);
            }
        }
        // Dynamic shrink-to-fit node box size based on tree depth
        float maxLeaves = std::pow(2.f, static_cast<float>(std::max(0, fibInput)));
        float nodeW = std::clamp((1140.f / maxLeaves) * 0.85f, 34.f, 88.f);
        float nodeH = 38.f;
        unsigned int nodeLabelSz = static_cast<unsigned int>(std::clamp(nodeW * 0.20f, 10.f, 15.f));
        unsigned int retLabelSz = static_cast<unsigned int>(std::clamp(nodeW * 0.18f, 9.f, 13.f));
        // Draw branches
        for (const Node& node : nodes) {
            if (node.left != -1) {
                const Node& leftChild = nodes[node.left];
                const Node& rightChild = nodes[node.right];
                sf::Vertex leftLine[2] = {{{node.x, node.y + nodeH}, TERRACOTTA},
                                          {{leftChild.x, leftChild.y}, TERRACOTTA}};
                window.draw(leftLine, 2, sf::PrimitiveType::Lines);
                sf::Vertex rightLine[2] = {{{node.x, node.y + nodeH}, TERRACOTTA},
                                           {{rightChild.x, rightChild.y}, TERRACOTTA}};
                window.draw(rightLine, 2, sf::PrimitiveType::Lines);
            }
        }
        // Draw nodes
        for (const Node& node : nodes) {
            sf::RectangleShape box({nodeW, nodeH});
            box.setPosition({node.x - nodeW / 2.f, node.y});
            bool isActive = (node.id == activeID);
            bool isDone = std::find(completed.begin(), completed.end(), node.id) != completed.end();
            if (isActive) {
                box.setFillColor(TERRACOTTA);
            } else if (isDone) {
                box.setFillColor(PEACH);
            } else {
                box.setFillColor(LIGHT_PEACH);
            }
            box.setOutlineColor(BORDER);
            box.setOutlineThickness(1.5f);
            window.draw(box);
            std::string callStr = (nodeW < 48.f) ? ("f(" + std::to_string(node.n) + ")")
                                                 : ("fib(" + std::to_string(node.n) + ")");
            drawCenteredText(callStr, {node.x - nodeW / 2.f, node.y + 1.f}, {nodeW, nodeH * 0.5f},
                             nodeLabelSz, isActive ? WHITE : DARK_BROWN);
            int returnedValue = -1;
            for (int i = 0; i < currentStep; i++) {
                if (steps[i].returnedID == node.id) {
                    returnedValue = steps[i].value;
                }
            }
            if (returnedValue != -1) {
                drawCenteredText("= " + std::to_string(returnedValue),
                                 {node.x - nodeW / 2.f, node.y + nodeH * 0.48f}, {nodeW, nodeH * 0.5f},
                                 retLabelSz, isActive ? WHITE : DARK_BROWN);
            }
        }
        // Current execution panel
        sf::RectangleShape infoPanel({1190.f, 65.f});
        infoPanel.setPosition({30.f, 613.f});
        infoPanel.setFillColor(WHITE);
        infoPanel.setOutlineColor(BORDER);
        infoPanel.setOutlineThickness(2.f);
        window.draw(infoPanel);
        std::string message = "Enter n (0-7) and press Generate.";
        if (generated && currentStep > 0) {
            message = steps[currentStep - 1].message;
        }
        drawText("CURRENT EXECUTION:", 45.f, 621.f, 17, TERRACOTTA);
        drawText(message, 45.f, 645.f, 18, DARK_BROWN);
        // Series panel
        sf::RectangleShape seriesPanel({1190.f, 118.f});
        seriesPanel.setPosition({30.f, 688.f});
        seriesPanel.setFillColor(LIGHT_PEACH);
        seriesPanel.setOutlineColor(BORDER);
        seriesPanel.setOutlineThickness(2.f);
        window.draw(seriesPanel);
        drawText("FIBONACCI SERIES (Step-by-Step)", 45.f, 698.f, 20, TERRACOTTA);
        std::string seriesText;
        if (generated) {
            std::vector<int> currentSeries = getCurrentSeries();
            for (int i = 0; i <= fibInput; i++) {
                seriesText += (currentSeries[i] != -1) ? std::to_string(currentSeries[i]) : "_";
                if (i < fibInput) {
                    seriesText += " , ";
                }
            }
        } else {
            seriesText = "Series will appear after Generate.";
        }
        drawText(seriesText, 45.f, 738.f, 26, DARK_BROWN);
        drawText("Steps: " + std::to_string(currentStep) + " / " + std::to_string(steps.size()) +
                     " (Use LEFT / RIGHT or SPACE keys)",
                 45.f, 777.f, 15, DARK_BROWN);
        // Step control buttons
        drawButton(prevBtnRect, "Previous");
        drawButton(nextBtnRect, "Next Step");
        drawButton(restartBtnRect, "Restart");
        window.display();
    }
}
