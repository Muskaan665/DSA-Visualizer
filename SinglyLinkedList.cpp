#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
namespace {
const int MAX_NODES = 15;
const float BASE_H = 600.f;
const float MAX_NODE_W = 100.f;
const float MIN_NODE_W = 46.f;
const float NODE_HEIGHT = 60.f;
const float MAX_NODE_SPACING = 50.f;
const float MIN_NODE_SPACING = 14.f;
const float MARGIN_X = 50.f;
const float START_Y = 275.f;
const float LOW_Y = START_Y + 130.f;
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};
enum class State { IDLE, INS_CREATED, INS_TEMP, INS_NEXT, INS_LINKED, DEL_LOCATE, DEL_UNLINK, DEL_COMPLETE };
enum class Mode { MENU, INSERT, DELETE };
} // namespace
void runSinglyLL(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Singly Linked List Visualizer (Step-by-Step)");
    const sf::Vector2u scr = window.getSize();
    const float H = BASE_H;
    const float W = std::max(950.f, H * static_cast<float>(scr.x) / static_cast<float>(scr.y));
    const sf::View uiView(sf::FloatRect({0.f, 0.f}, {W, H}));
    auto returnToHome = [&]() {
        sf::Vector2u sz = window.getSize();
        window.setView(
            sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
    };
    Node* head = nullptr;
    Node* tempNode = nullptr;
    Node* temp = nullptr;
    Node* delPtr = nullptr;
    int size = 0, pendingPos = 0, activeField = 0;
    std::string inputText, inputPos, stepInstruction;
    const std::string menuMessage = "What do you want to do? Press [I]nsert or [D]elete";
    std::string statusMessage = menuMessage;
    State state = State::IDLE;
    Mode mode = Mode::MENU;
    const sf::Color BASE(0xfffbebff);
    const sf::Color BLUE(70, 130, 180), GREEN(40, 167, 69), RED(220, 50, 50), ORANGE(255, 140, 0);
    const sf::Color DIM(90, 120, 130), CYANC(0, 120, 140);
    auto cleanupList = [&]() {
        bool inList = false;
        for (Node* n = head; n; n = n->next) {
            if (n == tempNode)
                inList = true;
        }
        if (tempNode && !inList)
            delete tempNode;
        while (head) {
            Node* n = head;
            head = head->next;
            delete n;
        }
        head = tempNode = temp = delPtr = nullptr;
        size = 0;
    };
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
    // 2. Menu button at Top-Right corner (shows Insert/Delete menu options)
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
    sf::Text titleText = makeText("Step-by-Step Singly Linked List", 22, 135.f, 15.f, sf::Color(180, 120, 0));
    sf::Text inputLabel = makeText("", 18, 30.f, 55.f, CYANC);
    sf::Text posLabel = makeText("", 18, 300.f, 55.f, DIM);
    sf::Text statusText = makeText("", 15, 30.f, 85.f, sf::Color(40, 40, 40));
    sf::Text stepText = makeText("", 16, 30.f, 118.f, sf::Color(180, 50, 50));
    sf::Text headLabel = makeText("head", 14, 0.f, 0.f, sf::Color(20, 150, 40));
    sf::Text tempLabel = makeText("temp", 14, 0.f, 0.f, ORANGE);
    sf::Text delLabel = makeText("del", 14, 0.f, 0.f, sf::Color::Red);
    sf::Text newNodeLabel = makeText("newNode", 14, 0.f, 0.f, GREEN);
    sf::RectangleShape insertBtn({250.f, 45.f}), deleteBtn({250.f, 45.f});
    insertBtn.setPosition({30.f, 165.f});
    deleteBtn.setPosition({300.f, 165.f});
    for (auto* b : {&insertBtn, &deleteBtn}) {
        b->setFillColor(BLUE);
        b->setOutlineColor(sf::Color::Black);
        b->setOutlineThickness(1.f);
    }
    auto drawNode = [&](sf::Vector2f p, float nodeW, int val, sf::Color bg, bool isNull) {
        float dataW = nodeW * 0.64f;
        float nextW = nodeW * 0.36f;
        sf::RectangleShape dataBox({dataW, NODE_HEIGHT});
        dataBox.setPosition(p);
        dataBox.setFillColor(bg);
        dataBox.setOutlineColor(sf::Color::Black);
        dataBox.setOutlineThickness(1.f);
        window.draw(dataBox);
        sf::RectangleShape nextBox({nextW, NODE_HEIGHT});
        nextBox.setPosition({p.x + dataW, p.y});
        nextBox.setFillColor(sf::Color(100, 110, 120));
        nextBox.setOutlineColor(sf::Color::Black);
        nextBox.setOutlineThickness(1.f);
        window.draw(nextBox);
        unsigned int valSz = static_cast<unsigned int>(std::clamp(dataW * 0.30f, 11.f, 18.f));
        sf::Text valTxt = makeText(std::to_string(val), valSz, 0.f, 0.f, sf::Color::White);
        sf::FloatRect vb = valTxt.getLocalBounds();
        valTxt.setPosition({p.x + (dataW - vb.size.x) / 2.f - vb.position.x,
                            p.y + (NODE_HEIGHT - vb.size.y) / 2.f - vb.position.y});
        window.draw(valTxt);
        if (isNull) {
            std::string nullStr = (nextW < 24.f) ? "X" : "NULL";
            unsigned int nullSz = static_cast<unsigned int>(std::clamp(nextW * 0.32f, 8.f, 12.f));
            sf::Text nullTxt = makeText(nullStr, nullSz, 0.f, 0.f, sf::Color(255, 130, 130));
            sf::FloatRect nb = nullTxt.getLocalBounds();
            nullTxt.setPosition({p.x + dataW + (nextW - nb.size.x) / 2.f - nb.position.x,
                                 p.y + (NODE_HEIGHT - nb.size.y) / 2.f - nb.position.y});
            window.draw(nullTxt);
        }
    };
    auto drawArrow = [&](sf::Vector2f a, sf::Vector2f b) {
        float dx = b.x - a.x, dy = b.y - a.y;
        float len = std::sqrt(dx * dx + dy * dy);
        float ang = std::atan2(dy, dx) * 180.f / 3.14159265f;
        sf::RectangleShape body({std::max(0.f, len - 8.f), 3.5f});
        body.setOrigin({0.f, 1.75f});
        body.setPosition(a);
        body.setRotation(sf::degrees(ang));
        body.setFillColor(sf::Color::Blue);
        window.draw(body);
        sf::CircleShape tip(5.5f, 3);
        tip.setOrigin({5.5f, 0.f});
        tip.setPosition(b);
        tip.setRotation(sf::degrees(ang + 90.f));
        tip.setFillColor(sf::Color::Blue);
        window.draw(tip);
    };
    auto drawPtr = [&](sf::Text& label, sf::Vector2f p, float nodeW, bool above, float relX, int tier,
                       sf::Color lineColor) {
        float anchorX = p.x + std::clamp(relX, 4.f, nodeW - 4.f);
        float stemH = 14.f + tier * 20.f;
        sf::RectangleShape stem({2.5f, stemH});
        stem.setPosition({anchorX - 1.25f, above ? (p.y - stemH) : (p.y + NODE_HEIGHT)});
        stem.setFillColor(lineColor);
        window.draw(stem);
        sf::FloatRect lb = label.getLocalBounds();
        float textY = above ? (p.y - stemH - lb.size.y - 4.f - lb.position.y)
                            : (p.y + NODE_HEIGHT + stemH + 3.f - lb.position.y);
        label.setPosition({anchorX - lb.size.x / 2.f - lb.position.x, textY});
        window.draw(label);
    };
    auto nodeAt = [&](int pos) -> Node* {
        Node* c = head;
        for (int i = 1; i < pos && c; i++)
            c = c->next;
        return c;
    };
    auto step = [&](const std::string& n, const std::string& done, const std::string& next) {
        stepInstruction = "Step " + n + ": " + done + " -> Next (SPACE): " + next;
    };
    auto resetToMenu = [&]() {
        bool inList = false;
        for (Node* n = head; n; n = n->next)
            if (n == tempNode)
                inList = true;
        if (tempNode && !inList)
            delete tempNode;
        mode = Mode::MENU;
        state = State::IDLE;
        inputText = inputPos = "";
        stepInstruction = "";
        statusMessage = menuMessage;
        tempNode = temp = delPtr = nullptr;
    };
    auto chooseMode = [&](Mode m) {
        mode = m;
        inputText = inputPos = "";
        activeField = (m == Mode::INSERT) ? 0 : 1;
        statusMessage = (m == Mode::INSERT)
                            ? "Insert: type value, press ENTER for position, then ENTER | ESC or Menu = menu"
                            : "Delete: type position to delete, then press ENTER | ESC or Menu = menu";
    };
    auto startInsert = [&]() {
        if (inputText.empty()) {
            statusMessage = "Error: Enter a value first!";
            return;
        }
        if (inputPos.empty()) {
            statusMessage = "Error: Enter a position first!";
            return;
        }
        if (size >= MAX_NODES) {
            statusMessage = "Limit Reached!";
            return;
        }
        pendingPos = std::stoi(inputPos);
        if (pendingPos < 1 || pendingPos > size + 1) {
            statusMessage = "Error: Position must be between 1 and " + std::to_string(size + 1);
            return;
        }
        tempNode = new Node(std::stoi(inputText));
        temp = nullptr;
        statusMessage = "Inserting " + inputText + " at position " + inputPos + "...";
        step("1", "created new Node(" + inputText + ")",
             pendingPos == 1 ? (head ? "newNode->next = head" : "head = newNode")
                             : "temp = node at position " + std::to_string(pendingPos - 1));
        inputText = inputPos = "";
        activeField = 0;
        state = State::INS_CREATED;
    };
    auto startDelete = [&]() {
        if (!head) {
            statusMessage = "Underflow! List is empty.";
            return;
        }
        if (inputPos.empty()) {
            statusMessage = "Error: Position required!";
            return;
        }
        pendingPos = std::stoi(inputPos);
        if (pendingPos < 1 || pendingPos > size) {
            statusMessage = "Error: Position must be between 1 and " + std::to_string(size);
            return;
        }
        statusMessage = "Preparing to delete node at position " + inputPos + "...";
        inputPos = "";
        if (pendingPos == 1) {
            temp = nullptr;
            delPtr = head;
        } else {
            temp = nodeAt(pendingPos - 1);
            delPtr = temp ? temp->next : nullptr;
        }
        step("1", "Located target node in 'del' and predecessor in 'temp'",
             pendingPos == 1 ? "head = del->next (bypass head)" : "temp->next = del->next (bypass node)");
        state = State::DEL_LOCATE;
    };
    auto advance = [&]() {
        switch (state) {
        case State::INS_CREATED:
            if (pendingPos == 1 && !head) {
                head = tempNode;
                step("2", "head = newNode", "finish insertion");
                state = State::INS_LINKED;
            } else if (pendingPos == 1) {
                tempNode->next = head;
                step("2", "newNode->next = head", "head = newNode");
                state = State::INS_NEXT;
            } else {
                temp = nodeAt(pendingPos - 1);
                step("2", "temp found", "newNode->next = temp->next");
                state = State::INS_TEMP;
            }
            break;
        case State::INS_TEMP:
            tempNode->next = temp->next;
            step("3", "newNode->next = temp->next", "temp->next = newNode");
            state = State::INS_NEXT;
            break;
        case State::INS_NEXT:
            if (pendingPos == 1) {
                head = tempNode;
                step("3", "head = newNode", "finish");
            } else {
                temp->next = tempNode;
                step("4", "temp->next = newNode", "finish");
            }
            state = State::INS_LINKED;
            break;
        case State::INS_LINKED:
            statusMessage = "Insert Complete!";
            size++;
            tempNode = temp = nullptr;
            stepInstruction = "";
            mode = Mode::MENU;
            state = State::IDLE;
            break;
        case State::DEL_LOCATE:
            if (pendingPos == 1) {
                head = delPtr->next;
            } else if (temp) {
                temp->next = delPtr->next;
            }
            statusMessage = "Node unlinked from chain. Remaining nodes adjusted positions.";
            step("2", "Bypassed target node ('temp->next = del->next')", "delete del (free memory)");
            state = State::DEL_UNLINK;
            break;
        case State::DEL_UNLINK:
            statusMessage = "Delete Complete! Node memory freed.";
            delete delPtr;
            size--;
            temp = delPtr = nullptr;
            stepInstruction = "";
            mode = Mode::MENU;
            state = State::IDLE;
            break;
        default:
            break;
        }
    };
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                cleanupList();
                window.close();
                return;
            }
            if (state == State::IDLE && mode != Mode::MENU) {
                if (const auto* te = event->getIf<sf::Event::TextEntered>()) {
                    std::string& field = (activeField == 0) ? inputText : inputPos;
                    size_t maxLen = (activeField == 0) ? 4 : 2;
                    if (te->unicode >= '0' && te->unicode <= '9' && field.length() < maxLen)
                        field += static_cast<char>(te->unicode);
                    else if (te->unicode == '\b' && !field.empty())
                        field.pop_back();
                }
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                auto k = key->code;
                if (k == sf::Keyboard::Key::Space)
                    advance();
                if (state == State::IDLE) {
                    if (mode == Mode::MENU) {
                        if (k == sf::Keyboard::Key::Escape) {
                            returnToHome();
                            cleanupList();
                            return;
                        }
                        if (k == sf::Keyboard::Key::I)
                            chooseMode(Mode::INSERT);
                        if (k == sf::Keyboard::Key::D)
                            chooseMode(Mode::DELETE);
                    } else if (k == sf::Keyboard::Key::Escape) {
                        resetToMenu();
                    } else if (mode == Mode::INSERT) {
                        if (k == sf::Keyboard::Key::Enter && activeField == 0 && !inputText.empty()) {
                            activeField = 1;
                        } else if (k == sf::Keyboard::Key::Enter) {
                            startInsert();
                        }
                    } else if (mode == Mode::DELETE) {
                        if (k == sf::Keyboard::Key::Enter || k == sf::Keyboard::Key::D) {
                            startDelete();
                        }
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
                        cleanupList();
                        return;
                    } else if (state == State::IDLE && mode == Mode::MENU) {
                        if (insertBtn.getGlobalBounds().contains(m))
                            chooseMode(Mode::INSERT);
                        else if (deleteBtn.getGlobalBounds().contains(m))
                            chooseMode(Mode::DELETE);
                    }
                }
            }
        }
        bool idle = (state == State::IDLE);
        bool showValue = (mode == Mode::INSERT);
        inputLabel.setString(showValue ? "Input Value: " + inputText + ((idle && activeField == 0) ? "_" : "")
                                       : "");
        posLabel.setString(
            mode != Mode::MENU ? "Position: " + inputPos + ((idle && activeField == 1) ? "_" : "") : "");
        posLabel.setPosition({showValue ? 300.f : 30.f, 55.f});
        inputLabel.setFillColor(activeField == 0 ? CYANC : DIM);
        posLabel.setFillColor(activeField == 1 ? CYANC : DIM);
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
        window.draw(posLabel);
        window.draw(statusText);
        window.draw(stepText);
        if (mode == Mode::MENU && idle) {
            window.draw(insertBtn);
            window.draw(deleteBtn);
            window.draw(makeText("[I] Insert at position", 18, 50.f, 176.f, sf::Color::White));
            window.draw(makeText("[D] Delete at position", 18, 320.f, 176.f, sf::Color::White));
        }
        bool inserting = (state >= State::INS_CREATED && state <= State::INS_LINKED);
        bool deleting = (state == State::DEL_LOCATE || state == State::DEL_UNLINK);
        int gap = pendingPos - 1;
        // Calculate how many top-row slots we need so all nodes shrink-to-fit inside [MARGIN_X, W - MARGIN_X]
        int mainCount = 0;
        for (Node* c = head; c; c = c->next) {
            if (inserting && c == tempNode)
                continue;
            if (deleting && c == delPtr)
                continue;
            mainCount++;
        }
        int totalSlots = std::max(1, deleting ? (mainCount + 1) : mainCount);
        float availW = W - 2.f * MARGIN_X;
        float spacing =
            (totalSlots > 1) ? std::clamp(availW * 0.03f, MIN_NODE_SPACING, MAX_NODE_SPACING) : 0.f;
        float nodeW = (availW - (totalSlots - 1) * spacing) / static_cast<float>(totalSlots);
        nodeW = std::clamp(nodeW, MIN_NODE_W, MAX_NODE_W);
        float totalW = totalSlots * nodeW + (totalSlots - 1) * spacing;
        float startX = (W - totalW) / 2.f;
        float step = nodeW + spacing;
        struct Placed {
            Node* n;
            sf::Vector2f pos;
            int listPos;
        };
        std::vector<Placed> placed;
        int idx = 0;
        int currentPos = 1;
        for (Node* c = head; c; c = c->next) {
            if (inserting && c == tempNode)
                continue;
            if (deleting && c == delPtr)
                continue;
            int slot = (deleting && idx >= gap) ? idx + 1 : idx;
            placed.push_back({c, {startX + slot * step, START_Y}, currentPos});
            idx++;
            currentPos++;
        }
        if (inserting && tempNode) {
            float nx = (pendingPos == 1) ? startX : (startX + gap * step - step / 2.f);
            nx = std::max(MARGIN_X, nx);
            placed.push_back({tempNode, {nx, LOW_Y}, pendingPos});
        }
        if (deleting && delPtr) {
            placed.push_back({delPtr, {startX + gap * step, LOW_Y}, pendingPos});
        }
        auto findPos = [&](Node* n, sf::Vector2f& out) {
            for (auto& p : placed)
                if (p.n == n) {
                    out = p.pos;
                    return true;
                }
            return false;
        };
        unsigned int posCharSz = static_cast<unsigned int>(std::clamp(nodeW * 0.16f, 10.f, 14.f));
        for (auto& p : placed) {
            sf::Color bg = BLUE;
            if (inserting && p.n == tempNode)
                bg = GREEN;
            if (deleting && p.n == delPtr)
                bg = RED;
            drawNode(p.pos, nodeW, p.n->data, bg, p.n->next == nullptr);
            std::string posStr =
                (nodeW < 60.f) ? std::to_string(p.listPos) : ("Pos: " + std::to_string(p.listPos));
            sf::Text posTxt = makeText(posStr, posCharSz, 0.f, 0.f, sf::Color(100, 100, 100));
            sf::FloatRect pb = posTxt.getLocalBounds();
            posTxt.setPosition(
                {p.pos.x + (nodeW - pb.size.x) / 2.f - pb.position.x, p.pos.y + NODE_HEIGHT + 8.f});
            window.draw(posTxt);
        }
        for (auto& p : placed) {
            sf::Vector2f t;
            if (!p.n->next || !findPos(p.n->next, t))
                continue;
            if (std::abs(t.y - p.pos.y) < 1.f)
                drawArrow({p.pos.x + nodeW, p.pos.y + NODE_HEIGHT / 2.f}, {t.x, t.y + NODE_HEIGHT / 2.f});
            else if (t.y > p.pos.y)
                drawArrow({p.pos.x + nodeW * 0.82f, p.pos.y + NODE_HEIGHT}, {t.x + nodeW / 2.f, t.y});
            else
                drawArrow({p.pos.x + nodeW * 0.82f, p.pos.y}, {t.x + nodeW / 2.f, t.y + NODE_HEIGHT});
        }
        sf::Vector2f pos;
        bool showHead = (head && findPos(head, pos));
        sf::Vector2f headPos = pos;
        sf::Vector2f tempPos;
        bool showTemp = (temp && !idle && findPos(temp, tempPos));
        sf::Vector2f delPos;
        bool showDel = (deleting && delPtr && findPos(delPtr, delPos));
        if (showHead) {
            drawPtr(headLabel, headPos, nodeW, true, nodeW * 0.22f, 0, sf::Color(20, 150, 40));
        }
        if (showTemp) {
            int tempTier = (showHead && temp == head) ? 1 : 0;
            drawPtr(tempLabel, tempPos, nodeW, true, nodeW * 0.72f, tempTier, ORANGE);
        }
        if (showDel) {
            drawPtr(delLabel, delPos, nodeW, true, nodeW * 0.50f, 0, sf::Color::Red);
        }
        if (inserting && tempNode && findPos(tempNode, pos)) {
            drawPtr(newNodeLabel, pos, nodeW, false, nodeW * 0.50f, 0, GREEN);
        }
        if (!head && !tempNode && !delPtr)
            window.draw(makeText("[ List is Empty ]", 18, 80.f, START_Y + 15.f, sf::Color(150, 150, 150)));
        window.draw(makeText("Nodes: " + std::to_string(size) + "/" + std::to_string(MAX_NODES), 14, 30.f,
                             570.f, sf::Color(100, 100, 100)));
        window.display();
    }
    cleanupList();
}
