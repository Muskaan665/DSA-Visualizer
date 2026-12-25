#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
namespace {
constexpr int MAX_NODES = 15;
constexpr float BASE_H = 650.f;
constexpr float MAX_NODE_W = 120.f;
constexpr float MIN_NODE_W = 54.f;
constexpr float NODE_H = 60.f;
constexpr float MAX_SPACING = 60.f;
constexpr float MIN_SPACING = 14.f;
constexpr float MARGIN_X = 50.f;
constexpr float Y0 = 285.f;
struct Node {
    int data;
    Node* next = this;
    Node* prev = this;
    Node(int v) : data(v) {}
};
Node* at(Node* head, int pos) {
    while (--pos > 0)
        head = head->next;
    return head;
}
void insertAt(Node*& head, int& size, int val, int pos) {
    Node* n = new Node(val);
    if (!head)
        head = n;
    else {
        Node* after = at(head, pos);
        Node* before = after->prev;
        before->next = n;
        n->prev = before;
        n->next = after;
        after->prev = n;
        if (pos == 1)
            head = n;
    }
    size++;
}
void removeAt(Node*& head, int& size, int pos) {
    Node* d = at(head, pos);
    if (size == 1)
        head = nullptr;
    else {
        Node* before = d->prev;
        Node* after = d->next;
        before->next = after;
        after->prev = before;
        if (d == head)
            head = after;
    }
    delete d;
    size--;
}
} // namespace
void runCircularDLL(sf::RenderWindow& window, sf::Font& font) {
    window.setTitle("Circular Doubly Linked List Visualizer");
    const sf::Vector2u scr = window.getSize();
    const float viewH = BASE_H;
    const float viewW = std::max(1000.f, viewH * static_cast<float>(scr.x) / static_cast<float>(scr.y));
    const sf::View uiView(sf::FloatRect({0.f, 0.f}, {viewW, viewH}));
    auto returnToHome = [&]() {
        sf::Vector2u sz = window.getSize();
        window.setView(
            sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(sz.x), static_cast<float>(sz.y)})));
    };
    enum class Mode { MENU, INSERT, DELETE } mode = Mode::MENU;
    Node* head = nullptr;
    int size = 0, pos = 0, val = 0, field = 0, step = 0;
    bool pending = false;
    std::string inVal, inPos, status = "Press [I]nsert or [D]elete";
    const sf::Color BASE(0xfffbebff);
    const sf::Color BLUE(70, 130, 180), GREEN(40, 167, 69), RED(220, 50, 50), ORANGE(220, 150, 0),
        PURPLE(100, 100, 220);
    auto cleanupList = [&]() {
        while (size > 0)
            removeAt(head, size, 1);
    };
    auto text = [&](const std::string& s, unsigned sz, float x, float y, sf::Color c) {
        sf::Text t(font, s, sz);
        t.setPosition({x, y});
        t.setFillColor(c);
        window.draw(t);
    };
    auto textCentered = [&](const std::string& s, unsigned sz, sf::Vector2f boxPos, sf::Vector2f boxSize,
                            sf::Color c) {
        sf::Text t(font, s, sz);
        sf::FloatRect b = t.getLocalBounds();
        t.setPosition({boxPos.x + (boxSize.x - b.size.x) / 2.f - b.position.x,
                       boxPos.y + (boxSize.y - b.size.y) / 2.f - b.position.y});
        t.setFillColor(c);
        window.draw(t);
    };
    auto box = [&](sf::Vector2f p, sf::Vector2f s, sf::Color c) {
        sf::RectangleShape r(s);
        r.setPosition(p);
        r.setFillColor(c);
        r.setOutlineColor(sf::Color::Black);
        r.setOutlineThickness(1.f);
        window.draw(r);
    };
    auto arrow = [&](std::vector<sf::Vector2f> pts, sf::Color c) {
        sf::VertexArray v(sf::PrimitiveType::LineStrip, pts.size());
        for (size_t i = 0; i < pts.size(); i++)
            v[i] = {pts[i], c};
        window.draw(v);
        sf::Vector2f a = pts[pts.size() - 2], b = pts.back();
        float ang = std::atan2(b.y - a.y, b.x - a.x) * 180.f / 3.14159265f;
        sf::CircleShape tip(5.f, 3);
        tip.setOrigin({5.f, 0.f});
        tip.setPosition(b);
        tip.setRotation(sf::degrees(ang + 90.f));
        tip.setFillColor(c);
        window.draw(tip);
        sf::CircleShape dot(3.5f);
        dot.setOrigin({3.5f, 3.5f});
        dot.setPosition(pts[0]);
        dot.setFillColor(c);
        window.draw(dot);
    };
    auto drawNode = [&](sf::Vector2f p, float nodeW, int v, sf::Color bg) {
        float sideW = nodeW * 0.25f;
        float midW = nodeW * 0.50f;
        box(p, {sideW, NODE_H}, {120, 130, 140});
        box({p.x + sideW, p.y}, {midW, NODE_H}, bg);
        box({p.x + sideW + midW, p.y}, {sideW, NODE_H}, {100, 110, 120});
        unsigned sideSz = static_cast<unsigned>(std::clamp(sideW * 0.36f, 7.f, 10.f));
        unsigned valSz = static_cast<unsigned>(std::clamp(midW * 0.34f, 11.f, 18.f));
        std::string pStr = (sideW < 18.f) ? "p" : "prev";
        std::string nStr = (sideW < 18.f) ? "n" : "next";
        textCentered(pStr, sideSz, p, {sideW, NODE_H}, sf::Color::White);
        textCentered(std::to_string(v), valSz, {p.x + sideW, p.y}, {midW, NODE_H}, sf::Color::White);
        textCentered(nStr, sideSz, {p.x + sideW + midW, p.y}, {sideW, NODE_H}, sf::Color::White);
    };
    auto cancel = [&]() {
        pending = false;
        status = "Cancelled. Nothing changed.";
    };
    auto toMenu = [&]() {
        mode = Mode::MENU;
        pending = false;
        inVal = inPos = "";
        status = "Press [I]nsert or [D]elete";
    };
    auto choose = [&](Mode m) {
        mode = m;
        inVal = inPos = "";
        field = (m == Mode::INSERT) ? 0 : 1;
        status = (m == Mode::INSERT) ? "Type value, ENTER, then position, ENTER" : "Type position, ENTER";
    };
    auto submit = [&]() {
        if (mode == Mode::INSERT && inVal.empty()) {
            status = "Enter a value first!";
            field = 0;
            return;
        }
        if (inPos.empty()) {
            status = "Enter a position first!";
            field = 1;
            return;
        }
        pos = std::stoi(inPos);
        if (mode == Mode::INSERT) {
            if (size >= MAX_NODES) {
                status = "Limit reached!";
                return;
            }
            if (pos < 1 || pos > size + 1) {
                status = "Invalid position (1-" + std::to_string(size + 1) + ")";
                return;
            }
            val = std::stoi(inVal);
        } else {
            if (!head) {
                status = "Underflow! List is empty.";
                return;
            }
            if (pos < 1 || pos > size) {
                status = "Invalid position (1-" + std::to_string(size) + ")";
                return;
            }
        }
        pending = true;
        step = 0;
        status = (mode == Mode::INSERT)
                     ? "Step 0: newNode created (green). SPACE: start linking, ESC: cancel."
                     : "Step 0: target located (red 'del'). SPACE: start relinking, ESC: cancel.";
    };
    auto commit = [&]() {
        if (!pending)
            return;
        int last = (mode == Mode::DELETE || size == 0) ? 3 : 4;
        if (step < last) {
            step++;
            if (mode == Mode::DELETE) {
                if (step == 1)
                    status = size > 1
                                 ? "Step 1: before.next = after (node before del now skips it). SPACE: next"
                                 : "Step 1: only node, so head becomes null. SPACE: next";
                else if (step == 2)
                    status = size > 1 ? "Step 2: after.prev = before (node after del now points back past "
                                        "it). SPACE: next"
                                      : "Step 2: nothing left to relink. SPACE: next";
                else
                    status = "Step 3: del is detached (head moved if it was head). SPACE: free memory";
            } else if (size == 0) {
                if (step == 1)
                    status =
                        "Step 1: newNode.next = newNode (list is empty, so it points to itself). SPACE: next";
                else if (step == 2)
                    status = "Step 2: newNode.prev = newNode (points back to itself). SPACE: next";
                else
                    status = "Step 3: head = newNode. SPACE: finish";
            } else {
                if (step == 1)
                    status = "Step 1: newNode.next = after (new node points forward to the node it goes "
                             "before). SPACE: next";
                else if (step == 2)
                    status = "Step 2: newNode.prev = before (new node points back to the node ahead of it). "
                             "SPACE: next";
                else if (step == 3)
                    status = "Step 3: before.next = newNode (node before now points forward to newNode). "
                             "SPACE: next";
                else
                    status =
                        std::string("Step 4: after.prev = newNode (node after now points back to newNode).") +
                        (pos == 1 ? " head will become newNode." : "") + " SPACE: finish";
            }
            return;
        }
        if (mode == Mode::INSERT)
            insertAt(head, size, val, pos);
        else
            removeAt(head, size, pos);
        toMenu();
        status = "Done! Press [I]nsert or [D]elete";
    };
    const sf::FloatRect backBtnRect({30.f, 12.f}, {90.f, 35.f});
    const sf::FloatRect menuBtnRect({viewW - 125.f, 12.f}, {95.f, 35.f});
    const sf::FloatRect nextBtnRect({viewW - 290.f, 12.f}, {150.f, 35.f});
    const sf::FloatRect insBtnRect({30.f, 165.f}, {250.f, 45.f});
    const sf::FloatRect delBtnRect({300.f, 165.f}, {250.f, 45.f});
    while (window.isOpen()) {
        while (const auto ev = window.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) {
                cleanupList();
                window.close();
                return;
            }
            if (const auto* te = ev->getIf<sf::Event::TextEntered>()) {
                if (mode != Mode::MENU && !pending) {
                    std::string& f = field == 0 ? inVal : inPos;
                    if (te->unicode >= '0' && te->unicode <= '9' && f.size() < (field == 0 ? 4u : 2u))
                        f += static_cast<char>(te->unicode);
                    else if (te->unicode == '\b' && !f.empty())
                        f.pop_back();
                }
            }
            if (const auto* k = ev->getIf<sf::Event::KeyPressed>()) {
                using K = sf::Keyboard::Key;
                if (k->code == K::Space)
                    commit();
                if (k->code == K::Escape) {
                    if (pending)
                        cancel();
                    else if (mode != Mode::MENU)
                        toMenu();
                    else {
                        returnToHome();
                        cleanupList();
                        return;
                    }
                }
                if (mode == Mode::MENU) {
                    if (k->code == K::I)
                        choose(Mode::INSERT);
                    if (k->code == K::D)
                        choose(Mode::DELETE);
                } else if (!pending && k->code == K::Enter) {
                    if (mode == Mode::INSERT && field == 0 && !inVal.empty())
                        field = 1;
                    else
                        submit();
                }
            }
            if (const auto* c = ev->getIf<sf::Event::MouseButtonPressed>()) {
                if (c->button == sf::Mouse::Button::Left) {
                    sf::Vector2f m = window.mapPixelToCoords(c->position, uiView);
                    if (nextBtnRect.contains(m)) {
                        commit();
                    } else if (menuBtnRect.contains(m)) {
                        toMenu();
                    } else if (backBtnRect.contains(m)) {
                        returnToHome();
                        cleanupList();
                        return;
                    } else if (mode == Mode::MENU) {
                        if (insBtnRect.contains(m))
                            choose(Mode::INSERT);
                        else if (delBtnRect.contains(m))
                            choose(Mode::DELETE);
                    }
                }
            }
        }
        std::vector<Node*> nodes;
        Node* cur = head;
        for (int i = 0; i < size; i++, cur = cur->next)
            nodes.push_back(cur);
        window.clear(BASE);
        window.setView(uiView);
        // Top Navigation Bar: Back (Top-Left), Title, Next & Menu (Top-Right)
        box(backBtnRect.position, backBtnRect.size, {150, 50, 50});
        textCentered("Back", 15, backBtnRect.position, backBtnRect.size, sf::Color::White);
        box(menuBtnRect.position, menuBtnRect.size,
            (mode == Mode::MENU && !pending) ? sf::Color(120, 120, 120) : BLUE);
        textCentered("Menu", 15, menuBtnRect.position, menuBtnRect.size, sf::Color::White);
        box(nextBtnRect.position, nextBtnRect.size, pending ? GREEN : sf::Color(120, 120, 120));
        textCentered("Next: SPACE", 15, nextBtnRect.position, nextBtnRect.size, sf::Color::White);
        text("Circular Doubly Linked List", 22, 135.f, 15.f, sf::Color(180, 120, 0));
        if (mode == Mode::INSERT)
            text("Value: " + inVal + (!pending && field == 0 ? "_" : ""), 18, 30.f, 55.f,
                 field == 0 ? sf::Color(0, 150, 170) : sf::Color(90, 120, 130));
        if (mode != Mode::MENU)
            text("Position: " + inPos + (!pending && field == 1 ? "_" : ""), 18,
                 mode == Mode::INSERT ? 250.f : 30.f, 55.f,
                 field == 1 ? sf::Color(0, 150, 170) : sf::Color(90, 120, 130));
        text(status, 15, 30.f, 88.f, sf::Color(40, 40, 40));
        if (mode == Mode::MENU) {
            box(insBtnRect.position, insBtnRect.size, BLUE);
            box(delBtnRect.position, delBtnRect.size, BLUE);
            text("[I] Insert at position", 18, 50.f, 176.f, sf::Color::White);
            text("[D] Delete at position", 18, 320.f, 176.f, sf::Color::White);
        }
        // Dynamic Shrink-to-Fit Node Geometry
        int slotCount = std::max(1, size);
        float availW = viewW - 2.f * MARGIN_X;
        float spacing = (slotCount > 1) ? std::clamp(availW * 0.035f, MIN_SPACING, MAX_SPACING) : 0.f;
        float nodeW = (availW - (slotCount - 1) * spacing) / static_cast<float>(slotCount);
        nodeW = std::clamp(nodeW, MIN_NODE_W, MAX_NODE_W);
        float totalW = slotCount * nodeW + (slotCount - 1) * spacing;
        float startX = (viewW - totalW) / 2.f;
        float stepX = nodeW + spacing;
        auto P = [&](int i) { return sf::Vector2f(startX + i * stepX, Y0); };
        int d = pos - 1;
        bool del = pending && mode == Mode::DELETE;
        bool detached = del && step == 3;
        bool ins = pending && mode == Mode::INSERT;
        float newNodeX =
            (size == 0) ? (viewW - nodeW) / 2.f
                        : (pos == 1 ? startX : std::max(MARGIN_X, startX + (pos - 1) * stepX - stepX / 2.f));
        sf::Vector2f np(newNodeX, Y0 + 175.f);
        int bi = -1, ai = -1;
        if (ins && size > 0) {
            bi = pos - 2;
            ai = pos - 1;
            if (bi < 0)
                bi = size - 1;
            if (ai >= size)
                ai = 0;
        }
        auto lower = [&](int i) { return sf::Vector2f(P(i).x, Y0 + 145.f); };
        unsigned posSz = static_cast<unsigned>(std::clamp(nodeW * 0.14f, 10.f, 14.f));
        for (int i = 0; i < size; i++) {
            bool isDel = del && i == d;
            bool low = detached && isDel;
            sf::Vector2f curPos = low ? lower(i) : P(i);
            drawNode(curPos, nodeW, nodes[i]->data, isDel ? RED : BLUE);
            if (!low) {
                std::string pLbl = (nodeW < 70.f) ? std::to_string(i + 1) : ("Pos: " + std::to_string(i + 1));
                textCentered(pLbl, posSz, {P(i).x, Y0 + NODE_H + 6.f}, {nodeW, 20.f}, {100, 100, 100});
            }
        }
        auto nextLink = [&](int a, int b, sf::Color c, bool arc) {
            float nx = P(a).x + nodeW * 0.875f;
            if (a == b) {
                float cx = P(a).x + nodeW / 2.f;
                arrow({{nx, Y0 + NODE_H * 0.3f}, {nx, Y0 - 35.f}, {cx, Y0 - 35.f}, {cx, Y0}}, c);
            } else if (arc || a > b) {
                float h = arc ? 80.f : 52.f, hc = P(b).x + nodeW / 2.f;
                arrow({{nx, Y0 + NODE_H * 0.3f}, {nx, Y0 - h}, {hc, Y0 - h}, {hc, Y0}}, c);
            } else
                arrow({{nx, Y0 + NODE_H * 0.3f}, {P(b).x, Y0 + NODE_H * 0.3f}}, c);
        };
        auto prevLink = [&](int f, int t, sf::Color c, bool arc) {
            float px = P(f).x + nodeW * 0.125f;
            if (f == t) {
                float cx = P(f).x + nodeW / 2.f;
                arrow({{px, Y0 + NODE_H * 0.7f},
                       {px, Y0 + NODE_H + 35.f},
                       {cx, Y0 + NODE_H + 35.f},
                       {cx, Y0 + NODE_H}},
                      c);
            } else if (arc || t > f) {
                float h = arc ? 95.f : 72.f, lc = P(t).x + nodeW / 2.f;
                arrow({{px, Y0 + NODE_H * 0.7f},
                       {px, Y0 + NODE_H + h},
                       {lc, Y0 + NODE_H + h},
                       {lc, Y0 + NODE_H}},
                      c);
            } else
                arrow({{px, Y0 + NODE_H * 0.7f}, {P(t).x + nodeW, Y0 + NODE_H * 0.7f}}, c);
        };
        std::vector<int> live;
        for (int i = 0; i < size; i++)
            if (!detached || i != d)
                live.push_back(i);
        int m = static_cast<int>(live.size());
        const sf::Color GRAY(175, 175, 175);
        for (int k = 0; k < m; k++) {
            int a = live[k], b = live[0];
            if (k + 1 < m)
                b = live[k + 1];
            bool oldNext = (del && !detached && step >= 1 && size > 1 && b == d) ||
                           (ins && step >= 3 && a == bi && b == ai);
            bool oldPrev = (del && !detached && step >= 2 && size > 1 && a == d) ||
                           (ins && step >= 4 && a == bi && b == ai);
            nextLink(a, b, oldNext ? GRAY : (a >= b ? ORANGE : sf::Color::Blue), false);
            prevLink(b, a, oldPrev ? GRAY : PURPLE, false);
        }
        if (del && !detached && size > 1) {
            int before = d - 1;
            if (before < 0)
                before = size - 1;
            int after = d + 1;
            if (after == size)
                after = 0;
            if (step >= 1)
                nextLink(before, after, GREEN, true);
            if (step >= 2)
                prevLink(after, before, GREEN, true);
        }
        if (m == 0 && !(pending && mode == Mode::INSERT))
            text("[ List is Empty ]", 18, 80.f, Y0 + 15.f, {150, 150, 150});
        if (m)
            textCentered("head", 15, {P(live[0]).x, Y0 - 38.f}, {nodeW, 20.f}, GREEN);
        if (ins) {
            drawNode(np, nodeW, val, GREEN);
            textCentered("newNode", 15, {np.x, np.y + NODE_H + 10.f}, {nodeW, 20.f}, GREEN);
            float nx = np.x + nodeW * 0.875f, px = np.x + nodeW * 0.125f, cx = np.x + nodeW / 2.f;
            if (size == 0) {
                if (step >= 1)
                    arrow({{nx, np.y + NODE_H * 0.3f}, {nx, np.y - 35.f}, {cx, np.y - 35.f}, {cx, np.y}},
                          GREEN);
                if (step >= 2)
                    arrow({{px, np.y + NODE_H * 0.7f},
                           {px, np.y + NODE_H + 35.f},
                           {cx, np.y + NODE_H + 35.f},
                           {cx, np.y + NODE_H}},
                          GREEN);
                if (step >= 3)
                    text("head", 15, np.x - 50.f, np.y + 20.f, GREEN);
            } else {
                auto toNode = [&](float sx, float sy, int t, float landOff, float yRoute) {
                    float lx = P(t).x + nodeW * landOff;
                    arrow({{sx, sy}, {sx, yRoute}, {lx, yRoute}, {lx, Y0 + NODE_H}}, GREEN);
                };
                auto toNew = [&](float sx, float sy, float landOff, float yRoute) {
                    float lx = np.x + nodeW * landOff;
                    arrow({{sx, sy}, {sx, yRoute}, {lx, yRoute}, {lx, np.y}}, GREEN);
                };
                if (step >= 1)
                    toNode(np.x + nodeW * 0.8f, np.y + NODE_H * 0.3f, ai, 0.35f, Y0 + NODE_H + 30.f);
                if (step >= 2)
                    toNode(np.x + nodeW * 0.2f, np.y + NODE_H * 0.7f, bi, 0.65f, Y0 + NODE_H + 45.f);
                if (step >= 3)
                    toNew(P(bi).x + nodeW * 0.8f, Y0 + NODE_H * 0.7f, 0.65f, np.y - 25.f);
                if (step >= 4)
                    toNew(P(ai).x + nodeW * 0.2f, Y0 + NODE_H * 0.7f, 0.35f, np.y - 12.f);
            }
        }
        if (del) {
            if (detached)
                textCentered("del", 15, {lower(d).x, Y0 + 145.f + NODE_H + 10.f}, {nodeW, 20.f}, RED);
            else
                textCentered("del", 15, {P(d).x, Y0 - 38.f - (d == 0 ? 20.f : 0.f)}, {nodeW, 20.f}, RED);
        }
        text("Nodes: " + std::to_string(size) + "/" + std::to_string(MAX_NODES), 14, 30.f, 620.f,
             {100, 100, 100});
        window.display();
    }
    cleanupList();
}
