#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <cctype>
#include <algorithm>
namespace {
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};
class Queue {
public:
    Node* front = nullptr;
    Node* rear = nullptr;
    int size = 0;
    bool isEmpty() const { return front == nullptr; }
};
// Each state means: "this step has just been executed and is now visible on screen".
// Pressing SPACE / the button executes the NEXT step.
enum class StepState {
    IDLE,
    // Enqueue
    ENQUEUE_NODE_CREATED, // Step 1 done: new node exists (not linked yet)
    ENQUEUE_LINKED,       // Step 2 done: rear->next = newNode (arrow visible)
    // Step 3 (rear = newNode) finishes the operation -> IDLE
    // Dequeue
    DEQUEUE_TEMP_SET,   // Step 1 done: temp = front
    DEQUEUE_FRONT_MOVED // Step 2 done: front = front->next (front label moved)
    // Step 3 (delete temp) finishes the operation -> IDLE
};
} // namespace
void runQueue(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Queue Visualizer");
    Queue q;
    std::string inputText = "";
    std::string statusMessage = "Type a value & press ENTER to Enqueue | Press 'D' to Dequeue";
    std::string stepInstruction = "";
    StepState currentState = StepState::IDLE;
    Node* tempNode = nullptr;
    int pendingVal = 0;
    // UI Text Setup
    sf::Text titleText(font, "Queue (Linked List)", 36);
    titleText.setFillColor(sf::Color(0x6b1164ff));
    sf::Text inputLabel(font, "Input Value: ", 26);
    inputLabel.setFillColor(sf::Color(0x6b1164ff));
    sf::Text statusText(font, statusMessage, 22);
    statusText.setFillColor(sf::Color(0x6b1164ff));
    sf::Text stepText(font, "", 22);
    stepText.setFillColor(sf::Color(0x6b1164ff));
    // "< Home" Button Setup (Top-Left)
    sf::RectangleShape homeButton;
    homeButton.setOutlineColor(sf::Color(0x6b1164ff));
    homeButton.setOutlineThickness(1.5f);
    sf::Text homeButtonText(font, "Back", 20);
    homeButtonText.setFillColor(sf::Color(0xfffbebff));
    // Next Step Button UI (Top-Right)
    sf::RectangleShape nextBtn;
    nextBtn.setOutlineColor(sf::Color(0x6b1164ff));
    nextBtn.setOutlineThickness(1.5f);
    sf::Text nextBtnText(font, "Next Step: Press SPACE", 20);
    nextBtnText.setFillColor(sf::Color(0xfffbebff));
    sf::Text frontLabel(font, "front", 20);
    frontLabel.setFillColor(sf::Color(40, 167, 69));
    sf::Text rearLabel(font, "rear", 20);
    rearLabel.setFillColor(sf::Color(230, 120, 0));
    sf::Text tempLabel(font, "temp", 20);
    tempLabel.setFillColor(sf::Color(220, 50, 50));
    sf::Text newNodeLabel(font, "newNode", 20);
    newNodeLabel.setFillColor(sf::Color(0x2e30a3ff));
    // Cleanup helper before returning or closing
    auto cleanupMemory = [&]() {
        if (tempNode != nullptr && tempNode != q.front) {
            bool inList = false;
            for (Node* n = q.front; n; n = n->next) {
                if (n == tempNode) {
                    inList = true;
                    break;
                }
            }
            if (!inList)
                delete tempNode;
            tempNode = nullptr;
        }
        while (q.front) {
            Node* n = q.front;
            q.front = q.front->next;
            delete n;
        }
        q.rear = nullptr;
        q.size = 0;
    };
    // State Transition Engine: executes the NEXT step
    auto advanceStep = [&]() {
        switch (currentState) {
        // ---------------- ENQUEUE ----------------
        case StepState::ENQUEUE_NODE_CREATED:
            if (!q.isEmpty()) {
                q.rear->next = tempNode;
                stepInstruction = "rear->next = newNode";
            } else {
                stepInstruction = "front = newNode";
            }
            currentState = StepState::ENQUEUE_LINKED;
            break;
        case StepState::ENQUEUE_LINKED:
            if (q.isEmpty()) {
                q.front = q.rear = tempNode;
            } else {
                q.rear = tempNode;
            }
            q.size++;
            tempNode = nullptr;
            statusMessage = "Enqueue Complete!";
            stepInstruction = "rear=newNode";
            currentState = StepState::IDLE;
            break;
        // ---------------- DEQUEUE ----------------
        case StepState::DEQUEUE_TEMP_SET:
            q.front = q.front->next;
            if (q.front == nullptr) {
                q.rear = nullptr;
            }
            stepInstruction = "front = front->next";
            currentState = StepState::DEQUEUE_FRONT_MOVED;
            break;
        case StepState::DEQUEUE_FRONT_MOVED: {
            int removedVal = tempNode->data;
            delete tempNode;
            tempNode = nullptr;
            q.size--;
            statusMessage = "Dequeued Node(" + std::to_string(removedVal) + ")";
            stepInstruction = "delete temp";
            currentState = StepState::IDLE;
            break;
        }
        default:
            break;
        }
    };
    while (window.isOpen()) {
        // Dynamic responsive dimensions
        const float winW = static_cast<float>(window.getSize().x);
        const float winH = static_cast<float>(window.getSize().y);
        const float scale = std::max(0.5f, std::min(winW / 1920.f, winH / 1080.f));
        const float marginX = winW * 0.04f;
        const float NODE_WIDTH = 150.f * scale;
        const float NODE_HEIGHT = 85.f * scale;
        const float NODE_SPACING = 75.f * scale;
        // Center the visible chain (up to 5 nodes + spacing) horizontally & vertically
        const int maxVisibleSlots = 5;
        const float totalChainWidth = maxVisibleSlots * NODE_WIDTH + (maxVisibleSlots - 1) * NODE_SPACING;
        const float START_X = (winW - totalChainWidth) / 2.0f;
        const float START_Y = (winH - NODE_HEIGHT) / 2.0f + (winH * 0.06f);
        // "Back" Button Layout
        const float homeW = 130.f * scale;
        const float homeH = 44.f * scale;
        homeButton.setSize({homeW, homeH});
        homeButton.setPosition({marginX, winH * 0.04f});
        homeButtonText.setCharacterSize(static_cast<unsigned int>(20 * scale));
        sf::FloatRect homeBounds = homeButtonText.getLocalBounds();
        homeButtonText.setPosition(
            {homeButton.getPosition().x + (homeW - homeBounds.size.x) / 2.0f - homeBounds.position.x,
             homeButton.getPosition().y + (homeH - homeBounds.size.y) / 2.0f - homeBounds.position.y});
        // "Next Step" Button Layout (Top-Right)
        const float nextW = 290.f * scale;
        const float nextH = 50.f * scale;
        nextBtn.setSize({nextW, nextH});
        nextBtn.setPosition({winW - marginX - nextW, winH * 0.13f});
        nextBtnText.setCharacterSize(static_cast<unsigned int>(20 * scale));
        sf::FloatRect nextBounds = nextBtnText.getLocalBounds();
        nextBtnText.setPosition(
            {nextBtn.getPosition().x + (nextW - nextBounds.size.x) / 2.0f - nextBounds.position.x,
             nextBtn.getPosition().y + (nextH - nextBounds.size.y) / 2.0f - nextBounds.position.y});
        // Hover states
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        homeButton.setFillColor(homeButton.getGlobalBounds().contains(mousePos) ? sf::Color(100, 110, 120)
                                                                                : sf::Color(70, 80, 90));
        // Center Title & Position Labels
        titleText.setCharacterSize(static_cast<unsigned int>(36 * scale));
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setPosition({(winW - titleBounds.size.x) / 2.0f - titleBounds.position.x, winH * 0.04f});
        inputLabel.setCharacterSize(static_cast<unsigned int>(26 * scale));
        inputLabel.setPosition({marginX, winH * 0.13f});
        statusText.setCharacterSize(static_cast<unsigned int>(22 * scale));
        statusText.setPosition({marginX, winH * 0.19f});
        stepText.setCharacterSize(static_cast<unsigned int>(22 * scale));
        stepText.setPosition({marginX, winH * 0.25f});
        frontLabel.setCharacterSize(static_cast<unsigned int>(20 * scale));
        rearLabel.setCharacterSize(static_cast<unsigned int>(20 * scale));
        tempLabel.setCharacterSize(static_cast<unsigned int>(20 * scale));
        newNodeLabel.setCharacterSize(static_cast<unsigned int>(20 * scale));
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                cleanupMemory();
                window.close();
                return;
            }
            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                sf::FloatRect visibleArea(
                    {0.f, 0.f}, {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)});
                window.setView(sf::View(visibleArea));
            }
            // Text Input Handling
            if (currentState == StepState::IDLE) {
                if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    char unicode = static_cast<char>(textEntered->unicode);
                    if (std::isdigit(static_cast<unsigned char>(unicode)) && inputText.length() < 4) {
                        inputText += unicode;
                    } else if (unicode == '\b' && !inputText.empty()) {
                        inputText.pop_back();
                    }
                    inputLabel.setString("Input Value: " + inputText);
                }
            }
            // Keyboard Triggers
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Space) {
                    advanceStep();
                }
                // START ENQUEUE -> executes Step 1 immediately (create new node)
                if (currentState == StepState::IDLE && (keyPressed->code == sf::Keyboard::Key::Enter ||
                                                        keyPressed->code == sf::Keyboard::Key::E)) {
                    if (inputText.empty()) {
                        statusMessage = "Error: Enter a value first!";
                    } else if (q.size >= 5) {
                        statusMessage = "Limit Reached (Max 5 nodes shown)";
                    } else {
                        pendingVal = std::stoi(inputText);
                        tempNode = new Node(pendingVal);
                        inputText = "";
                        inputLabel.setString("Input Value: ");
                        statusMessage = "Enqueuing " + std::to_string(pendingVal) + "...";
                        stepInstruction = "Create new Node(" + std::to_string(pendingVal) + ").";
                        currentState = StepState::ENQUEUE_NODE_CREATED;
                    }
                }
                // START DEQUEUE -> executes Step 1 immediately (temp = front)
                if (currentState == StepState::IDLE && keyPressed->code == sf::Keyboard::Key::D) {
                    if (q.isEmpty()) {
                        statusMessage = "Queue Underflow!";
                    } else {
                        tempNode = q.front;
                        statusMessage = "Dequeuing node...";
                        stepInstruction = "temp = front";
                        currentState = StepState::DEQUEUE_TEMP_SET;
                    }
                }
            }
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseBtn->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mPos = window.mapPixelToCoords(mouseBtn->position);
                    if (homeButton.getGlobalBounds().contains(mPos)) {
                        cleanupMemory();
                        return; // Return to Home screen
                    }
                    if (nextBtn.getGlobalBounds().contains(mPos)) {
                        advanceStep();
                    }
                }
            }
        }
        statusText.setString(statusMessage);
        stepText.setString(stepInstruction);
        window.clear(sf::Color(0xfffbebff));
        // Draw Header UI
        window.draw(homeButton);
        window.draw(homeButtonText);
        window.draw(titleText);
        window.draw(inputLabel);
        window.draw(statusText);
        window.draw(stepText);
        nextBtn.setFillColor((currentState != StepState::IDLE) ? sf::Color(40, 167, 69)
                                                               : sf::Color(120, 120, 120));
        window.draw(nextBtn);
        window.draw(nextBtnText);
        // Helper: draw a node
        auto drawNode = [&](float x, float y, int val, sf::Color bgColor, bool showArrow, bool isNull) {
            float dataW = NODE_WIDTH * 0.65f;
            float nextWBox = NODE_WIDTH * 0.35f;
            sf::RectangleShape dataBox({dataW, NODE_HEIGHT});
            dataBox.setPosition({x, y});
            dataBox.setFillColor(sf::Color(0x6b1164ff));
            dataBox.setOutlineColor(sf::Color::Black);
            dataBox.setOutlineThickness(1.5f);
            window.draw(dataBox);
            sf::RectangleShape nextBox({nextWBox, NODE_HEIGHT});
            nextBox.setPosition({x + dataW, y});
            nextBox.setFillColor(sf::Color(0xb85ab0ff));
            nextBox.setOutlineColor(sf::Color::Black);
            nextBox.setOutlineThickness(1.5f);
            window.draw(nextBox);
            // Center value text inside dataBox
            sf::Text nodeText(font, std::to_string(val), static_cast<unsigned int>(26 * scale));
            nodeText.setFillColor(sf::Color(0xfffbebff));
            sf::FloatRect valBounds = nodeText.getLocalBounds();
            nodeText.setPosition({x + (dataW - valBounds.size.x) / 2.0f - valBounds.position.x,
                                  y + (NODE_HEIGHT - valBounds.size.y) / 2.0f - valBounds.position.y});
            window.draw(nodeText);
            if (showArrow) {
                float arrowThickness = std::max(3.f, 5.f * scale);
                sf::RectangleShape arrowBody({NODE_SPACING, arrowThickness});
                arrowBody.setPosition({x + NODE_WIDTH, y + NODE_HEIGHT / 2.0f - arrowThickness / 2.0f});
                arrowBody.setFillColor(sf::Color(0x380534ff));
                window.draw(arrowBody);
                float headRadius = 9.f * scale;
                sf::CircleShape arrowHead(headRadius, 3);
                arrowHead.setRotation(sf::degrees(90));
                arrowHead.setPosition({x + NODE_WIDTH + NODE_SPACING, y + NODE_HEIGHT / 2.0f - headRadius});
                arrowHead.setFillColor(sf::Color(0x380534ff));
                window.draw(arrowHead);
            } else if (isNull) {
                sf::Text nullText(font, "NULL", static_cast<unsigned int>(16 * scale));
                nullText.setFillColor(sf::Color(0xfffbebff));
                sf::FloatRect nullBounds = nullText.getLocalBounds();
                nullText.setPosition(
                    {x + dataW + (nextWBox - nullBounds.size.x) / 2.0f - nullBounds.position.x,
                     y + (NODE_HEIGHT - nullBounds.size.y) / 2.0f - nullBounds.position.y});
                window.draw(nullText);
            }
        };
        // Helper: draw a pointer label + stem, above or below a node
        auto drawPtr = [&](sf::Text& label, float nodeX, bool above, float dx, sf::Color lineColor) {
            float stemH = 22.f * scale;
            float labelY =
                above ? (START_Y - stemH - 28.f * scale) : (START_Y + NODE_HEIGHT + stemH + 4.f * scale);
            float lineY = above ? (START_Y - stemH) : (START_Y + NODE_HEIGHT);
            label.setPosition({nodeX + dx, labelY});
            window.draw(label);
            sf::RectangleShape ptrLine({std::max(2.f, 3.5f * scale), stemH});
            ptrLine.setPosition({nodeX + dx + (22.f * scale), lineY});
            ptrLine.setFillColor(lineColor);
            window.draw(ptrLine);
        };
        const sf::Color Purple(0x380534ff);
        bool dequeueFrontMoved = (currentState == StepState::DEQUEUE_FRONT_MOVED);
        // 1. DEQUEUE: node that temp points to after front has moved on
        if (dequeueFrontMoved && tempNode != nullptr) {
            drawNode(START_X, START_Y, tempNode->data, sf::Color(220, 50, 50), tempNode->next != nullptr,
                     tempNode->next == nullptr);
            drawPtr(tempLabel, START_X, true, 10.f * scale, sf::Color::Red);
            if (q.isEmpty()) {
                sf::Text nullPtrText(font, "front = NULL, rear = NULL",
                                     static_cast<unsigned int>(22 * scale));
                nullPtrText.setPosition(
                    {START_X + NODE_WIDTH + (30.f * scale), START_Y + NODE_HEIGHT * 0.35f});
                nullPtrText.setFillColor(sf::Color(220, 80, 80));
                window.draw(nullPtrText);
            }
        }
        // 2. RENDER ACTIVE QUEUE NODES
        Node* curr = q.front;
        int index = dequeueFrontMoved ? 1 : 0;
        while (curr != nullptr) {
            float xPos = START_X + index * (NODE_WIDTH + NODE_SPACING);
            bool isTempTarget = (currentState == StepState::DEQUEUE_TEMP_SET && curr == tempNode);
            sf::Color nodeBgColor = isTempTarget ? sf::Color(220, 50, 50) : sf::Color(70, 130, 180);
            drawNode(xPos, START_Y, curr->data, nodeBgColor, curr->next != nullptr, curr->next == nullptr);
            if (curr == q.front) {
                drawPtr(frontLabel, xPos, true, 10.f * scale, Purple);
            }
            if (curr == q.rear) {
                drawPtr(rearLabel, xPos, false, 16.f * scale, Purple);
            }
            if (isTempTarget) {
                drawPtr(tempLabel, xPos, true, 75.f * scale, sf::Color::Red);
            }
            if (curr == q.rear) {
                break;
            }
            curr = curr->next;
            index++;
        }
        // 3. RENDER ENQUEUE NEW NODE
        if ((currentState == StepState::ENQUEUE_NODE_CREATED || currentState == StepState::ENQUEUE_LINKED) &&
            tempNode != nullptr) {
            float newX = START_X + q.size * (NODE_WIDTH + NODE_SPACING);
            drawNode(newX, START_Y, tempNode->data, sf::Color(40, 167, 69), false, true);
            drawPtr(newNodeLabel, newX, false, 0.f, sf::Color(0x380534ff));
            if (currentState == StepState::ENQUEUE_LINKED && q.isEmpty()) {
                drawPtr(frontLabel, newX, true, 10.f * scale, sf::Color(0x380534ff));
            }
        }
        if (q.isEmpty() && tempNode == nullptr) {
            sf::Text emptyText(font, "Queue is Empty", static_cast<unsigned int>(26 * scale));
            sf::FloatRect emptyBounds = emptyText.getLocalBounds();
            emptyText.setPosition(
                {(winW - emptyBounds.size.x) / 2.0f - emptyBounds.position.x,
                 START_Y + (NODE_HEIGHT - emptyBounds.size.y) / 2.0f - emptyBounds.position.y});
            emptyText.setFillColor(sf::Color(0x6b1164ff));
            window.draw(emptyText);
        }
        window.display();
    }
    cleanupMemory();
}
